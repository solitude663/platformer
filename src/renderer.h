#ifndef RENDERER_H
#define RENDERER_H

#include "./base_math.h"

#define Color_True_White ((vec3){1.0f, 1.0f, 1.0f})
#define Color_True_Black ((vec3){0.0f, 0.0f, 0.0f})

#define Color_White   ((vec3){0.85f, 0.85f, 0.85f})
#define Color_Black   ((vec3){0.1f, 0.1f, 0.1f})

#define Color_Red     ((vec3){0.6f, 0.2f, 0.2f})
#define Color_Orange  ((vec3){0.6f, 0.4f, 0.2f})
#define Color_Yellow  ((vec3){0.6f, 0.6f, 0.2f})
#define Color_Green   ((vec3){0.2f, 0.6f, 0.2f})
#define Color_Blue    ((vec3){0.2f, 0.4f, 0.6f})
#define Color_Purple  ((vec3){0.4f, 0.2f, 0.6f})
#define Color_Cyan    ((vec3){0.2f, 0.6f, 0.6f})
#define Color_Magenta ((vec3){0.6f, 0.2f, 0.6f})
#define Color_Gray    ((vec3){0.4f, 0.4f, 0.4f})

// #define Color_Red	 ((vec3){1.0f, 0.70f, 0.73f})
// #define Color_Orange ((vec3){1.0f, 0.87f, 0.73f})
// #define Color_Yellow ((vec3){1.0f, 1.0f, 0.73f})
// #define Color_Green	 ((vec3){0.73f, 1.0f, 0.79f})
// #define Color_Blue	 ((vec3){0.73f, 0.88f, 1.0f})
// #define Color_Purple ((vec3){0.85f, 0.73f, 1.0f})
// #define Color_Pink	 ((vec3){1.0f, 0.73f, 0.90f})


struct ImmediateVertex
{
	vec2 Position;
	vec3 Color;
	vec2 UV;
	i32 TextureIndex;
};


#define MAX_TRIANGLES 1024
#define MAX_VERTS MAX_TRIANGLES * 3
#define MAX_TEXTURES 16

struct ImmediateRenderer
{
	u32 VAO, VBO;
	u32 Shader;
	
	ImmediateVertex Verts[MAX_VERTS];
	u32 TriangleCount;

	u32 Textures[MAX_TEXTURES];
	u32 TextureCount;
	
	mat4 Projection;
};

struct Quad
{
	f32 x, y;
	f32 Width, Height;
};

#endif // Header guard
