#pragma once

#include "datahelpers.h"
#include "meshhelpers.h"

#define FILE_MESH_COUNT 8

const char* meshFileNames[] =
{
    "assets/utah_teapot.obj",
    "assets/model.obj",
    "assets/Gun.obj",
    "assets/sting-sword.obj",
};

const char* meshAlbedoFileNames[] =
{
    "assets/green_metal.jpg",
    "assets/concrete.jpg",
    "assets/concrete.jpg",
    "assets/concrete.jpg",
};

enum FileMeshSamples
{
    UtahTeapot,
    Cube,
    Revolver,
    Sting,
    // Insert new meshes here
    FileMeshCount,
    FileMeshMax = FILE_MESH_COUNT
};

FileMesh fileMeshes[FILE_MESH_COUNT];

struct
{
    float3 triangleVertices[3];
    float3 triangleColors[3];
    uint32_t triangleVertexCount;

    float3 rectangleVertices[4];
    float3 rectangleColors[4];
    VertexIndex rectangleIndices[6];
    uint32_t rectangleIndexCount;

    float3 cubeVertices[24];
    float3 cubeColors[24];
    VertexIndex cubeIndices[36];
    uint32_t cubeIndexCount;
} SampleMeshes =
{
    .triangleVertices =
    {
        { 0.0f, 0.5f, 0.0f },
        { -0.5f, -0.5f, 0.0f },
        { 0.5f, -0.5f, 0.0f },
    },
    .triangleColors =
    {
        { 1.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f },
        { 0.0f, 0.0f, 1.0f }
    },
    .triangleVertexCount = 3,


    .rectangleVertices =
    {
        { -0.5f, -0.5f, 0.0f},
        { -0.5f,  0.5f, 0.0f},
        { 0.5f, -0.5f, 0.0f},
        { 0.5f,  0.5f, 0.0f}
    },
    .rectangleColors =
    {
        { 0.0f, 0.0f, 0.0f },
        { 1.0f, 0.0f, 0.0f },
        { 0.0f, 1.0f, 0.0f },
        { 1.0f, 1.0f, 0.0f }
    },
    .rectangleIndices =
    {
        {{ 0}, { 0}, { 0}},
        {{ 1}, { 1}, { 1}},
        {{ 2}, { 2}, { 2}},
        {{ 2}, { 2}, { 2}},
        {{ 1}, { 1}, { 1}},
        {{ 3}, { 3}, { 3}},
    },
    .rectangleIndexCount = 6,

    .cubeVertices =
    {
        // -X face
        {-1.0f, -1.0f, -1.0f},
        {-1.0f,  1.0f, -1.0f},
        {-1.0f, -1.0f,  1.0f},
        {-1.0f,  1.0f,  1.0f},

        // +X face
        { 1.0f, -1.0f, -1.0f},
        { 1.0f,  1.0f, -1.0f},
        { 1.0f, -1.0f,  1.0f},
        { 1.0f,  1.0f,  1.0f},

        // -Y face
        {-1.0f, -1.0f, -1.0f},
        { 1.0f, -1.0f, -1.0f},
        {-1.0f, -1.0f,  1.0f},
        { 1.0f, -1.0f,  1.0f},

        // +Y face
        {-1.0f,  1.0f, -1.0f},
        { 1.0f,  1.0f, -1.0f},
        {-1.0f,  1.0f,  1.0f},
        { 1.0f,  1.0f,  1.0f},

        // -Z face
        {-1.0f, -1.0f, -1.0f},
        { 1.0f, -1.0f, -1.0f},
        {-1.0f,  1.0f, -1.0f},
        { 1.0f,  1.0f, -1.0f},

        // +Z face
        {-1.0f, -1.0f,  1.0f},
        { 1.0f, -1.0f,  1.0f},
        {-1.0f,  1.0f,  1.0f},
        { 1.0f,  1.0f,  1.0f}
    },
    .cubeColors =
    {
        // -X face
        {0.f, 1.f, 1.f},
        {0.f, 1.f, 1.f},
        {0.f, 1.f, 1.f},
        {0.f, 1.f, 1.f},

        // +X face
        {1.f, 0.f, 0.f},
        {1.f, 0.f, 0.f},
        {1.f, 0.f, 0.f},
        {1.f, 0.f, 0.f},

        // -Y face
        {1.f, 0.f, 1.f},
        {1.f, 0.f, 1.f},
        {1.f, 0.f, 1.f},
        {1.f, 0.f, 1.f},

        // +Y face
        {0.f, 1.f, 0.f},
        {0.f, 1.f, 0.f},
        {0.f, 1.f, 0.f},
        {0.f, 1.f, 0.f},

        // -Z face
        {1.f, 1.f, 0.f},
        {1.f, 1.f, 0.f},
        {1.f, 1.f, 0.f},
        {1.f, 1.f, 0.f},

        // +Z face
        {0.f, 0.f, 1.f},
        {0.f, 0.f, 1.f},
        {0.f, 0.f, 1.f},
        {0.f, 0.f, 1.f}
    },
    .cubeIndices =
    {
        // -X face
        {{ 0}, { 0}, { 0}},
        {{ 2}, { 2}, { 2}},
        {{ 1}, { 1}, { 1}},
        {{ 1}, { 1}, { 1}},
        {{ 2}, { 2}, { 2}},
        {{ 3}, { 3}, { 3}},

        // +X face
        {{ 4}, { 4}, { 4}},
        {{ 5}, { 5}, { 5}},
        {{ 6}, { 6}, { 6}},
        {{ 6}, { 6}, { 6}},
        {{ 5}, { 5}, { 5}},
        {{ 7}, { 7}, { 7}},

        // -Y face
        {{ 8}, { 8}, { 8}},
        {{ 9}, { 9}, { 9}},
        {{10}, {10}, {10}},
        {{10}, {10}, {10}},
        {{ 9}, { 9}, { 9}},
        {{11}, {11}, {11}},

        // +Y face
        {{12}, {12}, {12}},
        {{14}, {14}, {14}},
        {{13}, {13}, {13}},
        {{14}, {14}, {14}},
        {{15}, {15}, {15}},
        {{13}, {13}, {13}},

        // -Z face
        {{16}, {16}, {16}},
        {{18}, {18}, {18}},
        {{17}, {17}, {17}},
        {{17}, {17}, {17}},
        {{18}, {18}, {18}},
        {{19}, {19}, {19}},

        // +Z face
        {{20}, {20}, {20}},
        {{21}, {21}, {21}},
        {{22}, {22}, {22}},
        {{21}, {21}, {21}},
        {{23}, {23}, {23}},
        {{22}, {22}, {22}},
    },
    .cubeIndexCount = 36,
        
};

Mesh GetTriangleSampleMesh()
{
    MeshVertexAttributes vertexAttributes;
    vertexAttributes.vertexPositions = SampleMeshes.triangleVertices;
    vertexAttributes.vertexNormals = SampleMeshes.triangleColors;
    vertexAttributes.vertexUVs = NULL;
    vertexAttributes.vertexIndices = NULL;

    Mesh triangleMesh;
    triangleMesh.transform = GetIdentity4x4();
    triangleMesh.baseColor = (float4){ 1.0f, 0.0f, 0.0, 1.0f };
    triangleMesh.vertexAttributes = vertexAttributes;
    triangleMesh.vertexCount = SampleMeshes.triangleVertexCount;
    triangleMesh.textureData.width = 0;
    triangleMesh.textureData.height = 0;
    triangleMesh.textureData.bpp = 0;
    triangleMesh.textureData.data = NULL;
    triangleMesh.usingAlbedoTexture = false;
    
    return triangleMesh;
}

Mesh GetRectangleSampleMesh()
{
    MeshVertexAttributes vertexAttributes;
    vertexAttributes.vertexPositions = SampleMeshes.rectangleVertices;
    vertexAttributes.vertexNormals = SampleMeshes.rectangleColors;
    vertexAttributes.vertexUVs = NULL;
    vertexAttributes.vertexIndices = SampleMeshes.rectangleIndices;

    Mesh rectangleMesh;
    rectangleMesh.transform = GetIdentity4x4();
    rectangleMesh.baseColor = (float4){ 1.0f, 0.0f, 0.0, 1.0f };
    rectangleMesh.vertexAttributes = vertexAttributes;
    rectangleMesh.indexCount = SampleMeshes.rectangleIndexCount;
    rectangleMesh.textureData.width = 0;
    rectangleMesh.textureData.height = 0;
    rectangleMesh.textureData.bpp = 0;
    rectangleMesh.textureData.data = NULL;
    rectangleMesh.usingAlbedoTexture = false;

    return rectangleMesh;
}

Mesh GetCubeSampleMesh()
{
    MeshVertexAttributes vertexAttributes;
    vertexAttributes.vertexPositions = SampleMeshes.cubeVertices;
    vertexAttributes.vertexNormals = SampleMeshes.cubeColors;
    vertexAttributes.vertexUVs = NULL;
    vertexAttributes.vertexIndices = SampleMeshes.cubeIndices;

    Mesh cubeMesh;
    cubeMesh.transform = GetIdentity4x4();
    cubeMesh.baseColor = (float4){ 1.0f, 0.0f, 0.0, 1.0f };
    cubeMesh.vertexAttributes = vertexAttributes;
    cubeMesh.indexCount = SampleMeshes.cubeIndexCount;
    cubeMesh.textureData.width = 0;
    cubeMesh.textureData.height = 0;
    cubeMesh.textureData.bpp = 0;
    cubeMesh.textureData.data = NULL;
    cubeMesh.usingAlbedoTexture = false;

    return cubeMesh;
}

void ReleaseLoadedMeshes()
{
    for (uint32_t meshIndex = 0; meshIndex < FileMeshCount; ++meshIndex)
    {
        FileMesh* mesh = &fileMeshes[meshIndex];

        if (mesh->loaded)
        {

            if (mesh->meshData.vertexAttributes.vertexNormals != NULL)
            {
                free(mesh->meshData.vertexAttributes.vertexNormals);
            }
            if (mesh->meshData.vertexAttributes.vertexPositions != NULL)
            {
                free(mesh->meshData.vertexAttributes.vertexPositions);
            }
            if (mesh->meshData.vertexAttributes.vertexUVs != NULL)
            {
                free(mesh->meshData.vertexAttributes.vertexUVs);
            }
            if (mesh->meshData.vertexAttributes.vertexIndices != NULL)
            {
                free(mesh->meshData.vertexAttributes.vertexIndices);
            }
            if (mesh->meshData.usingAlbedoTexture && mesh->meshData.textureData.data != NULL)
            {
                stbi_image_free(mesh->meshData.textureData.data);
            }
        }
    }
}