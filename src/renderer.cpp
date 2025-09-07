#include "./renderer.h"

internal u32 CreateShader(const char* vert_path, const char* frag_path)
{
	u32 result = 0;

	char log[512];
	GLint success;

	TempArena temp = GetScratch(0);
	String8 vertex_shader_source = OS_FileReadAll(temp.Arena, Str8CLit(vert_path));
	String8 fragment_shader_source = OS_FileReadAll(temp.Arena, Str8CLit(frag_path));

	u32 vert_shader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vert_shader, 1,
				   (const char**)&vertex_shader_source.Str,
				   (const GLint*)&vertex_shader_source.Length);
    glCompileShader(vert_shader);

    // Check for compile errors
    glGetShaderiv(vert_shader, GL_COMPILE_STATUS, &success);
    if (!success)
	{
        glGetShaderInfoLog(vert_shader, sizeof(log), NULL, log);
        LogErrorF(0, "Shader compile error (VERTEX): %s", log);
        glDeleteShader(vert_shader);
        // return 0;
    }

	u32 frag_shader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(frag_shader, 1,
				   (const char**)&fragment_shader_source.Str,
				   (const GLint*)&fragment_shader_source.Length);
    glCompileShader(frag_shader);

    // Check for compile errors
    glGetShaderiv(frag_shader, GL_COMPILE_STATUS, &success);
    if (!success)
	{
        glGetShaderInfoLog(frag_shader, sizeof(log), NULL, log);
        LogErrorF(0, "Shader compile error (FRAGMENT): %s", log);
        glDeleteShader(frag_shader);
    }

    result = glCreateProgram();
    glAttachShader(result, vert_shader);
    glAttachShader(result, frag_shader);
    glLinkProgram(result);

    glGetProgramiv(result, GL_LINK_STATUS, &success);
    if (!success)
	{
        char log[512];
        glGetProgramInfoLog(result, sizeof(log), NULL, log);
        LogErrorF(0, "Program link error: %s", log);
        glDeleteShader(vert_shader);
        glDeleteShader(frag_shader);
        glDeleteProgram(result);
        result = 0;
    }	
	else
	{
		// Shaders are linked into program — we can delete them
		glDeleteShader(vert_shader);
		glDeleteShader(frag_shader);
	}
	
	return result;
}

internal void ImmediateInit(ImmediateRenderer* renderer, mat4 proj)
{
	u32 vao, vbo;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);	
	
	glGenBuffers(1, &vbo);
	glBindBuffer(GL_ARRAY_BUFFER, vbo);
	glBufferData(GL_ARRAY_BUFFER, sizeof(ImmediateVertex) * MAX_VERTS, 0, GL_DYNAMIC_DRAW);

	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(ImmediateVertex), (void*)OffsetOf(ImmediateVertex, Position));
	glEnableVertexAttribArray(0);

	glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(ImmediateVertex), (void*)OffsetOf(ImmediateVertex, Color));
	glEnableVertexAttribArray(1);

	glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(ImmediateVertex), (void*)OffsetOf(ImmediateVertex, UV));
	glEnableVertexAttribArray(2);

	glVertexAttribPointer(3, 1, GL_INT, GL_FALSE, sizeof(ImmediateVertex), (void*)OffsetOf(ImmediateVertex, TextureIndex));
	glEnableVertexAttribArray(3);
	
	u32 shader_program = CreateShader("./data/basic_vert.glsl",
									  "./data/basic_frag.glsl");
	if(shader_program == 0) LogPanic(0, "Failed to create shader.");
	
	renderer->VAO = vao;
	renderer->VBO = vbo;
	renderer->Shader = shader_program;

	renderer->Projection = proj;
}

internal void ImmediateBegin(ImmediateRenderer* renderer)
{
	renderer->TriangleCount = 0;
	renderer->TextureCount = 0;
}

internal void ImmediateEnd(ImmediateRenderer* renderer)
{
	glUseProgram(renderer->Shader);
	GLint loc = glGetUniformLocation(renderer->Shader, "u_projection");	
	glUniformMatrix4fv(loc, 1, GL_FALSE, renderer->Projection.M);

	char texture_name[5] = "tex0";
	for(u32 i = 0; i < renderer->TextureCount; i++)
	{
		texture_name[3] = '0' + i;
		glActiveTexture(GL_TEXTURE0 + i);
		glBindTexture(GL_TEXTURE_2D, renderer->Textures[i]);
		i32 loc = glGetUniformLocation(renderer->Shader, texture_name);
		glUniform1i(loc, i);
	}
	
	glBindVertexArray(renderer->VAO);
	glBindBuffer(GL_ARRAY_BUFFER, renderer->VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, renderer->TriangleCount * 3 * sizeof(ImmediateVertex),
					renderer->Verts);
	glDrawArrays(GL_TRIANGLES, 0, renderer->TriangleCount * 3);
}

internal void ImmediateTriangle(ImmediateRenderer* r,
								vec2 p1, vec2 p2, vec2 p3,
								vec3 p1_c, vec3 p2_c, vec3 p3_c,
								vec2 p1_uv, vec2 p2_uv, vec2 p3_uv,
								i32 texture)
{
	if((r->TriangleCount >= MAX_TRIANGLES) ||
	   (r->TextureCount >= MAX_TEXTURES))
	{
		ImmediateEnd(r);
		ImmediateBegin(r);
	}

	i32 texture_index = -1;
	if(texture > 0)
	{
		for(i32 i = 0; i < r->TextureCount; i++)
		{
			if(r->Textures[i] == texture)
			{
				texture_index = i;
				break;
			}
		}

		if(texture_index == -1)
		{
			texture_index = r->TextureCount++;
			r->Textures[texture_index] = texture;
		}
	}
	
	r->Verts[r->TriangleCount * 3 + 0].Position		= p1;
	r->Verts[r->TriangleCount * 3 + 0].Color		= p1_c;
	r->Verts[r->TriangleCount * 3 + 0].UV			= p1_uv;
	r->Verts[r->TriangleCount * 3 + 0].TextureIndex	= texture_index;
	
	r->Verts[r->TriangleCount * 3 + 1].Position		= p2;
	r->Verts[r->TriangleCount * 3 + 1].Color		= p2_c;
	r->Verts[r->TriangleCount * 3 + 1].UV			= p2_uv;
	r->Verts[r->TriangleCount * 3 + 1].TextureIndex	= texture_index;

	r->Verts[r->TriangleCount * 3 + 2].Position		= p3;
	r->Verts[r->TriangleCount * 3 + 2].Color		= p3_c;
	r->Verts[r->TriangleCount * 3 + 2].UV			= p3_uv;
	r->Verts[r->TriangleCount * 3 + 2].TextureIndex	= texture_index;	
	
	r->TriangleCount++;
}

internal void ImmediateQuad(ImmediateRenderer* r, Quad q, vec3 c1, vec3 c2, vec3 c3, vec3 c4)
{
	vec2 top_left = {q.x, q.y + q.Height};
	vec2 top_right = {q.x + q.Width, q.y + q.Height};
	vec2 bottom_left = {q.x, q.y};
	vec2 bottom_right = {q.x + q.Width, q.y};

	ImmediateTriangle(r, top_left, top_right, bottom_left, c1, c2, c4,
					  {0}, {0}, {0}, -1);
	ImmediateTriangle(r, top_right, bottom_right, bottom_left, c2, c3, c4,
					  {0}, {0}, {0}, -1);
}

internal void ImmediateQuad(ImmediateRenderer* r, Quad q, vec3 c)
{
	vec2 top_left = {q.x, q.y + q.Height};
	vec2 top_right = {q.x + q.Width, q.y + q.Height};
	vec2 bottom_left = {q.x, q.y};
	vec2 bottom_right = {q.x + q.Width, q.y};

	ImmediateTriangle(r, top_left, top_right, bottom_left, c, c, c,
					  {0}, {0}, {0}, -1);
	ImmediateTriangle(r, top_right, bottom_right, bottom_left, c, c, c,
					  {0}, {0}, {0}, -1);
}

internal void ImmediateTexturedQuad(ImmediateRenderer* r, Quad q, u32 texture,
									vec2 uv_1, vec2 uv_2, vec2 uv_3, vec2 uv_4)
{
	// i32 index = r->TextureCount++;
	// r->Textures[index] = texture;
	
	vec2 top_left = {q.x, q.y + q.Height};
	vec2 top_right = {q.x + q.Width, q.y + q.Height};
	vec2 bottom_left = {q.x, q.y};
	vec2 bottom_right = {q.x + q.Width, q.y};

	vec3 c = Color_White;
	ImmediateTriangle(r, top_left, top_right, bottom_left, c, c, c,
					  uv_1, uv_2, uv_4, texture);
	ImmediateTriangle(r, top_right, bottom_right, bottom_left, c, c, c,
					  uv_2, uv_3, uv_4, texture);
}
