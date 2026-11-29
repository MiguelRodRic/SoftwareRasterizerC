#pragma once

#define _USE_MATH_DEFINES
#include <math.h>

#include <immintrin.h>
#define SIMD_SUPPORT 1
typedef __m128 simdVec;
typedef __m128i simdVecInt;
typedef __mmask8 simdMask;

typedef struct
{
	union
	{
		float v[2];
		struct { float x, y; };
	};
} float2;

typedef struct
{
	union
	{
		float v[3];
		struct { float x, y, z; };
	};
} float3;

typedef struct
{
	float3 rows[3];
} float3x3;

typedef struct
{
	union {
		float v[4];
		struct { float x, y, z, w; };
	};
} float4;

typedef struct
{
	float4 rows[4];
} float4x4;

typedef struct
{
	int minX, maxX, minY, maxY;
} AABB;

typedef struct
{
	uint8_t r, g, b, a;
} uintColor;

inline float maxF(const float value1, const float value2)
{
	return (value1 > value2) ? value1 : value2;
}

inline float minF(const float value1, const float value2)
{
	return (value1 < value2) ? value1 : value2;
}

inline uint32_t maxU32(const uint32_t value1, const uint32_t value2)
{
	return (value1 > value2) ? value1 : value2;
}

inline uint32_t minU32(const uint32_t value1, const uint32_t value2)
{
	return (value1 < value2) ? value1 : value2;
}

inline int32_t maxI32(const int32_t value1, const int32_t value2)
{
	return (value1 > value2) ? value1 : value2;
}

inline int32_t minI32(const int32_t value1, const int32_t value2)
{
	return (value1 < value2) ? value1 : value2;
}

inline float clampF(const float value, const float minValue, const float maxValue)
{
	return minF(maxF(value, minValue), maxValue);
}

inline uint32_t clamp(const uint32_t value, const uint32_t minValue, const uint32_t maxValue)
{
	return minU32(maxU32(value, minValue), maxValue);
}

#if SIMD_SUPPORT
inline simdVec SIMDclampF(simdVec values, simdVec min, simdVec max)
{
	return _mm_max_ps(min, _mm_max_ps(values, max));
}

inline simdVecInt SIMDclamp(simdVecInt values, simdVecInt min, simdVecInt max)
{
	return _mm_max_epi32(min, _mm_min_epi32(values, max));
}
#endif

inline float3 Float3Add(const float3 v1, const float3 v2)
{
	return (float3) { v1.x + v2.x, v1.y + v2.y, v1.z + v2.z };
}

inline float3 Float3AddF4(const float3* v1, const float4* v2)
{
	return (float3) { v1->x + v2->x, v1->y + v2->y, v1->z + v2->z };
}

inline float3 Float3MulF(const float3 v, const float value)
{
	return (float3) { v.x * value, v.y * value, v.z * value };
}

inline float3 Float3DivF(const float3 v, const float value)
{
	return (float3) { v.x / value, v.y / value, v.z / value };
}

inline float3 Float3Abs(const float3 v)
{
	return (float3) { fabsf(v.x), fabsf(v.y), fabsf(v.z) };
}

inline float3 Float3Normalize(const float3 v)
{
	float magnitude = sqrtf((v.x * v.x) + (v.y * v.y) + (v.z * v.z));
	return Float3DivF(v, magnitude);
}

inline float Float3DotF(const float3 v1, const float3 v2)
{
	return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z);
}

float3x3 GetIdentity3x3()
{
	return (float3x3)
	{{
		{ 1.0f, 0.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f }
	}};
}

float3x3 Get3x3From4x4(float4x4 m)
{
	return (float3x3)
	{{
		{ m.rows[0].x, m.rows[0].y, m.rows[0].z },
		{ m.rows[1].x, m.rows[1].y, m.rows[1].z },
		{ m.rows[2].x, m.rows[2].y, m.rows[2].z }
	}};
}

float3x3 Transpose3x3(float3x3 m)
{
	return (float3x3)
	{{
		{ m.rows[0].x, m.rows[1].x, m.rows[2].x},
		{ m.rows[0].y, m.rows[1].y, m.rows[2].y},
		{ m.rows[0].z, m.rows[1].z, m.rows[2].z}
	}};
}

float3x3 InverseMatrix3x3(float3x3 m)
{
	float cofactor00 = (m.rows[1].y * m.rows[2].z - m.rows[2].y * m.rows[1].z);
	float cofactor01 = -(m.rows[1].x * m.rows[2].z - m.rows[2].x * m.rows[1].z);
	float cofactor02 = (m.rows[1].x * m.rows[2].y - m.rows[2].x * m.rows[1].y);

	float cofactor10 = -(m.rows[0].y * m.rows[2].z - m.rows[2].y * m.rows[0].z);
	float cofactor11 = (m.rows[0].x * m.rows[2].z - m.rows[2].x * m.rows[0].z);
	float cofactor12 = -(m.rows[0].x * m.rows[2].y - m.rows[2].x * m.rows[0].y);

	float cofactor20 = (m.rows[0].y * m.rows[1].z - m.rows[1].y * m.rows[0].z);
	float cofactor21 = -(m.rows[0].x * m.rows[2].z - m.rows[2].x * m.rows[0].z);
	float cofactor22 = (m.rows[0].x * m.rows[1].y - m.rows[1].x * m.rows[0].y);

	float det = m.rows[0].x * cofactor00 + m.rows[0].y * cofactor01 + m.rows[0].z * cofactor02;
	if (fabsf(det) < 1e-8)
	{
		// cannot be inverted
		return GetIdentity3x3();
	}

	float invDet = 1.0f / det;

	
	return (float3x3)
	{{
		{ cofactor00 * invDet, cofactor10 * invDet, cofactor20 * invDet	},
		{ cofactor01 * invDet, cofactor11 * invDet, cofactor21 * invDet },
		{ cofactor02 * invDet, cofactor12 * invDet, cofactor22 * invDet }
	}};
}

float3 Matrix3x3VectorMul(const float3x3* m, const float3 v)
{
	return (float3)
	{
		m->rows[0].x * v.x + m->rows[0].y * v.y + m->rows[0].z * v.z,
		m->rows[1].x * v.x + m->rows[1].y * v.y + m->rows[1].z * v.z,
		m->rows[2].x * v.x + m->rows[2].y * v.y + m->rows[2].z * v.z,
	};
}

inline float4 AsPoint(const float3 v)
{
	return (float4) { v.x, v.y, v.z, 1.0f };
}

inline float4 AsVector(const float3 v)
{
	return (float4) { v.x, v.y, v.z, 0.0f };
}

inline float4 Float4Substract(const float4 v1, const float4 v2)
{
	return (float4) { v1.x - v2.x, v1.y - v2.y, v1.z - v2.z, v1.w - v2.w };
}

inline float4 Float4Add(const float4 v1, const float4 v2)
{
	return (float4) { v1.x + v2.x, v1.y + v2.y, v1.z + v2.z, v1.w + v2.w };
}

inline float4 Float4MulF(const float4 v1, const float value)
{
	return (float4) { v1.x* value, v1.y* value, v1.z* value, v1.w* value };
}

float Float4DotF(const float4 v1, const float4 v2)
{
#if SIMD_SUPPORT
	const simdVec v1Reg = _mm_load_ps((float*)&v1.x);
	const simdVec v2Reg = _mm_load_ps((float*)&v2.x);

	simdVec dotReg = _mm_dp_ps(v1Reg, v2Reg, 0xFF);
	float dot;
	_mm_store_ss(&dot, dotReg);
	return dot;
#else
	return (v1.x * v2.x) + (v1.y * v2.y) + (v1.z * v2.z) + (v1.w * v2.w);
#endif
}

inline float4 PerspectiveDivide(float4 v)
{
#if SIMD_SUPPORT
	const simdVec v1Reg = _mm_load_ps((float*)&v.x);
	const simdVec wRcp = _mm_set1_ps(1.0f / v.w);
	const simdVec divReg = _mm_mul_ps(v1Reg, wRcp);
	float4 div;
	_mm_storeu_ps(&div.x, divReg);
	return div;
#else
	v.w = 1.0f / v.w;
	v.x *= v.w;
	v.y *= v.w;
	v.z *= v.w;

	return v;
#endif
}

inline float Determinant2D(const float4 v1, const float4 v2)
{
	return (v1.x * v2.y) - (v1.y * v2.x);
}

float4x4 GetIdentity4x4()
{
	return (float4x4)
	{{
		{ 1.0f, 0.0f, 0.0f, 0.0f },
		{ 0.0f, 1.0f, 0.0f, 0.0f },
		{ 0.0f, 0.0f, 1.0f, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f }
	}};
}

float4 MatrixVectorMul(const float4x4* m, const float4 v)
{
#if SIMD_SUPPORT
	const simdVec col0Reg = _mm_set_ps(m->rows[3].x, m->rows[2].x, m->rows[1].x, m->rows[0].x);
	const simdVec col1Reg = _mm_set_ps(m->rows[3].y, m->rows[2].y, m->rows[1].y, m->rows[0].y);
	const simdVec col2Reg = _mm_set_ps(m->rows[3].z, m->rows[2].z, m->rows[1].z, m->rows[0].z);
	const simdVec col3Reg = _mm_set_ps(m->rows[3].w, m->rows[2].w, m->rows[1].w, m->rows[0].w);
	const simdVec vecXReg = _mm_set1_ps(v.x);
	const simdVec vecYReg = _mm_set1_ps(v.y);
	const simdVec vecZReg = _mm_set1_ps(v.z);
	const simdVec vecWReg = _mm_set1_ps(v.w);
	simdVec accumReg = _mm_mul_ps(col0Reg, vecXReg);
	accumReg = _mm_fmadd_ps(col1Reg, vecYReg, accumReg);
	accumReg = _mm_fmadd_ps(col2Reg, vecZReg, accumReg);
	accumReg = _mm_fmadd_ps(col3Reg, vecWReg, accumReg);
	float4 result;
	_mm_storeu_ps(&result.x, accumReg);
	return result;
#else
	return (float4)
	{
		m->rows[0].x * v.x + m->rows[0].y * v.y + m->rows[0].z * v.z + m->rows[0].w * v.w,
		m->rows[1].x * v.x + m->rows[1].y * v.y + m->rows[1].z * v.z + m->rows[1].w * v.w,
		m->rows[2].x * v.x + m->rows[2].y * v.y + m->rows[2].z * v.z + m->rows[2].w * v.w,
		m->rows[3].x * v.x + m->rows[3].y * v.y + m->rows[3].z * v.z + m->rows[3].w * v.w
	};
#endif
}

float4x4 MatrixMul(const float4x4* m1, const float4x4* m2)
{
	float4x4 result = (float4x4){ 0 };

#if SIMD_SUPPORT
	const simdVec m2Row0Reg = _mm_load_ps((float*)&m2->rows[0]);
	const simdVec m2Row1Reg = _mm_load_ps((float*)&m2->rows[1]);
	const simdVec m2Row2Reg = _mm_load_ps((float*)&m2->rows[2]);
	const simdVec m2Row3Reg = _mm_load_ps((float*)&m2->rows[3]);

	for (int i = 0; i < 4; ++i)
	{
		const simdVec m1RowXReg = _mm_set1_ps(m1->rows[i].x);
		const simdVec m1RowYReg = _mm_set1_ps(m1->rows[i].y);
		const simdVec m1RowZReg = _mm_set1_ps(m1->rows[i].z);
		const simdVec m1RowWReg = _mm_set1_ps(m1->rows[i].w);

		simdVec resultRowReg = _mm_mul_ps(m2Row0Reg, m1RowXReg);
		resultRowReg = _mm_fmadd_ps(m2Row1Reg, m1RowYReg, resultRowReg);
		resultRowReg = _mm_fmadd_ps(m2Row2Reg, m1RowZReg, resultRowReg);
		resultRowReg = _mm_fmadd_ps(m2Row3Reg, m1RowWReg, resultRowReg);

		_mm_storeu_ps(&result.rows[i].x, resultRowReg);
	}
#else
	for (int i = 0; i < 4; ++i)
	{
		for (int j = 0; j < 4; ++j)
		{
			float m1Factor = m1->rows[i].v[j];

			result.rows[i].x += m1Factor * m2->rows[j].x;
			result.rows[i].y += m1Factor * m2->rows[j].y;
			result.rows[i].z += m1Factor * m2->rows[j].z;
			result.rows[i].w += m1Factor * m2->rows[j].w;
		}
	}
#endif

	return result;
}

float4x4 Translate(const float3 position)
{
	return (float4x4)
	{{
		{ 1.0f, 0.0f, 0.0f, position.x },
		{ 0.0f, 1.0f, 0.0f, position.y },
		{ 0.0f, 0.0f, 1.0f, position.z },
		{ 0.0f, 0.0f, 0.0f, 1.0f }
	}};
}

float4x4 Scale(const float3 scale)
{
	return (float4x4)
	{{
		{ scale.x, 0.0f, 0.0f, 0.0f },
		{ 0.0f, scale.y, 0.0f, 0.0f },
		{ 0.0f, 0.0f, scale.z, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f }
	}};
}

float4x4 ScaleUniform(const float scale)
{
	return (float4x4)
	{{
		{ scale, 0.0f, 0.0f, 0.0f },
		{ 0.0f, scale, 0.0f, 0.0f },
		{ 0.0f, 0.0f, scale, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f }
	}};
}

float4x4 RotateXAxis(const float angle)
{
	const float sinTheta = sinf(angle);
	const float cosTheta = cosf(angle);
	return (float4x4)
	{{
		{ 1.0f, 0.0f, 0.0f, 0.0f },
		{ 0.0f, cosTheta, -sinTheta, 0.0f },
		{ 0.0f, sinTheta, cosTheta, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f }
	}};
}

float4x4 RotateYAxis(const float angle)
{
	const float sinTheta = sinf(angle);
	const float cosTheta = cosf(angle);
	return (float4x4)
	{{
		{ cosTheta, 0.0f, sinTheta, 0.0f },
		{ 0.0f, 1.0f, 0.0f, 0.0f },
		{ -sinTheta, 0.0f, cosTheta, 0.0f },
		{ 0.0f, 0.0f, 0.0f, 1.0f }
	}};
}

float4x4 RotateZAxis(const float angle)
{
	const float sinTheta = sinf(angle);
	const float cosTheta = cosf(angle);
	return (float4x4)
	{{
		{ cosTheta, -sinTheta, 0.0f, 0.0f},
		{ sinTheta, cosTheta, 0.0f, 0.0f},
		{0.0f, 0.0f, 1.0f, 0.0f},
		{0.0f, 0.0f, 0.0f, 1.0f}
	}};
}

float4x4 PerspectiveProjection(const float near, const float far, const float fovY, const float aspectRatio)
{
	const float top = near * tanf(fovY / 2.0f);
	const float right = top * aspectRatio;

	const float scalingFactor = -(far + near) / (far - near);
	const float translationFactor = -2.0f * far * near / (far - near);

	return (float4x4)
	{{
		{ near / right, 0.0f, 0.0f, 0.0f },
		{ 0.0f, near / top, 0.0f, 0.0f },
		{ 0.0f, 0.0f, scalingFactor, translationFactor },
		{ 0.0f, 0.0f, -1.0f, 0.0f, }
	}};
}

uintColor Float4ToColor(const float4* channels)
{
	uintColor outColor;
	outColor.r = (uint8_t)clampF(channels->x * 255.0f, 0.0f, 255.0f);
	outColor.g = (uint8_t)clampF(channels->y * 255.0f, 0.0f, 255.0f);
	outColor.b = (uint8_t)clampF(channels->z * 255.0f, 0.0f, 255.0f);
	outColor.a = (uint8_t)clampF(channels->w * 255.0f, 0.0f, 255.0f);

	return outColor;
}

float4 ColorToFloat4(const uintColor* color)
{
	float whiteRcp = 1.0f / 255.0f;
	float4 colorValues;
	colorValues.x = (uint8_t)clampF(color->r / 255.0f, 0.0f, 1.0f);
	colorValues.y = (uint8_t)clampF(color->g / 255.0f, 0.0f, 1.0f);
	colorValues.z = (uint8_t)clampF(color->b / 255.0f, 0.0f, 1.0f);
	colorValues.w = (uint8_t)clampF(color->a / 255.0f, 0.0f, 1.0f);

	return colorValues;
}


float3 ColorToFloat3(const uintColor color)
{
	float3 colorValues;
	colorValues.x = (uint8_t)clampF(color.r / 255.0f, 0.0f, 1.0f);
	colorValues.y = (uint8_t)clampF(color.g / 255.0f, 0.0f, 1.0f);
	colorValues.z = (uint8_t)clampF(color.b / 255.0f, 0.0f, 1.0f);

	return colorValues;
}

uintColor Float4ToColorFast(const float4 channels)
{
	uintColor outColor;
	outColor.r = (uint8_t)(channels.x * 255.0f) & 0xFF;
	outColor.g = (uint8_t)(channels.y * 255.0f) & 0xFF;
	outColor.b = (uint8_t)(channels.z * 255.0f) & 0xFF;
	outColor.a = (uint8_t)(channels.w * 255.0f) & 0xFF;

	return outColor;
}