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
	f32 M[4*4];
};

#endif // Header guard
