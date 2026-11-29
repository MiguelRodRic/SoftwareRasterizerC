#pragma once

#include "samplemeshes.h"
#include "assethelpers.h"
#include "uxhelpers.h"

float4x4 GetInputTransformMatrix(InputState* inputState)
{
    float4x4 scaleMatrix = ScaleUniform(inputState->mouseWheelZoom);
    float4x4 translation = Translate((float3) { inputState->mouseDisplacementX, inputState->mouseDisplacementY, 0.0f });
    
    float4x4 rotationX = RotateXAxis(inputState->mouseAngularDisplacementY);
    float4x4 rotationY = RotateYAxis(inputState->mouseAngularDisplacementX);

    float4x4 inputTransform = MatrixMul(&scaleMatrix, &translation);
    inputTransform = MatrixMul(&inputTransform, &rotationX);
    inputTransform = MatrixMul(&inputTransform, &rotationY);

    return inputTransform;
}

void DrawSampleRectangle(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, float time)
{
    Mesh rectangleMesh = GetRectangleSampleMesh();

    float4x4 inputTransformMatrix = GetInputTransformMatrix(inputState);

    float4x4 model = Translate((float3) { 0.0f, 0.0f, -2.0f });
    
    model = MatrixMul(&model, &inputTransformMatrix);

    float3x3 invModel = InverseMatrix3x3(Get3x3From4x4(model));
    rectangleMesh.modelToWorld = Transpose3x3(invModel);

    float4x4 projectionMatrix = PerspectiveProjection(0.01f, 10.0f, (float)M_PI / 3.0f, (float)viewport->width * 1.0f / (float)viewport->height);
    float4x4 projectionViewMatrix = MatrixMul(&projectionMatrix, &model);

    rectangleMesh.transform = projectionViewMatrix;

    DrawSettings drawSettings = { false, false };

    DepthSettings depthSettings = { true, Less };

    DrawCmd rectangleCommand = { rectangleMesh, CullNone, drawSettings, depthSettings };

    DispatchDrawCommand(frameBuffer, viewport, &rectangleCommand);
}

void DrawSampleCube(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, float time)
{
    Mesh cubeMesh = GetCubeSampleMesh();

    float4x4 firstRotationMatrix = RotateYAxis(time);
    float4x4 secondRotationMatrix = RotateZAxis(time * 1.61f);

    float4x4 model = GetInputTransformMatrix(inputState);

    model = MatrixMul(&model, &firstRotationMatrix);
    model = MatrixMul(&model, &secondRotationMatrix);

    float3x3 invModel = InverseMatrix3x3(Get3x3From4x4(model));
    cubeMesh.modelToWorld = Transpose3x3(invModel);

    float4x4 view = Translate((float3) { 0.0f, 0.0f, -5.0f });
    float4x4 projectionMatrix = PerspectiveProjection(0.01f, 10.0f, (float)M_PI / 3.0f, (float)viewport->width * 1.0f / (float)viewport->height);
    float4x4 projectionViewMatrix = MatrixMul(&projectionMatrix, &view);
    
    cubeMesh.transform = MatrixMul(&projectionViewMatrix, &model);

    DrawSettings drawSettings = { false, false };

    DepthSettings depthSettings = { true, Less };

    DrawCmd cubeCommand = { cubeMesh, CullBackFace, drawSettings, depthSettings };

    DispatchDrawCommand(frameBuffer, viewport, &cubeCommand);
}

void DrawSampleCubeSet(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, float time)
{
    Mesh cubeMesh = GetCubeSampleMesh();

    float4x4 firstRotationMatrix = RotateYAxis(time);
    float4x4 secondRotationMatrix = RotateZAxis(time * 1.61f);
    
    float4x4 model = GetInputTransformMatrix(inputState);
    model = MatrixMul(&model, &firstRotationMatrix);
    model = MatrixMul(&model, &secondRotationMatrix);

    float3x3 invModel = InverseMatrix3x3(Get3x3From4x4(model));
    cubeMesh.modelToWorld = Transpose3x3(invModel);

    float4x4 view = Translate((float3) { 0.0f, 0.0f, -5.0f });

    float4x4 projectionMatrix = PerspectiveProjection(0.01f, 10.0f, (float)M_PI / 3.0f, (float)viewport->width * 1.0f / (float)viewport->height);

    float4x4 projectionViewMatrix = MatrixMul(&projectionMatrix, &view);

    for (int i = -2; i <= 2; ++i)
    {
        float4x4 displacement = Translate((float3) { (float)i * 1.25f, 0.0f, 0.0f });
        float4x4 iterationModel = MatrixMul(&displacement, &model);

        cubeMesh.transform = MatrixMul(&projectionViewMatrix, &iterationModel);

        DrawSettings drawSettings = { false, false };

        DepthSettings depthSettings = { true, Less };

        DrawCmd cubeCommand = { cubeMesh, CullBackFace, drawSettings, depthSettings };

        DispatchDrawCommand(frameBuffer, viewport, &cubeCommand);
    }
}

void DrawSampleTriangle(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState)
{
    Mesh triangleMesh = GetTriangleSampleMesh();

    float4x4 model = GetInputTransformMatrix(inputState);

    float3x3 invModel = InverseMatrix3x3(Get3x3From4x4(model));
    triangleMesh.modelToWorld = Transpose3x3(invModel);

    triangleMesh.transform = MatrixMul(&model, &triangleMesh.transform);

    DrawSettings drawSettings = { false, false };

    DepthSettings depthSettings = { true, Less };

    DrawCmd triangleCommand = { triangleMesh, CullNone, drawSettings, depthSettings };

    DispatchDrawCommand(frameBuffer, viewport, &triangleCommand);
}

void DrawSampleTriangleGrid(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, float xCoord, float yCoord)
{
    Mesh triangleMesh = GetTriangleSampleMesh();

    float4x4 model = GetInputTransformMatrix(inputState);

    float3x3 invModel = InverseMatrix3x3(Get3x3From4x4(model));
    triangleMesh.modelToWorld = Transpose3x3(invModel);

    triangleMesh.transform = MatrixMul(&model, &triangleMesh.transform);
    for (int triangleIndex = 0; triangleIndex < 100; triangleIndex++)
    {
        float4 mouseCoordsNDC = ViewportCoordsToNDC(viewport, (float4) { xCoord + 100.0f * (triangleIndex % 10), yCoord + 100.0f * (triangleIndex / 10), 0.0f, 0.0f });

        float3 currentTriangle[3];
        currentTriangle[0].x = SampleMeshes.triangleVertices[0].x + mouseCoordsNDC.x;
        currentTriangle[0].y = SampleMeshes.triangleVertices[0].y + mouseCoordsNDC.y;
        currentTriangle[0].z = 0.0f;
        currentTriangle[1].x = SampleMeshes.triangleVertices[1].x + mouseCoordsNDC.x;
        currentTriangle[1].y = SampleMeshes.triangleVertices[1].y + mouseCoordsNDC.y;
        currentTriangle[1].z = 0.0f;
        currentTriangle[2].x = SampleMeshes.triangleVertices[2].x + mouseCoordsNDC.x;
        currentTriangle[2].y = SampleMeshes.triangleVertices[2].y + mouseCoordsNDC.y;
        currentTriangle[2].z = 0.0f;
        triangleMesh.vertexAttributes.vertexPositions = currentTriangle;

        triangleMesh.baseColor = (float4){ (float)(triangleIndex % 3 == 0), (float)(triangleIndex % 3 == 1), (float)(triangleIndex % 3 == 2), 1.0f };

        DrawSettings drawSettings = { false, false };

        DepthSettings depthSettings = { true, Less };

        DrawCmd triangleCommand = { triangleMesh, CullNone, drawSettings, depthSettings };
        DispatchDrawCommand(frameBuffer, viewport, &triangleCommand);
    }
}

void DrawMeshFromFile(enum FileMeshSamples meshSample, FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, float time)
{
    if (meshSample >= FileMeshCount || meshSample < 0)
        return;

    FileMesh* fileMesh = &fileMeshes[meshSample];

    DrawSettings drawSettings = { false, true };

    if (!fileMesh->loaded)
    {
        fileMesh->meshData.transform = GetIdentity4x4();
        fileMesh->meshData.baseColor = (float4){ 1.0f, 0.0f, 0.0, 1.0f };
        fileMesh->meshData.vertexAttributes.vertexNormals = NULL;
        fileMesh->meshData.vertexAttributes.vertexPositions = NULL;
        fileMesh->meshData.vertexAttributes.vertexIndices = NULL;
        fileMesh->meshData.usingAlbedoTexture = false;

        fileMesh->meshData.vertexCount = 0;

        const char* meshFilename = meshFileNames[meshSample];

        LoadMeshFromObjFile(meshFilename, fileMesh);

        const char* textureFileName = meshAlbedoFileNames[meshSample];

        if (strcmp(textureFileName, "None") == 0)
        {
            fileMesh->meshData.usingAlbedoTexture = false;
        }
        else
        {
            fileMesh->meshData.usingAlbedoTexture = true;
        }

        LoadTextureData(textureFileName, &fileMesh->meshData.textureData, 3);
        fileMesh->loaded = true;
    }
    
    drawSettings.textured = fileMesh->meshData.usingAlbedoTexture;

    float4x4 model = GetInputTransformMatrix(inputState);

    float3x3 invModel = InverseMatrix3x3(Get3x3From4x4(model));
    fileMesh->meshData.modelToWorld = Transpose3x3(invModel);

    float4x4 view = Translate((float3) { 0.0f, -1.5f, -5.0f });

    float4x4 projectionMatrix = PerspectiveProjection(0.01f, 10.0f, (float)M_PI / 3.0f, (float)viewport->width * 1.0f / (float)viewport->height);
    float4x4 projectionViewMatrix = MatrixMul(&projectionMatrix, &view);

    fileMesh->meshData.transform = MatrixMul(&projectionViewMatrix, &model);

    DepthSettings depthSettings = { true, Less };

    DrawCmd meshCommand = { fileMesh->meshData, CullBackFace, drawSettings, depthSettings };

    DispatchDrawCommand(frameBuffer, viewport, &meshCommand);
}

void DrawSample(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, float xCoord, float yCoord, float time, uint32_t SampleIndex)
{
    switch (SampleIndex)
    {
        case 0:
            DrawSampleTriangle(frameBuffer, viewport, inputState);
            break;
        case 1:
            DrawSampleTriangleGrid(frameBuffer, viewport, inputState, xCoord, yCoord);
            break;
        case 2:
            DrawSampleRectangle(frameBuffer, viewport, inputState, time);
            break;
        case 3:
            DrawSampleCube(frameBuffer, viewport, inputState, time);
            break;
        case 4:
            DrawSampleCubeSet(frameBuffer, viewport, inputState, time);
            break;
        case 5:
            DrawMeshFromFile(UtahTeapot, frameBuffer, viewport, inputState, time);
            break;
        case 6:
            DrawMeshFromFile(MaleHead, frameBuffer, viewport, inputState, time);
            break;
        default:
            DrawSampleTriangle(frameBuffer, viewport, inputState);
            break;
    }
}