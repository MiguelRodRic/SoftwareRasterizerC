#pragma once

#include "datahelpers.h"

#define MSAA4_SAMPLE_COUNT 4
#define MSAA4_RESOLVE_MASK 0

typedef struct
{
	uint16_t viewMinX, viewMaxX, viewMinY, viewMaxY, width, height;
} Viewport;

typedef struct
{
	uintColor* colorBuffer;
	uint32_t* depthBuffer;
	float3* msaaSampleColors;
	uint32_t* msaaSampleDepths;
	uint32_t imageWidth;
	uint32_t imageHeight;
} FrameBuffer;

enum DepthTestMode
{
	Never,
	Always,
	Less,
	LessEqual,
	Greater,
	GreaterEqual,
	Equal,
	NotEqual
};

typedef struct
{
	bool writesDepth;
	enum DepthTestMode depthMode;
} DepthSettings;

typedef struct
{
	Mesh mesh;
	enum CullMode cullmode;
	DepthSettings depthSettings;
} DrawCmd;

typedef struct
{
	float det01PCorner;
	float det12PCorner;
	float det20PCorner;
	float det01PCornerMSAA[4];
	float det12PCornerMSAA[4];
	float det20PCornerMSAA[4];
	float det01PRowOffset;
	float det12PRowOffset;
	float det20PRowOffset;
	float det01PStepX;
	float det12PStepX;
	float det20PStepX;
	float det01PStepY;
	float det12PStepY;
	float det20PStepY;
} EdgeFunctions;

enum TileVisibilityMode
{
	Unknown,
	All,
	None,
	Some
};

bool ShouldTriangleBeCulled(bool triangleIsCCW, enum CullMode triangleCullMode)
{
	if (triangleCullMode == CullNone)
	{
		return false;
	}
	else if (triangleCullMode == CullBackFace)
	{
		return !triangleIsCCW;
	}
	else // Cull front face
	{
		return triangleIsCCW;
	}
}

float3 GetBarycentricCoefficients(float determinant01P, float determinant12P, float determinant20P, float3 verticesPositionW)
{
	float3 coefficients =
	{
		determinant12P * verticesPositionW.x,
		determinant20P * verticesPositionW.y,
		determinant01P * verticesPositionW.z
	};

	float coefficientSumRcp = 1.0f / (coefficients.x + coefficients.y + coefficients.z);

	coefficients.x *= coefficientSumRcp;
	coefficients.y *= coefficientSumRcp;
	coefficients.z *= coefficientSumRcp;

	return coefficients;
}

float3 Float3GetTriangleInterpolatedValues(float3 barycentricCoefficients, float3 vertex0Value, float3 vertex1Value, float3 vertex2Value)
{
	return (float3)
	{
		(vertex0Value.x * barycentricCoefficients.x) + (vertex1Value.x * barycentricCoefficients.y) + (vertex2Value.x * barycentricCoefficients.z),
		(vertex0Value.y * barycentricCoefficients.x) + (vertex1Value.y * barycentricCoefficients.y) + (vertex2Value.y * barycentricCoefficients.z),
		(vertex0Value.z * barycentricCoefficients.x) + (vertex1Value.z * barycentricCoefficients.y) + (vertex2Value.z * barycentricCoefficients.z)
	};
}

float2 Float2GetTriangleInterpolatedValues(float3 barycentricCoefficients, float2 vertex0Value, float2 vertex1Value, float2 vertex2Value)
{
	return (float2)
	{
		(vertex0Value.x * barycentricCoefficients.x) + (vertex1Value.x * barycentricCoefficients.y) + (vertex2Value.x * barycentricCoefficients.z),
			(vertex0Value.y * barycentricCoefficients.x) + (vertex1Value.y * barycentricCoefficients.y) + (vertex2Value.y * barycentricCoefficients.z)
	};
}

uintColor* GetImageColorAt(FrameBuffer* image, const uint32_t x, const uint32_t y)
{
	const uint32_t index = (image->imageWidth * y) + x;
	return &image->colorBuffer[index];
}

float3* GetMSAASampleColorAt(FrameBuffer* image, const uint32_t x, const uint32_t y, const uint32_t sampleIndex)
{
	const uint32_t index = (image->imageWidth * y * MSAA4_SAMPLE_COUNT) + x * MSAA4_SAMPLE_COUNT;
	return &image->msaaSampleColors[index + sampleIndex];
}

uint32_t* GetPixelDepthAt(FrameBuffer* image, const uint32_t x, const uint32_t y)
{
	const uint32_t index = (image->imageWidth * y) + x;
	return &image->depthBuffer[index];
}

uint32_t* GetMSAASampleDepthAt(FrameBuffer* image, const uint32_t x, const uint32_t y, const uint32_t sampleIndex)
{
	const uint32_t index = (image->imageWidth * y * MSAA4_SAMPLE_COUNT) + x * MSAA4_SAMPLE_COUNT;
	return &image->msaaSampleDepths[index + sampleIndex];
}

void ResolveMSAASamples(FrameBuffer* image)
{
	for (uint32_t y = 0; y < image->imageHeight; ++y)
	{
		for (uint32_t x = 0; x < image->imageWidth; ++x)
		{
			if (*GetPixelDepthAt(image, x, y) == MSAA4_RESOLVE_MASK)
			{
				const uint32_t index = (image->imageWidth * y * MSAA4_SAMPLE_COUNT) + x * MSAA4_SAMPLE_COUNT;
				float3 resolvedColor = (float3){ 0 };
#if SIMD_SUPPORT
				simdVec zero = _mm_set1_ps(0.0f);

				simdVecInt msaaDepths = _mm_load_si128((simdVecInt*)&image->msaaSampleDepths[index]);
				simdVecInt noDepth = _mm_set1_epi32(UINT32_MAX);
				simdMask depthMask = _mm_cmp_epi32_mask(msaaDepths, noDepth, _MM_CMPINT_LT);

				simdVec msaaSamplesR = _mm_setr_ps(image->msaaSampleColors[index].x, image->msaaSampleColors[index + 1].x, image->msaaSampleColors[index + 2].x, image->msaaSampleColors[index + 3].x);
				simdVec msaaSamplesG = _mm_setr_ps(image->msaaSampleColors[index].y, image->msaaSampleColors[index + 1].y, image->msaaSampleColors[index + 2].y, image->msaaSampleColors[index + 3].y);
				simdVec msaaSamplesB = _mm_setr_ps(image->msaaSampleColors[index].z, image->msaaSampleColors[index + 1].z, image->msaaSampleColors[index + 2].z, image->msaaSampleColors[index + 3].z);
				simdVec background = _mm_set1_ps(1.0f);

				simdVec resolvedColorR = _mm_mask_add_ps(background, depthMask, zero, msaaSamplesR);
				simdVec resolvedColorG = _mm_mask_add_ps(background, depthMask, zero, msaaSamplesG);
				simdVec resolvedColorB = _mm_mask_add_ps(background, depthMask, zero, msaaSamplesB);
				
				resolvedColorR = _mm_hadd_ps(resolvedColorR, resolvedColorR);
				resolvedColorR = _mm_hadd_ps(resolvedColorR, resolvedColorR);

				resolvedColorG = _mm_hadd_ps(resolvedColorG, resolvedColorG);
				resolvedColorG = _mm_hadd_ps(resolvedColorG, resolvedColorG);

				resolvedColorB = _mm_hadd_ps(resolvedColorB, resolvedColorB);
				resolvedColorB = _mm_hadd_ps(resolvedColorB, resolvedColorB);

				resolvedColor = (float3){ _mm_cvtss_f32(resolvedColorR), _mm_cvtss_f32(resolvedColorG), _mm_cvtss_f32(resolvedColorB) };
#else
				for (uint32_t sampleIndex = 0; sampleIndex < MSAA4_SAMPLE_COUNT; ++sampleIndex)
				{
					if (image->msaaSampleDepths[index + sampleIndex] < UINT32_MAX)
					{
						resolvedColor = Float3Add(resolvedColor, image->msaaSampleColors[index + sampleIndex]);
					}
					else
					{
						resolvedColor = Float3Add(resolvedColor, (float3) { 1.0f, 1.0f, 1.0f });
					}
				}
#endif
				resolvedColor = Float3MulF(resolvedColor, 0.25f);
				float4 rgbaColor = AsPoint(resolvedColor);
				*GetImageColorAt(image, x, y) = Float4ToColorFast(rgbaColor);
			}
		}
	}
}

void ResolveMSAASamplesMultiThreaded(FrameBuffer* image, Viewport* threadViewport)
{
	for (uint32_t y = threadViewport->viewMinY; y < threadViewport->viewMaxY; ++y)
	{
		for (uint32_t x = threadViewport->viewMinX; x < threadViewport->viewMaxX; ++x)
		{
			if (*GetPixelDepthAt(image, x, y) == MSAA4_RESOLVE_MASK)
			{
				const uint32_t index = (image->imageWidth * y * MSAA4_SAMPLE_COUNT) + x * MSAA4_SAMPLE_COUNT;
				float3 resolvedColor = (float3){ 0 };
#if SIMD_SUPPORT
				simdVec zero = _mm_set1_ps(0.0f);

				simdVecInt msaaDepths = _mm_load_si128((simdVecInt*)&image->msaaSampleDepths[index]);
				simdVecInt noDepth = _mm_set1_epi32(UINT32_MAX);
				simdMask depthMask = _mm_cmp_epi32_mask(msaaDepths, noDepth, _MM_CMPINT_LT);

				simdVec msaaSamplesR = _mm_setr_ps(image->msaaSampleColors[index].x, image->msaaSampleColors[index + 1].x, image->msaaSampleColors[index + 2].x, image->msaaSampleColors[index + 3].x);
				simdVec msaaSamplesG = _mm_setr_ps(image->msaaSampleColors[index].y, image->msaaSampleColors[index + 1].y, image->msaaSampleColors[index + 2].y, image->msaaSampleColors[index + 3].y);
				simdVec msaaSamplesB = _mm_setr_ps(image->msaaSampleColors[index].z, image->msaaSampleColors[index + 1].z, image->msaaSampleColors[index + 2].z, image->msaaSampleColors[index + 3].z);
				simdVec background = _mm_set1_ps(1.0f);

				simdVec resolvedColorR = _mm_mask_add_ps(background, depthMask, zero, msaaSamplesR);
				simdVec resolvedColorG = _mm_mask_add_ps(background, depthMask, zero, msaaSamplesG);
				simdVec resolvedColorB = _mm_mask_add_ps(background, depthMask, zero, msaaSamplesB);

				resolvedColorR = _mm_hadd_ps(resolvedColorR, resolvedColorR);
				resolvedColorR = _mm_hadd_ps(resolvedColorR, resolvedColorR);

				resolvedColorG = _mm_hadd_ps(resolvedColorG, resolvedColorG);
				resolvedColorG = _mm_hadd_ps(resolvedColorG, resolvedColorG);

				resolvedColorB = _mm_hadd_ps(resolvedColorB, resolvedColorB);
				resolvedColorB = _mm_hadd_ps(resolvedColorB, resolvedColorB);

				resolvedColor = (float3){ _mm_cvtss_f32(resolvedColorR), _mm_cvtss_f32(resolvedColorG), _mm_cvtss_f32(resolvedColorB) };
#else
				for (uint32_t sampleIndex = 0; sampleIndex < MSAA4_SAMPLE_COUNT; ++sampleIndex)
				{
					if (image->msaaSampleDepths[index + sampleIndex] < UINT32_MAX)
					{
						resolvedColor = Float3Add(resolvedColor, image->msaaSampleColors[index + sampleIndex]);
					}
					else
					{
						resolvedColor = Float3Add(resolvedColor, (float3) { 1.0f, 1.0f, 1.0f });
					}
				}
#endif
				resolvedColor = Float3MulF(resolvedColor, 0.25f);
				float4 rgbaColor = AsPoint(resolvedColor);
				*GetImageColorAt(image, x, y) = Float4ToColorFast(rgbaColor);
			}
		}
	}
}

void Clear(FrameBuffer* frameBuffer, const float4 color)
{
	uintColor clearColor = Float4ToColorFast(color);
	for (uint32_t y = 0; y < frameBuffer->imageHeight; ++y)
	{
		int rowIndex = (frameBuffer->imageWidth * y);
		for (uint32_t x = 0; x < frameBuffer->imageWidth; ++x)
		{
			frameBuffer->colorBuffer[rowIndex + x] = clearColor;
		}
	}
}

void FastWhiteColorClear(FrameBuffer* frameBuffer)
{
	memset(&frameBuffer->colorBuffer[0], 0xFF, frameBuffer->imageHeight * frameBuffer->imageWidth * sizeof(uintColor));
}

void DepthClear(FrameBuffer* frameBuffer)
{
	memset(&frameBuffer->depthBuffer[0], UINT32_MAX, frameBuffer->imageHeight * frameBuffer->imageWidth * sizeof(uint32_t));
}

void MSAASampleClear(FrameBuffer* frameBuffer)
{
	memset(&frameBuffer->msaaSampleColors[0], 0x0, frameBuffer->imageHeight * frameBuffer->imageWidth * sizeof(float3) * MSAA4_SAMPLE_COUNT);
	memset(&frameBuffer->msaaSampleDepths[0], UINT32_MAX, frameBuffer->imageHeight * frameBuffer->imageWidth * sizeof(uint32_t) * MSAA4_SAMPLE_COUNT);
}

bool DepthTestPassed(uint32_t value, uint32_t bufferValue, enum DepthTestMode depthMode)
{
	switch (depthMode)
	{
		case Never:
			return false;
		case Less:
			return (value < bufferValue);
		case LessEqual:
			return (value <= bufferValue);
		case Greater:
			return (value > bufferValue);
		case GreaterEqual:
			return (value >= bufferValue);
		case Equal:
			return (value == bufferValue);
		case NotEqual:
			return (value != bufferValue);
		case Always:
		default:
			return true;
	}
}

AABB GetTriangleAABB(const float4 vertex0, const float4 vertex1, const float4 vertex2)
{
	AABB outAABB;

	outAABB.minX = (int)minF(minF(vertex0.x, vertex1.x), vertex2.x);
	outAABB.maxX = (int)maxF(maxF(vertex0.x, vertex1.x), vertex2.x);
	outAABB.minY = (int)minF(minF(vertex0.y, vertex1.y), vertex2.y);
	outAABB.maxY = (int)maxF(maxF(vertex0.y, vertex1.y), vertex2.y);

	return outAABB;
}

void ClampAABBToFrameBuffer(AABB* aabb, const FrameBuffer* frameBuffer)
{
	aabb->maxX = minI32(aabb->maxX, (frameBuffer->imageWidth - 1));
	aabb->minX = maxI32(aabb->minX, 0u);
	aabb->maxY = minI32(aabb->maxY, (frameBuffer->imageHeight - 1));
	aabb->minY = maxI32(aabb->minY, 0u);
}

void ClampAABBToViewport(AABB* aabb, const FrameBuffer* frameBuffer, const Viewport* viewport)
{
	AABB ViewPortBufferBounds =
	{
		maxU32(viewport->viewMinX, 0),
		minU32(viewport->viewMaxX, frameBuffer->imageWidth) - 1,
		maxU32(viewport->viewMinY, 0),
		minU32(viewport->viewMaxY, frameBuffer->imageHeight) - 1
	};

	aabb->maxX = minI32(aabb->maxX, ViewPortBufferBounds.maxX);
	aabb->minX = maxI32(aabb->minX, ViewPortBufferBounds.minX);
	aabb->maxY = minI32(aabb->maxY, ViewPortBufferBounds.maxY);
	aabb->minY = maxI32(aabb->minY, ViewPortBufferBounds.minY);
}

float4 NDCToViewportCoords(uint32_t width, uint32_t height, float4 coords)
{
	float4 viewportCoords =
	{
		width * (0.5f + 0.5f * coords.x),
		height * (0.5f - 0.5f * coords.y),
		coords.z,
		coords.w
	};
	return viewportCoords;
}

float4 ViewportCoordsToNDC(const Viewport* viewport, float4 coords)
{
	float4 NDCCoords =
	{
		(coords.x - viewport->viewMinX) / (viewport->width) * 2.0f - 1.0f,
		-((coords.y - viewport->viewMinY) / (viewport->height) * 2.0f - 1.0f),
		0.0f,
		0.0f
	};
	return NDCCoords;
}

VertexAttributes GenerateVertexAtClipIntersection(VertexAttributes* vertex0, VertexAttributes* vertex1, float value0, float value1)
{
	float t = value0 / (value0 - value1);

	float oneMinusT = 1.0f - t;

	float4 vertex0Position = Float4MulF(vertex0->vertexPosition, oneMinusT);
	float4 vertex1Position = Float4MulF(vertex1->vertexPosition, t);
	float3 vertex0Color = Float3MulF(vertex0->vertexNormal, oneMinusT);
	float3 vertex1Color = Float3MulF(vertex1->vertexNormal, t);

	VertexAttributes newVertex;
	newVertex.vertexPosition = Float4Add(vertex0Position, vertex1Position);
	newVertex.vertexNormal = Float3Add(vertex0Color, vertex1Color);

	return newVertex;
}

uint32_t ClipTriangle(float4 equation, VertexAttributes* inputVertices,VertexAttributes* generatedVertices, uint32_t clippedTriangleIndex)
{
	float vertex0Factors = Float4DotF(inputVertices[0].vertexPosition, equation);
	float vertex1Factors = Float4DotF(inputVertices[1].vertexPosition, equation);
	float vertex2Factors = Float4DotF(inputVertices[2].vertexPosition, equation);

	uint8_t clippingMask = (vertex0Factors < 0.0f ? 1 : 0) | (vertex1Factors < 0.0f ? 2 : 0) | (vertex2Factors < 0.0f ? 4 : 0);

	switch (clippingMask)
	{
		case 0x0:
			// All vertices are inside clip space, no clipping
			generatedVertices[clippedTriangleIndex++] = inputVertices[0];
			generatedVertices[clippedTriangleIndex++] = inputVertices[1];
			generatedVertices[clippedTriangleIndex++] = inputVertices[2];
			break;
		case 0x1:
			// Vertex 0 is outside clip space, generate vertices on the edges with the other 2 and map the respective triangles
			VertexAttributes generatedVertex01 = GenerateVertexAtClipIntersection(&inputVertices[0], &inputVertices[1], vertex0Factors, vertex1Factors);
			VertexAttributes generatedVertex02 = GenerateVertexAtClipIntersection(&inputVertices[0], &inputVertices[2], vertex0Factors, vertex2Factors);
			generatedVertices[clippedTriangleIndex++] = generatedVertex01;
			generatedVertices[clippedTriangleIndex++] = inputVertices[1];
			generatedVertices[clippedTriangleIndex++] = inputVertices[2];
			generatedVertices[clippedTriangleIndex++] = generatedVertex01;
			generatedVertices[clippedTriangleIndex++] = inputVertices[2];
			generatedVertices[clippedTriangleIndex++] = generatedVertex02;
			break;
		case 0x2:
			// Vertex 1 is outside clip space, generate vertices on the edges with the other 2 and map the respective triangles
			VertexAttributes generatedVertex10 = GenerateVertexAtClipIntersection(&inputVertices[1], &inputVertices[0], vertex1Factors, vertex0Factors);
			VertexAttributes generatedVertex12 = GenerateVertexAtClipIntersection(&inputVertices[1], &inputVertices[2], vertex1Factors, vertex2Factors);
			generatedVertices[clippedTriangleIndex++] = inputVertices[0];
			generatedVertices[clippedTriangleIndex++] = generatedVertex10;
			generatedVertices[clippedTriangleIndex++] = inputVertices[2];
			generatedVertices[clippedTriangleIndex++] = inputVertices[2];
			generatedVertices[clippedTriangleIndex++] = generatedVertex10;
			generatedVertices[clippedTriangleIndex++] = generatedVertex12;
			break;
		case 0x3:
			// Vertices 0 and 1 are outside clip space, generate new vertices with vertex 2 and map the resulting triangle
			generatedVertices[clippedTriangleIndex++] = GenerateVertexAtClipIntersection(&inputVertices[0], &inputVertices[2], vertex0Factors, vertex2Factors);
			generatedVertices[clippedTriangleIndex++] = GenerateVertexAtClipIntersection(&inputVertices[1], &inputVertices[2], vertex1Factors, vertex2Factors);
			generatedVertices[clippedTriangleIndex++] = inputVertices[2];
			break;
		case 0x4:		
			// Vertex 2 is outside clip space, generate vertices on the edges with the other 2 and map the respective triangles
			VertexAttributes generatedVertex20 = GenerateVertexAtClipIntersection(&inputVertices[2], &inputVertices[0], vertex2Factors, vertex0Factors);
			VertexAttributes generatedVertex21 = GenerateVertexAtClipIntersection(&inputVertices[2], &inputVertices[1], vertex2Factors, vertex1Factors);
			generatedVertices[clippedTriangleIndex++] = inputVertices[0];
			generatedVertices[clippedTriangleIndex++] = inputVertices[1];
			generatedVertices[clippedTriangleIndex++] = generatedVertex20;
			generatedVertices[clippedTriangleIndex++] = generatedVertex20;
			generatedVertices[clippedTriangleIndex++] = inputVertices[1];
			generatedVertices[clippedTriangleIndex++] = generatedVertex21;
			break;
		case 0x5:
			// Vertices 0 and 2 are outside clip space, generate new vertices with vertex 1 and map the resulting triangle
			generatedVertices[clippedTriangleIndex++] = GenerateVertexAtClipIntersection(&inputVertices[0], &inputVertices[1], vertex0Factors, vertex1Factors);
			generatedVertices[clippedTriangleIndex++] = inputVertices[1];
			generatedVertices[clippedTriangleIndex++] = GenerateVertexAtClipIntersection(&inputVertices[2], &inputVertices[1], vertex2Factors, vertex1Factors);
			break;
		case 0x6:
			// Vertices 1 and 2 are outside clip space, generate new vertices with vertex 0 and map the resulting triangle
			generatedVertices[clippedTriangleIndex++] = inputVertices[0];
			generatedVertices[clippedTriangleIndex++] = GenerateVertexAtClipIntersection(&inputVertices[1], &inputVertices[0], vertex1Factors, vertex0Factors);
			generatedVertices[clippedTriangleIndex++] = GenerateVertexAtClipIntersection(&inputVertices[2], &inputVertices[0], vertex2Factors, vertex0Factors);
			break;
		case 0x7:
		default:
			// All vertices are outside clip space, clip entire triangle
			break;
	}

	return clippedTriangleIndex;
}

uint32_t CalculateClippedVertices(VertexAttributes* clippedVertices)
{
	float4 equations[2] =
	{
		{0.0f, 0.0f,  1.0f, 1.0f}, // Z > -W  <=>   Z + W > 0
		{0.0f, 0.0f, -1.0f, 1.0f}, // Z <  W  <=> - Z + W > 0
	};

	VertexAttributes generatedValues[12];
	uint32_t clippedVerticesCount = 3;

	// Loop doing the clipping per triangle per equation
	for (uint32_t equationIndex = 0; equationIndex < 2; ++equationIndex)
	{
		uint32_t clippedArrayIndex = 0;
		for (uint32_t triangleIndex = 0; triangleIndex < clippedVerticesCount; triangleIndex += 3)
		{
			clippedArrayIndex = ClipTriangle(equations[equationIndex], &clippedVertices[triangleIndex], &generatedValues[0], clippedArrayIndex);
		}

		clippedVerticesCount = clippedArrayIndex;

		// Fill the clipped vertices array from the result from each equation
		memcpy(&clippedVertices[0], &generatedValues[0], sizeof(VertexAttributes) * clippedVerticesCount);
	}

	return clippedVerticesCount;
}

EdgeFunctions InitializeEdgeFunctionsData(float4 edge01, float4 edge12, float4 edge20, float4 vertex0Position, float4 vertex1Position, float4 vertex2Position, 
	uint32_t coordX, uint32_t coordY, bool msaaEnabled)
{
	EdgeFunctions edgeFunctionsData;
	edgeFunctionsData.det01PRowOffset = 0.0f;
	edgeFunctionsData.det12PRowOffset = 0.0f;
	edgeFunctionsData.det20PRowOffset = 0.0f;
	edgeFunctionsData.det01PStepX = -edge01.y;
	edgeFunctionsData.det12PStepX = -edge12.y;
	edgeFunctionsData.det20PStepX = -edge20.y;
	edgeFunctionsData.det01PStepY = edge01.x;
	edgeFunctionsData.det12PStepY = edge12.x;
	edgeFunctionsData.det20PStepY = edge20.x;

	if (!msaaEnabled)
	{
		float4 pixelPos = { (coordX + 0.5f), (coordY + 0.5f), 0.0f, 0.0f };

		float4 edge0P = Float4Substract(pixelPos, vertex0Position);
		float4 edge1P = Float4Substract(pixelPos, vertex1Position);
		float4 edge2P = Float4Substract(pixelPos, vertex2Position);

		edgeFunctionsData.det01PCorner = Determinant2D(edge01, edge0P);
		edgeFunctionsData.det12PCorner = Determinant2D(edge12, edge1P);
		edgeFunctionsData.det20PCorner = Determinant2D(edge20, edge2P);
	}
	else
	{
		// from https://learn.microsoft.com/en-us/windows/win32/api/d3d11/ne-d3d11-d3d11_standard_multisample_quality_levels
		float subPixelCoords[8] = { 0.375f, 0.125f, 0.875f, 0.375f, 0.125f, 0.625f, 0.625f, 0.875f };
		for (uint32_t msaaSampleIndex = 0; msaaSampleIndex < MSAA4_SAMPLE_COUNT; ++msaaSampleIndex)
		{
			uint32_t coordsIndex = msaaSampleIndex * 2;
			float4 subPixelPos = { (coordX + subPixelCoords[coordsIndex]), (coordY + subPixelCoords[coordsIndex + 1]), 0.0f, 0.0f };

			float4 edge0P = Float4Substract(subPixelPos, vertex0Position);
			float4 edge1P = Float4Substract(subPixelPos, vertex1Position);
			float4 edge2P = Float4Substract(subPixelPos, vertex2Position);

			edgeFunctionsData.det01PCornerMSAA[msaaSampleIndex] = Determinant2D(edge01, edge0P);
			edgeFunctionsData.det12PCornerMSAA[msaaSampleIndex] = Determinant2D(edge12, edge1P);
			edgeFunctionsData.det20PCornerMSAA[msaaSampleIndex] = Determinant2D(edge20, edge2P);
		}
	}
	return edgeFunctionsData;
}

void UpdateEdgeCacheYStep(EdgeFunctions* edgeFunctionsData)
{
	edgeFunctionsData->det01PCorner += edgeFunctionsData->det01PStepY;
	edgeFunctionsData->det12PCorner += edgeFunctionsData->det12PStepY;
	edgeFunctionsData->det20PCorner += edgeFunctionsData->det20PStepY;
#if SIMD_SUPPORT
	simdVec detStepsY = _mm_set_ps(0.0f, edgeFunctionsData->det20PStepY, edgeFunctionsData->det12PStepY, edgeFunctionsData->det01PStepY);

	simdVec det01PMSAACorners = _mm_load_ps((float*)&edgeFunctionsData->det01PCornerMSAA[0]);
	simdVec det12PMSAACorners = _mm_load_ps((float*)&edgeFunctionsData->det12PCornerMSAA[0]);
	simdVec det20PMSAACorners = _mm_load_ps((float*)&edgeFunctionsData->det20PCornerMSAA[0]);
	simdVec det01StepY = _mm_shuffle_ps(detStepsY, detStepsY, _MM_SHUFFLE(0, 0, 0, 0));
	simdVec det12StepY = _mm_shuffle_ps(detStepsY, detStepsY, _MM_SHUFFLE(1, 1, 1, 1));
	simdVec det20StepY = _mm_shuffle_ps(detStepsY, detStepsY, _MM_SHUFFLE(2, 2, 2, 2));

	simdVec new01PMSAACorners = _mm_add_ps(det01PMSAACorners, det01StepY);
	simdVec new12PMSAACorners = _mm_add_ps(det12PMSAACorners, det12StepY);
	simdVec new20PMSAACorners = _mm_add_ps(det20PMSAACorners, det20StepY);

	_mm_store_ps(&edgeFunctionsData->det01PCornerMSAA[0], new01PMSAACorners);
	_mm_store_ps(&edgeFunctionsData->det12PCornerMSAA[0], new12PMSAACorners);
	_mm_store_ps(&edgeFunctionsData->det20PCornerMSAA[0], new20PMSAACorners);
#else
	for (uint32_t msaaSampleIndex = 0; msaaSampleIndex < MSAA4_SAMPLE_COUNT; ++msaaSampleIndex)
	{
		edgeFunctionsData->det01PCornerMSAA[msaaSampleIndex] += edgeFunctionsData->det01PStepY;
		edgeFunctionsData->det12PCornerMSAA[msaaSampleIndex] += edgeFunctionsData->det12PStepY;
		edgeFunctionsData->det20PCornerMSAA[msaaSampleIndex] += edgeFunctionsData->det20PStepY;
	}
#endif
}

float3 SampleTextureAtUVCoord(const TextureData* texture, float2 UV)
{
	uint32_t texelCoordx = clamp((uint32_t)floorf(UV.x * texture->width), 0, texture->width - 1);
	uint32_t texelCoordy = clamp((uint32_t)floorf(UV.y * texture->height), 0, texture->height - 1);
	
	uint8_t* texelColorPtr = &texture->data[(texelCoordy * texture->width + texelCoordx) * texture->bpp];

	uint8_t r = texelColorPtr[0];
	uint8_t g = texelColorPtr[1];
	uint8_t b = texelColorPtr[2];

	float3 textureColor = { (float)r / 255.0f, (float)g / 255.0f, (float)b / 255.0f };
	return textureColor;
}