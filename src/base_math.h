#ifndef BASE_MATH_H
#define BASE_MATH_H

union vec2
{
	struct
	{
		f32 x, y;		
	};

	f32 V[2];		
};

union vec3
{
	struct
	{
		f32 x, y, z;
	};

	struct
	{
		vec2 v2;
		f32 _Unused;
	};

	f32 V[3];
};

union vec4
{
	struct
	{
		f32 x, y, z, w;
	};

	struct
	{
		vec3 v3;
		f32 _Unused;
	};

	f32 V[4];
};


union mat4
{
	f32 M[16];
	vec4 Columns[4];
	struct
	{
		f32 m11, m21, m31, m41,
			m12, m22, m32, m42,
			m13, m23, m33, m43,
			m14, m24, m34, m44;
	};
};

#endif // Header guard
