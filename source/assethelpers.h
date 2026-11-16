#pragma once

#include <stdio.h>
#include <string.h>
#include "datahelpers.h"
#include "meshhelpers.h"

#define LINE_LENGTH 512

void LoadTextureData(const char* filename, TextureData* textureDataOut, uint32_t desiredChannels)
{
    textureDataOut->data = stbi_load(filename, &textureDataOut->width, &textureDataOut->height, &textureDataOut->bpp, desiredChannels);
}

void ReadObjFileAllocateInfo(FILE* fp, uint32_t* outVertexCount, uint32_t* outNormalCount, uint32_t* outUVCount, uint32_t* outIndexCount)
{
    char line[LINE_LENGTH];

    uint32_t vertexCount = 0;
    uint32_t normalCount = 0;
    uint32_t uvCount = 0;
    uint32_t indexCount = 0;

    while (fgets(line, LINE_LENGTH, fp) != NULL)
    {
        if (strncmp(line, "v ", 2) == 0)
        {
            ++vertexCount;
        }
        else if (strncmp(line, "vn ", 3) == 0)
        {
            ++normalCount;
        }
        else if (strncmp(line, "vt ", 3) == 0)
        {
            ++uvCount;
        }
        else if (strncmp(line, "f ", 2) == 0)
        {
            uint32_t index0, index1, index2, index3;
            int indicesRead = sscanf_s(line, "f %d/%*d/%*d %d/%*d/%*d %d/%*d/%*d %d/%*d/%*d", &index0, &index1, &index2, &index3);
            if (indicesRead == 4)
            {
                indexCount += 6;
            }
            else if (indicesRead == 3)
            {
                indexCount += 3;
            }
        }
    }

    *outVertexCount = vertexCount;
    *outNormalCount = normalCount;
    *outUVCount = uvCount;

    *outIndexCount = indexCount;

    return;
}

void ReadObjFileVertexData(FILE* fp, Mesh* meshData, uint32_t allocatedVertexCount, uint32_t allocatedNormalCount, uint32_t allocatedUVCount, uint32_t allocatedIndexCount)
{
    char line[LINE_LENGTH];

    uint32_t vertexCount = 0;
    uint32_t normalCount = 0;
    uint32_t uvCount = 0;
    uint32_t indexCount = 0;

    while (fgets(line, LINE_LENGTH, fp) != NULL)
    {
        if (strncmp(line, "v ", 2) == 0 && vertexCount < allocatedVertexCount)
        {
            float3 vertex;
            if (sscanf_s(line, "v %f %f %f", &vertex.x, &vertex.y, &vertex.z) == 3)
            {
                meshData->vertexAttributes.vertexPositions[vertexCount++] = vertex;
            }
        }
        else if (strncmp(line, "vn ", 3) == 0 && normalCount < allocatedNormalCount)
        {
            float3 normal;
            if (sscanf_s(line, "vn %f %f %f", &normal.x, &normal.y, &normal.z) == 3)
            {
                meshData->vertexAttributes.vertexNormals[normalCount++] = normal;
            }
        }
        else if (strncmp(line, "vt ", 3) == 0 && uvCount < allocatedUVCount)
        {
            float2 uv;
            if (sscanf_s(line, "vt %f %f", &uv.x, &uv.y) == 2)
            {
                meshData->vertexAttributes.vertexUVs[uvCount++] = uv;
            }
        }
        else if (strncmp(line, "f ", 2) == 0)
        {
            uint32_t vertexIndex0, vertexIndex1, vertexIndex2, vertexIndex3;
            uint32_t normalIndex0, normalIndex1, normalIndex2, normalIndex3;
            uint32_t uvIndex0, uvIndex1, uvIndex2, uvIndex3;
            int indicesRead = sscanf_s(line, "f %d/%d/%d %d/%d/%d %d/%d/%d %d/%d/%d",
                &vertexIndex0, &uvIndex0, &normalIndex0,
                &vertexIndex1, &uvIndex1, &normalIndex1,
                &vertexIndex2, &uvIndex2, &normalIndex2,
                &vertexIndex3, &uvIndex3, &normalIndex3
            );

            if (indicesRead == 12 && (indexCount + 5) < allocatedIndexCount)
            {
                meshData->vertexAttributes.vertexIndices[indexCount++] = (VertexIndex){ (vertexIndex0 - 1), (normalIndex0 - 1), (uvIndex0 - 1) };
                meshData->vertexAttributes.vertexIndices[indexCount++] = (VertexIndex){ (vertexIndex1 - 1), (normalIndex1 - 1), (uvIndex1 - 1) };
                meshData->vertexAttributes.vertexIndices[indexCount++] = (VertexIndex){ (vertexIndex2 - 1), (normalIndex2 - 1), (uvIndex2 - 1) };

                meshData->vertexAttributes.vertexIndices[indexCount++] = (VertexIndex){ (vertexIndex0 - 1), (normalIndex0 - 1), (uvIndex0 - 1) };
                meshData->vertexAttributes.vertexIndices[indexCount++] = (VertexIndex){ (vertexIndex2 - 1), (normalIndex2 - 1), (uvIndex2 - 1) };
                meshData->vertexAttributes.vertexIndices[indexCount++] = (VertexIndex){ (vertexIndex3 - 1), (normalIndex3 - 1), (uvIndex3 - 1) };

            }
            else if (indicesRead == 9 && (indexCount + 2) < allocatedIndexCount)
            {
                meshData->vertexAttributes.vertexIndices[indexCount++] = (VertexIndex){ (vertexIndex0 - 1), (normalIndex0 - 1), (uvIndex0 - 1) };
                meshData->vertexAttributes.vertexIndices[indexCount++] = (VertexIndex){ (vertexIndex1 - 1), (normalIndex1 - 1), (uvIndex1 - 1) };
                meshData->vertexAttributes.vertexIndices[indexCount++] = (VertexIndex){ (vertexIndex2 - 1), (normalIndex2 - 1), (uvIndex2 - 1) };
            }
        }
    }

    return;
}

void LoadMeshFromObjFile(const char* filename, FileMesh* mesh)
{
    FILE* fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Unable to open file.");
        return;
    }

    uint32_t vertexCount, normalCount, uvCount, indexCount;
    ReadObjFileAllocateInfo(fp, &vertexCount, &normalCount, &uvCount, &indexCount);

    mesh->meshData.vertexAttributes.vertexPositions = (float3*)malloc(vertexCount * sizeof(float3));
    mesh->meshData.vertexAttributes.vertexNormals = (float3*)malloc(normalCount * sizeof(float3));
    mesh->meshData.vertexAttributes.vertexUVs = (float2*)malloc(uvCount * sizeof(float2));
    if (indexCount > 0)
    {
        mesh->meshData.vertexAttributes.vertexIndices = (VertexIndex*)malloc(indexCount * sizeof(VertexIndex));
        mesh->meshData.indexCount = indexCount;
    }
    else
    {
        mesh->meshData.vertexCount = vertexCount;
    }

    rewind(fp);

    ReadObjFileVertexData(fp, &mesh->meshData, vertexCount, normalCount, uvCount, indexCount);

    fclose(fp);
}
