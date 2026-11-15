#pragma once

#include <stdio.h>
#include <string.h>
#include "datahelpers.h"
#include "meshhelpers.h"

#define LINE_LENGTH 512

void ReadObjFileAllocateInfo(FILE* fp, uint32_t* outVertexCount, uint32_t* outIndexCount)
{
    char line[LINE_LENGTH];

    uint32_t vertexCount = 0;
    uint32_t indexCount = 0;
    uint32_t normalCount = 0;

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

    if (vertexCount != normalCount)
    {
        printf("Error while reading mesh, mismatch between number of vertices and number of vertex normals \n");
    }

    *outVertexCount = vertexCount;
    *outIndexCount = indexCount;

    return;
}

void ReadObjFileVertexData(FILE* fp, Mesh* meshData, uint32_t allocatedVertexCount, uint32_t allocatedIndexCount)
{
    char line[LINE_LENGTH];

    uint32_t vertexCount = 0;
    uint32_t normalCount = 0;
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
        else if (strncmp(line, "vn ", 3) == 0 && normalCount < allocatedVertexCount)
        {
            float3 normal;
            if (sscanf_s(line, "vn %f %f %f", &normal.x, &normal.y, &normal.z) == 3)
            {
                meshData->vertexAttributes.vertexColors[normalCount++] = Float3Abs(normal);
            }
        }
        else if (strncmp(line, "f ", 2) == 0)
        {
            uint32_t index0, index1, index2, index3;
            int indicesRead = sscanf_s(line, "f %d/%*d/%*d %d/%*d/%*d %d/%*d/%*d %d/%*d/%*d", &index0, &index1, &index2, &index3);

            if (indicesRead == 4 && (indexCount + 5) < allocatedIndexCount)
            {
                meshData->indices[indexCount++] = (index0 - 1);
                meshData->indices[indexCount++] = (index1 - 1);
                meshData->indices[indexCount++] = (index2 - 1);

                meshData->indices[indexCount++] = (index0 - 1);
                meshData->indices[indexCount++] = (index2 - 1);
                meshData->indices[indexCount++] = (index3 - 1);
            }
            else if (indicesRead == 3 && (indexCount + 2) < allocatedIndexCount)
            {
                meshData->indices[indexCount++] = (index0 - 1);
                meshData->indices[indexCount++] = (index1 - 1);
                meshData->indices[indexCount++] = (index2 - 1);
            }
        }
    }

    return;
}

void LoadMeshFromObjFile(const char* filename, FileMesh* mesh)
{
    uint32_t vertexCount, indexCount;
    FILE* fp = fopen(filename, "r");

    if (fp == NULL) {
        printf("Unable to open file.");
        return;
    }

    ReadObjFileAllocateInfo(fp, &vertexCount, &indexCount);

    mesh->meshData.vertexAttributes.vertexColors = (float3*)malloc(vertexCount * sizeof(float3));
    mesh->meshData.vertexAttributes.vertexPositions = (float3*)malloc(vertexCount * sizeof(float3));
    if (indexCount > 0)
    {
        mesh->meshData.indices = (uint32_t*)malloc(indexCount * sizeof(uint32_t));
        mesh->meshData.counts.indexCount = indexCount;
    }
    else
    {
        mesh->meshData.counts.vertexCount = vertexCount;
    }

    rewind(fp);

    ReadObjFileVertexData(fp, &mesh->meshData, vertexCount, indexCount);

    fclose(fp);
}
