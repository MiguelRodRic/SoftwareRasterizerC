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
	uint32_t positionIndex;
	uint32_t normalIndex;
	uint32_t uvIndex;
} VertexIndex;

typedef struct
{
	float3* vertexPositions;
	float3* vertexNormals;
	float2* vertexUVs;
	VertexIndex* vertexIndices;
} MeshVertexAttributes; // Used for storage

typedef struct
{
	float4 vertexPosition;
	float3 vertexNormal;
	float2 vertexUVs;
} VertexAttributes; // Used in rasterization code

typedef struct
{
	uint32_t width;
	uint32_t height;
	uint32_t bpp;
	uint8_t* data;
} TextureData;

typedef struct
{
	float4x4 transform;
	float3x3 modelToWorld;
	float4 baseColor;
	MeshVertexAttributes vertexAttributes;
	uint32_t vertexCount;
	uint32_t indexCount;
	TextureData textureData;
	bool usingAlbedoTexture;
} Mesh;

typedef struct
{
	Mesh meshData;
	bool loaded;
} FileMesh;