#pragma once

#include "datahelpers.h"

enum CullMode
{
	CullNone,
	CullFrontFace, // CCW
	CullBackFace // CW
};

typedef struct
{
	uint32_t vertexIndices[3];
	uint32_t normalIndices[3];
	uint32_t uvIndices[3];
} TriangleIndices;

typedef struct
{
	float3* vertexPositions;
	float3* vertexColors;
	float2* vertexUVs;
} MeshVertexAttributes; // Used for storage

typedef struct
{
	float4 vertexPosition;
	float3 vertexColor;
	float2 vertexUVs;
} VertexAttributes; // Used in rasterization code

typedef struct
{
	float4x4 transform;
	float4 baseColor;
	MeshVertexAttributes vertexAttributes;
	uint32_t* indices;
	union
	{
		uint32_t vertexCount;
		uint32_t indexCount;
	}counts;
} Mesh;

