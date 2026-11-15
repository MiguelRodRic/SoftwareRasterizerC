#pragma once

#include "datahelpers.h"
#include "meshhelpers.h"

#define FILE_MESH_COUNT 8

const char* meshFileNames[] =
{
    "assets/utah_teapot_detailed.obj",
    "assets/model.obj",
    "assets/Gun.obj",
    "assets/sting-sword.obj",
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

typedef struct
{
    Mesh meshData;
    bool loaded;
} FileMesh;

FileMesh fileMeshes[FILE_MESH_COUNT];

struct
{
    float3 triangleVertices[3];
    float3 triangleColors[3];
    uint32_t triangleVertexCount;

    float3 rectangleVertices[4];
    float3 rectangleColors[4];
    uint32_t rectangleIndices[6];
    uint32_t rectangleIndexCount;

    float3 cubeVertices[24];
    float3 cubeColors[24];
    uint32_t cubeIndices[36];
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
        0, 1, 2,
        2, 1, 3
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
         0,  2,  1,
         1,  2,  3,

         // +X face
          4,  5,  6,
          6,  5,  7,

          // -Y face
           8, 9, 10,
          10, 9, 11,

          // +Y face
          12, 14, 13,
          14, 15, 13,

          // -Z face
          16, 18, 17,
          17, 18, 19,

          // +Z face
          20, 21, 22,
          21, 23, 22
    },
    .cubeIndexCount = 36,
        
};

Mesh GetTriangleSampleMesh()
{
    MeshVertexAttributes vertexAttributes;
    vertexAttributes.vertexPositions = SampleMeshes.triangleVertices;
    vertexAttributes.vertexColors = SampleMeshes.triangleColors;

    Mesh triangleMesh;
    triangleMesh.transform = GetIdentity4x4();
    triangleMesh.baseColor = (float4){ 1.0f, 0.0f, 0.0, 1.0f };
    triangleMesh.vertexAttributes = vertexAttributes;
    triangleMesh.counts.vertexCount = SampleMeshes.triangleVertexCount;
    triangleMesh.indices = NULL;
    
    return triangleMesh;
}

Mesh GetRectangleSampleMesh()
{
    MeshVertexAttributes vertexAttributes;
    vertexAttributes.vertexPositions = SampleMeshes.rectangleVertices;
    vertexAttributes.vertexColors = SampleMeshes.rectangleColors;

    Mesh rectangleMesh;
    rectangleMesh.transform = GetIdentity4x4();
    rectangleMesh.baseColor = (float4){ 1.0f, 0.0f, 0.0, 1.0f };
    rectangleMesh.vertexAttributes = vertexAttributes;
    rectangleMesh.indices = SampleMeshes.rectangleIndices;
    rectangleMesh.counts.indexCount = SampleMeshes.rectangleIndexCount;

    return rectangleMesh;
}

Mesh GetCubeSampleMesh()
{
    MeshVertexAttributes vertexAttributes;
    vertexAttributes.vertexPositions = SampleMeshes.cubeVertices;
    vertexAttributes.vertexColors = SampleMeshes.cubeColors;

    Mesh cubeMesh;
    cubeMesh.transform = GetIdentity4x4();
    cubeMesh.baseColor = (float4){ 1.0f, 0.0f, 0.0, 1.0f };
    cubeMesh.vertexAttributes = vertexAttributes;
    cubeMesh.indices = SampleMeshes.cubeIndices;
    cubeMesh.counts.indexCount = SampleMeshes.cubeIndexCount;

    return cubeMesh;
}

void ReleaseLoadedMeshes()
{
    for (uint32_t meshIndex = 0; meshIndex < FileMeshCount; ++meshIndex)
    {
        FileMesh* mesh = &fileMeshes[meshIndex];

        if (mesh->loaded)
        {
            free(mesh->meshData.vertexAttributes.vertexColors);
            free(mesh->meshData.vertexAttributes.vertexPositions);

            if (mesh->meshData.indices != NULL)
            {
                free(mesh->meshData.indices);
            }
        }
    }
}