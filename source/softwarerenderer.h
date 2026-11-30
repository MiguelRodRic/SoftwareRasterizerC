#pragma once

#include "datahelpers.h"
#include "meshhelpers.h"
#include "renderinghelpers.h"

#include <omp.h>

#define NUM_THREADS_X 2
#define NUM_THREADS_Y 8
#define NUM_THREADS (NUM_THREADS_X * NUM_THREADS_Y)
#define TILE_SIZE 128

#define DEBUG_LOGS 0

bool renderingSettingsMultithreading = false;
bool renderingSettingsMSAAx4 = false;
bool renderingSettingsTexturing = true;
bool renderingSettingsLighting = false;

Viewport GetThreadViewportRect(const Viewport* viewport, const uint32_t threadId, const uint32_t threadMask, const uint32_t threadShift)
{
	uint32_t threadTileCoordX = threadId & threadMask;
	uint32_t threadTileCoordY = threadId >> threadShift;

	uint32_t threadTileSizeX = viewport->width / NUM_THREADS_X;
	uint32_t threadTileSizeY = viewport->height / NUM_THREADS_Y;

	Viewport threadViewport;
	threadViewport.viewMinX = viewport->viewMinX + (threadTileCoordX * threadTileSizeX);
	threadViewport.viewMaxX = threadViewport.viewMinX + threadTileSizeX;
	threadViewport.viewMinY = viewport->viewMinY + (threadTileCoordY * threadTileSizeY);
	threadViewport.viewMaxY = threadViewport.viewMinY + threadTileSizeY;

	return threadViewport;
}


void Draw(FrameBuffer* frameBuffer, const Viewport* viewport, const DrawCmd* command, const Viewport* threadRect)
{
	bool useIndexBuffer = (command->mesh.vertexAttributes.vertexIndices != NULL);
	uint32_t vertexCount = useIndexBuffer ? command->mesh.indexCount : command->mesh.vertexCount;

	for (uint32_t vertexIndex = 0; vertexIndex < vertexCount;)
	{
		VertexIndex vertex0 = { vertexIndex, vertexIndex, vertexIndex };
		VertexIndex vertex1 = { vertexIndex + 1, vertexIndex + 1, vertexIndex + 1 };
		VertexIndex vertex2 = { vertexIndex + 2, vertexIndex + 2, vertexIndex + 2 };

		if (useIndexBuffer)
		{
			vertex0 = command->mesh.vertexAttributes.vertexIndices[vertexIndex];
			vertex1 = command->mesh.vertexAttributes.vertexIndices[vertexIndex + 1];
			vertex2 = command->mesh.vertexAttributes.vertexIndices[vertexIndex + 2];
		}

		vertexIndex += 3;

		// In the worst case the clipping will generate 4 vertices for each input vertex
		VertexAttributes clippedVertices[12];

		MeshVertexAttributes vertexAttributes = command->mesh.vertexAttributes;
		clippedVertices[0].vertexPosition = MatrixVectorMul(&command->mesh.transform, AsPoint(vertexAttributes.vertexPositions[vertex0.positionIndex]));
		clippedVertices[0].vertexNormal = vertexAttributes.vertexNormals[vertex0.normalIndex];

		clippedVertices[1].vertexPosition = MatrixVectorMul(&command->mesh.transform, AsPoint(vertexAttributes.vertexPositions[vertex1.positionIndex]));
		clippedVertices[1].vertexNormal = vertexAttributes.vertexNormals[vertex1.normalIndex];

		clippedVertices[2].vertexPosition = MatrixVectorMul(&command->mesh.transform, AsPoint(vertexAttributes.vertexPositions[vertex2.positionIndex]));
		clippedVertices[2].vertexNormal = vertexAttributes.vertexNormals[vertex2.normalIndex];

		if (command->mesh.usingAlbedoTexture)
		{
			clippedVertices[0].vertexUVs = vertexAttributes.vertexUVs[vertex0.uvIndex];
			clippedVertices[1].vertexUVs = vertexAttributes.vertexUVs[vertex1.uvIndex];
			clippedVertices[2].vertexUVs = vertexAttributes.vertexUVs[vertex2.uvIndex];
		}
		else
		{
			clippedVertices[0].vertexUVs = (float2) { 0 };
			clippedVertices[1].vertexUVs = (float2) { 0 };
			clippedVertices[2].vertexUVs = (float2) { 0 };
		}

		uint32_t clippedVerticesCount = CalculateClippedVertices(&clippedVertices[0]);

#if DEBUG_LOGS
		printf("Clipped triangles for vertices: %d, %d, %d \n", vertex0, vertex1, vertex2);
#endif // DEBUG_LOGS

		for (uint32_t clippedVertexIndex = 0; clippedVertexIndex < clippedVerticesCount; clippedVertexIndex += 3)
		{

			float4 vertex0Position = clippedVertices[clippedVertexIndex].vertexPosition;
			float4 vertex1Position = clippedVertices[clippedVertexIndex + 1].vertexPosition;
			float4 vertex2Position = clippedVertices[clippedVertexIndex + 2].vertexPosition;

#if DEBUG_LOGS
			printf("Vertex 0 Position: %f, %f, %f, %f \n", vertex0Position.x, vertex0Position.y, vertex0Position.z, vertex0Position.w);
			printf("Vertex 1 Position: %f, %f, %f, %f \n", vertex1Position.x, vertex1Position.y, vertex1Position.z, vertex1Position.w);
			printf("Vertex 2 Position: %f, %f, %f, %f \n", vertex2Position.x, vertex2Position.y, vertex2Position.z, vertex2Position.w);
#endif // DEBUG_LOGS

			vertex0Position = PerspectiveDivide(vertex0Position);
			vertex1Position = PerspectiveDivide(vertex1Position);
			vertex2Position = PerspectiveDivide(vertex2Position);

			vertex0Position = NDCToViewportCoords(viewport->width, viewport->height, vertex0Position);
			vertex1Position = NDCToViewportCoords(viewport->width, viewport->height, vertex1Position);
			vertex2Position = NDCToViewportCoords(viewport->width, viewport->height, vertex2Position);

#if DEBUG_LOGS
			printf("Vertex 0 Position NDC: %f, %f, %f, %f \n", vertex0Position.x, vertex0Position.y, vertex0Position.z, vertex0Position.w);
			printf("Vertex 1 Position NDC: %f, %f, %f, %f \n", vertex1Position.x, vertex1Position.y, vertex1Position.z, vertex1Position.w);
			printf("Vertex 2 Position NDC: %f, %f, %f, %f \n", vertex2Position.x, vertex2Position.y, vertex2Position.z, vertex2Position.w);
#endif // DEBUG_LOGS

			float3 vertex0Normal = clippedVertices[clippedVertexIndex].vertexNormal;
			float3 vertex1Normal = clippedVertices[clippedVertexIndex + 1].vertexNormal;
			float3 vertex2Normal = clippedVertices[clippedVertexIndex + 2].vertexNormal;

			float2 vertex0UV = clippedVertices[clippedVertexIndex].vertexUVs;
			float2 vertex1UV = clippedVertices[clippedVertexIndex + 1].vertexUVs;
			float2 vertex2UV = clippedVertices[clippedVertexIndex + 2].vertexUVs;

			float4 edge01 = Float4Substract(vertex1Position, vertex0Position);
			float4 edge02 = Float4Substract(vertex2Position, vertex0Position);

			float determinant012 = Determinant2D(edge01, edge02);

			bool triangleIsCCW = (determinant012 < 0.0f);

			if (ShouldTriangleBeCulled(triangleIsCCW, command->cullMode))
			{
				continue;
			}

			if (triangleIsCCW)
			{
				float4 vertexSwap = vertex1Position;
				vertex1Position = vertex2Position;
				vertex2Position = vertexSwap;

				float3 colorSwap = vertex1Normal;
				vertex1Normal = vertex2Normal;
				vertex2Normal = colorSwap;

				float2 uvSwap = vertex1UV;
				vertex1UV = vertex2UV;
				vertex2UV = uvSwap;

				determinant012 = -determinant012;

				edge01 = Float4Substract(vertex1Position, vertex0Position);
			}

			float4 edge12 = Float4Substract(vertex2Position, vertex1Position);
			float4 edge20 = Float4Substract(vertex0Position, vertex2Position);

			AABB triangleAABB = GetTriangleAABB(vertex0Position, vertex1Position, vertex2Position);

			if (threadRect == NULL)
			{
				ClampAABBToViewport(&triangleAABB, frameBuffer, viewport);
			}
			else
			{
				ClampAABBToViewport(&triangleAABB, frameBuffer, threadRect);
			}

			float3 verticesW = (float3){ vertex0Position.w, vertex1Position.w, vertex2Position.w };
			// Pre-calculating some data used for barycentric coefficients
			float det02Rcp = 1.0f / determinant012;
			float3 transformedVerticesW = Float3MulF(verticesW, det02Rcp);

#if DEBUG_LOGS
			printf("Triangle AABB: %d, %d, %d, %d \n", triangleAABB.minX, triangleAABB.maxX, triangleAABB.minY, triangleAABB.maxY);
#endif // DEBUG_LOGS

			// We do all the determinant math only once for the AABB corner pixel, then just apply steps to the edge functions
			EdgeFunctions edgeFunctions = InitializeEdgeFunctionsData(edge01, edge12, edge20, vertex0Position, vertex1Position, vertex2Position,
				triangleAABB.minX, triangleAABB.minY, renderingSettingsMSAAx4);

			if (renderingSettingsMSAAx4 && frameBuffer->msaaSampleColors != NULL && frameBuffer->msaaSampleDepths != NULL)
			{
				for (int y = triangleAABB.minY, YCoord = 0; y <= triangleAABB.maxY; ++y, ++YCoord)
				{
					float3 detStepX = (float3){ 0.0f, 0.0f, 0.0f };
					for (int x = triangleAABB.minX, XCoord = 0; x <= triangleAABB.maxX; ++x, ++XCoord)
					{
						bool anySampleInsideTriangle = false;
						
						for (uint32_t sampleIndex = 0; sampleIndex < MSAA4_SAMPLE_COUNT; ++sampleIndex)
						{
							float determinant01P = edgeFunctions.det01PCornerMSAA[sampleIndex] + (detStepX.x);
							float determinant12P = edgeFunctions.det12PCornerMSAA[sampleIndex] + (detStepX.y);
							float determinant20P = edgeFunctions.det20PCornerMSAA[sampleIndex] + (detStepX.z);

							// If subpixel is to the left of every edge -> inside triangle
							if ((determinant01P >= 0.0f) && (determinant12P >= 0.0f) && (determinant20P >= 0.0f))
							{
								float3 barycentricCoefficients = GetBarycentricCoefficients(determinant01P, determinant12P, determinant20P, transformedVerticesW);

								float pixelZ = barycentricCoefficients.x * vertex0Position.z + barycentricCoefficients.y * vertex1Position.z + barycentricCoefficients.z * vertex2Position.z;

								// Remapped from [-1.0, 1.0] to [0, UINT32_MAX]
								uint32_t subPixelDepth = (uint32_t)(((pixelZ * 0.5f) + 0.5f) * UINT32_MAX);
								uint32_t* frameBufferDepth = GetMSAASampleDepthAt(frameBuffer, x, y, sampleIndex);
								if (DepthTestPassed(subPixelDepth, *frameBufferDepth, command->depthSettings.depthMode))
								{
									if (command->depthSettings.writesDepth)
									{
										*frameBufferDepth = subPixelDepth;
									}

									float3 pixelNormal = Float3GetTriangleInterpolatedValues(barycentricCoefficients, vertex0Normal, vertex1Normal, vertex2Normal);
									float3 pixelColor = (float3){ 0 };
									if (renderingSettingsTexturing && command->drawSettings.textured)
									{
										float2 interpolatedUV = Float2GetTriangleInterpolatedValues(barycentricCoefficients, vertex0UV, vertex1UV, vertex2UV);
										pixelColor = SampleTextureAtUVCoord(&command->mesh.textureData, interpolatedUV);
									}
									else
									{
										pixelColor = Float3Abs(pixelNormal);
									}

									if (renderingSettingsLighting && command->drawSettings.lit)
									{
										float3 worldNormal = Float3Normalize(Matrix3x3VectorMul(&command->mesh.modelToWorld, pixelNormal));
										float nol = max(Float3DotF(worldNormal, command->lightData.directionalLightDirection) * 0.5f + 0.5f, 0.0f);
										pixelColor = Float3MulF(pixelColor, nol);
									}

									*GetMSAASampleColorAt(frameBuffer, x, y, sampleIndex) = pixelColor;
									anySampleInsideTriangle = true;
								}
							}
						}

						if (anySampleInsideTriangle)
						{
							// Hack, if any sample was inside triangle, we use the depth buffer as a mask, use the mask when resolving MSAA samples
							*GetPixelDepthAt(frameBuffer, x, y) = MSAA4_RESOLVE_MASK;
						}				

						detStepX.x += edgeFunctions.det01PStepX;
						detStepX.y += edgeFunctions.det12PStepX;
						detStepX.z += edgeFunctions.det20PStepX;
					}
					UpdateEdgeCacheYStep(&edgeFunctions);
				}
			}
			else
			{
				for (int y = triangleAABB.minY, YCoord = 0; y <= triangleAABB.maxY; ++y, ++YCoord)
				{
					float3 detStepX = (float3){ 0.0f, 0.0f, 0.0f };
					for (int x = triangleAABB.minX, XCoord = 0; x <= triangleAABB.maxX; ++x, ++XCoord)
					{
						float determinant01P = edgeFunctions.det01PCorner + (detStepX.x);
						float determinant12P = edgeFunctions.det12PCorner + (detStepX.y);
						float determinant20P = edgeFunctions.det20PCorner + (detStepX.z);

						// If pixel is to the left of every edge -> inside triangle
						if ((determinant01P >= 0.0f) && (determinant12P >= 0.0f) && (determinant20P >= 0.0f))
						{
							float3 barycentricCoefficients = GetBarycentricCoefficients(determinant01P, determinant12P, determinant20P, transformedVerticesW);

							float pixelZ = barycentricCoefficients.x * vertex0Position.z + barycentricCoefficients.y * vertex1Position.z + barycentricCoefficients.z * vertex2Position.z;

							// Remapped from [-1.0, 1.0] to [0, UINT32_MAX]
							uint32_t pixelDepth = (uint32_t)(((pixelZ * 0.5f) + 0.5f) * UINT32_MAX);
							uint32_t* frameBufferDepth = GetPixelDepthAt(frameBuffer, x, y);
							if (DepthTestPassed(pixelDepth, *frameBufferDepth, command->depthSettings.depthMode))
							{
								if (command->depthSettings.writesDepth)
								{
									*frameBufferDepth = pixelDepth;
								}

								float3 pixelNormal = Float3GetTriangleInterpolatedValues(barycentricCoefficients, vertex0Normal, vertex1Normal, vertex2Normal);
								float3 pixelColor = (float3){ 0 }; 
								if (renderingSettingsTexturing && command->drawSettings.textured)
								{
									float2 interpolatedUV = Float2GetTriangleInterpolatedValues(barycentricCoefficients, vertex0UV, vertex1UV, vertex2UV);
									pixelColor = SampleTextureAtUVCoord(&command->mesh.textureData, interpolatedUV);
								}
								else
								{
									pixelColor = Float3Abs(pixelNormal);
								}

								if (renderingSettingsLighting && command->drawSettings.lit)
								{
									float3 worldNormal = Float3Normalize(Matrix3x3VectorMul(&command->mesh.modelToWorld, pixelNormal));
									float nol = max(Float3DotF(worldNormal, command->lightData.directionalLightDirection) * 0.5f + 0.5f, 0.0f);
									pixelColor = Float3MulF(pixelColor, nol);
								}

								float4 rgbaColor = AsPoint(pixelColor);
								*GetImageColorAt(frameBuffer, x, y) = Float4ToColorFast(rgbaColor);
							}
						}

						detStepX.x += edgeFunctions.det01PStepX;
						detStepX.y += edgeFunctions.det12PStepX;
						detStepX.z += edgeFunctions.det20PStepX;
					}
					UpdateEdgeCacheYStep(&edgeFunctions);
				}
			}
		}
	}
}

void DispatchDrawCommand(FrameBuffer* frameBuffer, const Viewport* viewport, const DrawCmd* command)
{
	if (renderingSettingsMultithreading)
	{
#if 1
		// Always assuming power of 2 thread grids
		uint32_t threadMask = NUM_THREADS_X - 1;
		uint32_t threadShift = (uint32_t)log2f(NUM_THREADS_X);
		#pragma omp parallel num_threads(NUM_THREADS)
		{
			int threadIndex = omp_get_thread_num();

			Viewport threadViewportRect = GetThreadViewportRect(viewport, threadIndex, threadMask, threadShift);
			Draw(frameBuffer, viewport, command, &threadViewportRect);
		}
#else 
		// This version aims to do smaller workloads per thread for a bigger & dynamic amount of threads, but it's not proving faster than the one above
		{
			uint32_t tileShift = (uint32_t)log2f(TILE_SIZE);
			uint32_t numTilesX = (viewport->width + (TILE_SIZE - 1)) >> tileShift;
			uint32_t numTilesY = (viewport->height + (TILE_SIZE - 1)) >> tileShift;

			// Loop is flattened as MSVC supports up to OpenMP 2.0 which does not support collapse() yet
			int numTilesTotal = numTilesX * numTilesY;
			int tileIndex = 0;
			#pragma omp parallel for schedule(guided)
			for (tileIndex = 0; tileIndex < numTilesTotal; ++tileIndex)
			{
				uint32_t tileY = tileIndex / numTilesX;
				uint32_t tileX = tileIndex % numTilesX;

				Viewport threadViewport;
				threadViewport.viewMinX = viewport->viewMinX + (tileX * TILE_SIZE);
				threadViewport.viewMaxX = threadViewport.viewMinX + TILE_SIZE;
				threadViewport.viewMinY = viewport->viewMinY + (tileY * TILE_SIZE);
				threadViewport.viewMaxY = threadViewport.viewMinY + TILE_SIZE;

				Draw(frameBuffer, viewport, command, &threadViewport);
			}
		}
#endif
	}
	else
	{
		Draw(frameBuffer, viewport, command, NULL);
	}
}
