#include "./base_math.h"

inline vec2 operator+(vec2 a, vec2 b)
{
	vec2 result;
	result.V[0] = a.V[0] + b.V[0];
	result.V[1] = a.V[1] + b.V[1];
	return result;
}

inline vec2 operator-(vec2 a, vec2 b)
{
	vec2 result;
	result.V[0] = a.V[0] - b.V[0];
	result.V[1] = a.V[1] - b.V[1];
	return result;
}

inline vec2 operator*(vec2 a, f32 b)
{
	vec2 result;
	result.V[0] = a.V[0] * b;
	result.V[1] = a.V[1] * b;
	return result;
}

inline vec3 operator+(vec3 a, vec3 b)
{
	vec3 result;
	result.V[0] = a.V[0] + b.V[0];
	result.V[1] = a.V[1] + b.V[1];
	result.V[2] = a.V[2] + b.V[2];
	return result;
}

inline vec3 operator-(vec3 a, vec3 b)
{
	vec3 result;
	result.V[0] = a.V[0] - b.V[0];
	result.V[1] = a.V[1] - b.V[1];
	result.V[2] = a.V[2] - b.V[2];
	return result;
}

inline vec3 operator*(vec3 a, f32 b)
{
	vec3 result;
	result.V[0] = a.V[0] * b;
	result.V[1] = a.V[1] * b;
	result.V[2] = a.V[2] * b;
	return result;
}


inline vec4 operator+(vec4 a, vec4 b)
{
	vec4 result;
	result.V[0] = a.V[0] + b.V[0];
	result.V[1] = a.V[1] + b.V[1];
	result.V[2] = a.V[2] + b.V[2];
	result.V[3] = a.V[3] + b.V[3];
	return result;
}

inline vec4 operator-(vec4 a, vec4 b)
{
	vec4 result;
	result.V[0] = a.V[0] - b.V[0];
	result.V[1] = a.V[1] - b.V[1];
	result.V[2] = a.V[2] - b.V[2];
	result.V[3] = a.V[3] - b.V[3];
	return result;
}

inline vec4 operator*(vec4 a, f32 b)
{
	vec4 result;
	result.V[0] = a.V[0] * b;
	result.V[1] = a.V[1] * b;
	result.V[2] = a.V[2] * b;
	result.V[3] = a.V[3] * b;
	return result;
}


internal f32 Dot(vec2 a, vec2 b)
{
	f32 result = a.x * b.x + a.y * b.y;
	return result;
}

internal f32 Dot(vec3 a, vec3 b)
{
	f32 result = a.x * b.x + a.y * b.y + a.z * b.z;
	return result;
}

internal f32 Dot(vec4 a, vec4 b)
{
	f32 result = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
	return result;
}

internal vec3 Cross(vec3 a, vec3 b)
{
	vec3 result;
	result.x = a.y * b.z - b.y * a.z;
	result.y = a.x * b.z - b.x * a.z;
	result.z = a.x * b.y + b.x * a.y;
	return result;
}

internal mat4 Transpose(const mat4& m) {
    mat4 result;

    result.M[0]  = m.M[0];
    result.M[1]  = m.M[4];
    result.M[2]  = m.M[8];
    result.M[3]  = m.M[12];
    result.M[4]  = m.M[1];
    result.M[5]  = m.M[5];
    result.M[6]  = m.M[9];
    result.M[7]  = m.M[13];
    result.M[8]  = m.M[2];
    result.M[9]  = m.M[6];
    result.M[10] = m.M[10];
    result.M[11] = m.M[14];
    result.M[12] = m.M[3];
    result.M[13] = m.M[7];
    result.M[14] = m.M[11];
    result.M[15] = m.M[15];

    return result;
}


internal mat4 OrthoProjection(float left, float right, float bottom, float top, float near, float far)
{
	mat4 result;
    result.M[0]  = 2.0f / (right - left);
    result.M[1]  = 0.0f;
    result.M[2]  = 0.0f;
    result.M[3]  = 0.0f;

    result.M[4]  = 0.0f;
    result.M[5]  = 2.0f / (top - bottom);
    result.M[6]  = 0.0f;
    result.M[7]  = 0.0f;

    result.M[8]  = 0.0f;
    result.M[9]  = 0.0f;
    result.M[10] = -2.0f / (far - near);
    result.M[11] = 0.0f;

    result.M[12] = -(right + left) / (right - left);
    result.M[13] = -(top + bottom) / (top - bottom);
    result.M[14] = -(far + near) / (far - near);
    result.M[15] = 1.0f;

    return result;
}

#define MAG_FUNC(type) internal f32 Mag(type a) { f32 result = Dot(a, a); return result; }
#define MAG2_FUNC(type) internal f32 Mag2(type a) { f32 result = Dot(a, a); return sqrtf(result); }

MAG2_FUNC(vec2)
MAG2_FUNC(vec3)
MAG2_FUNC(vec4)

MAG_FUNC(vec2)
MAG_FUNC(vec3)
MAG_FUNC(vec4)

internal mat4 operator+(mat4 a, mat4 b)
{
	mat4 result;
	result.M[0] = a.M[0] + b.M[0]; result.M[1] = a.M[1] + b.M[1];
	result.M[2] = a.M[2] + b.M[2]; result.M[3] = a.M[3] + b.M[3];
	result.M[4] = a.M[4] + b.M[4]; result.M[5] = a.M[5] + b.M[5];
	result.M[6] = a.M[6] + b.M[6]; result.M[7] = a.M[7] + b.M[7];
	result.M[8] = a.M[8] + b.M[8]; result.M[9] = a.M[9] + b.M[9];
	result.M[10] = a.M[10] + b.M[10]; result.M[11] = a.M[11] + b.M[11];
	result.M[12] = a.M[12] + b.M[12]; result.M[13] = a.M[13] + b.M[13];
	result.M[14] = a.M[14] + b.M[14]; result.M[15] = a.M[15] + b.M[15];

	return result;
}

internal mat4 operator-(mat4 a, mat4 b)
{
	mat4 result;
	result.M[0] = a.M[0] - b.M[0]; result.M[1] = a.M[1] - b.M[1];
	result.M[2] = a.M[2] - b.M[2]; result.M[3] = a.M[3] - b.M[3];
	result.M[4] = a.M[4] - b.M[4]; result.M[5] = a.M[5] - b.M[5];
	result.M[6] = a.M[6] - b.M[6]; result.M[7] = a.M[7] - b.M[7];
	result.M[8] = a.M[8] - b.M[8]; result.M[9] = a.M[9] - b.M[9];
	result.M[10] = a.M[10] - b.M[10]; result.M[11] = a.M[11] - b.M[11];
	result.M[12] = a.M[12] - b.M[12]; result.M[13] = a.M[13] - b.M[13];
	result.M[14] = a.M[14] - b.M[14]; result.M[15] = a.M[15] - b.M[15];

	return result;
}

internal mat4 operator*(mat4 a, f32 b)
{
	mat4 result;
	result.M[0] = a.M[0] * b; result.M[1] = a.M[1] * b;
	result.M[2] = a.M[2] * b; result.M[3] = a.M[3] * b;
	result.M[4] = a.M[4] * b; result.M[5] = a.M[5] * b;
	result.M[6] = a.M[6] * b; result.M[7] = a.M[7] * b;
	result.M[8] = a.M[8] * b; result.M[9] = a.M[9] * b;
	result.M[10] = a.M[10] * b; result.M[11] = a.M[11] * b;
	result.M[12] = a.M[12] * b; result.M[13] = a.M[13] * b;
	result.M[14] = a.M[14] * b; result.M[15] = a.M[15] * b;

	return result;
}

