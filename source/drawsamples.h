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

void DrawSampleRectangle(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, LightingData lightData, float time)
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

    DrawCmd rectangleCommand = { rectangleMesh, lightData, CullNone, drawSettings, depthSettings };

    DispatchDrawCommand(frameBuffer, viewport, &rectangleCommand);
}

void DrawSampleCube(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, LightingData lightData, float time)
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

    DrawCmd cubeCommand = { cubeMesh, lightData, CullBackFace, drawSettings, depthSettings };

    DispatchDrawCommand(frameBuffer, viewport, &cubeCommand);
}

void DrawSampleCubeSet(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, LightingData lightData, float time)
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

        DrawCmd cubeCommand = { cubeMesh, lightData, CullBackFace, drawSettings, depthSettings };

        DispatchDrawCommand(frameBuffer, viewport, &cubeCommand);
    }
}

void DrawSampleTriangle(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, LightingData lightData)
{
    Mesh triangleMesh = GetTriangleSampleMesh();

    float4x4 model = GetInputTransformMatrix(inputState);

    float3x3 invModel = InverseMatrix3x3(Get3x3From4x4(model));
    triangleMesh.modelToWorld = Transpose3x3(invModel);

    triangleMesh.transform = MatrixMul(&model, &triangleMesh.transform);

    DrawSettings drawSettings = { false, false };

    DepthSettings depthSettings = { true, Less };

    DrawCmd triangleCommand = { triangleMesh, lightData, CullNone, drawSettings, depthSettings };

    DispatchDrawCommand(frameBuffer, viewport, &triangleCommand);
}

void DrawMeshFromFile(enum FileMeshSamples meshSample, FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, LightingData lightData, float time)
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

    DrawCmd meshCommand = { fileMesh->meshData, lightData, CullBackFace, drawSettings, depthSettings };

    DispatchDrawCommand(frameBuffer, viewport, &meshCommand);
}

void DrawSample(FrameBuffer* frameBuffer, Viewport* viewport, InputState* inputState, float xCoord, float yCoord, float time, uint32_t SampleIndex)
{
    LightingData lightData;
    lightData.directionalLightColor = (float3){ 1.0f, 1.0f, 1.0f };
    float3 lightPivot = (float3){ 0.0f, 50.0f, 0.0f };
    float radius = 50.0f;
    lightData.directionalLightDirection = Float3Normalize(GetPointInCircle(lightPivot, radius, time * 1.5f));

    switch (SampleIndex)
    {
        case 1:
            DrawSampleRectangle(frameBuffer, viewport, inputState, lightData, time);
            break;
        case 2:
            DrawSampleCube(frameBuffer, viewport, inputState, lightData, time);
            break;
        case 3:
            DrawSampleCubeSet(frameBuffer, viewport, inputState, lightData, time);
            break;
        case 4:
            DrawMeshFromFile(UtahTeapot, frameBuffer, viewport, inputState, lightData, time);
            break;
        case 5:
            DrawMeshFromFile(MaleHead, frameBuffer, viewport, inputState, lightData, time);
            break;
        case 0:
        default:
            DrawSampleTriangle(frameBuffer, viewport, inputState, lightData);
            break;
    }
}