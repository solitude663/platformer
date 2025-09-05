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
	
	u32 shader_program = CreateShader("./data/basic_vert.glsl", "./data/basic_frag.glsl");

	renderer->VAO = vao;
	renderer->VBO = vbo;
	renderer->Shader = shader_program;

	renderer->Projection = proj;
}

internal void ImmediateBegin(ImmediateRenderer* renderer)
{
	// glClear(GL_COLOR_BUFFER_BIT);
	renderer->TriangleCount = 0;
}

internal void ImmediateEnd(ImmediateRenderer* renderer)
{
	glUseProgram(renderer->Shader);
	GLint loc = glGetUniformLocation(renderer->Shader, "u_projection");
	// printf("Uniform location(u_projection) = %d\n", loc);
	
	glUniformMatrix4fv(loc, 1, GL_FALSE, renderer->Projection.M);

	glBindVertexArray(renderer->VAO);
	glBindBuffer(GL_ARRAY_BUFFER, renderer->VBO);
	glBufferSubData(GL_ARRAY_BUFFER, 0, renderer->TriangleCount * 3 * sizeof(ImmediateVertex),
					renderer->Verts);
	glDrawArrays(GL_TRIANGLES, 0, renderer->TriangleCount * 3);
}

internal void ImmediateTriangle(ImmediateRenderer* r, vec2 p1, vec2 p2, vec2 p3,
								vec3 p1_c, vec3 p2_c, vec3 p3_c)
{
	if(r->TriangleCount >= MAX_TRIANGLES)
	{
		ImmediateEnd(r);
		ImmediateBegin(r);
	}
	
	r->Verts[r->TriangleCount * 3 + 0].Position = p1;
	r->Verts[r->TriangleCount * 3 + 0].Color = p1_c;

	r->Verts[r->TriangleCount * 3 + 1].Position = p2;
	r->Verts[r->TriangleCount * 3 + 1].Color = p2_c;

	r->Verts[r->TriangleCount * 3 + 2].Position = p3;
	r->Verts[r->TriangleCount * 3 + 2].Color = p3_c;
	
	r->TriangleCount++;
}

internal void ImmediateQuad(ImmediateRenderer* r, Quad q,
							vec3 c1, vec3 c2,
							vec3 c3, vec3 c4)
{
	vec2 top_left = {q.x, q.y + q.Height};
	vec2 top_right = {q.x + q.Width, q.y + q.Height};
	vec2 bottom_left = {q.x, q.y};
	vec2 bottom_right = {q.x + q.Width, q.y};

	ImmediateTriangle(r, top_left, top_right, bottom_left, c1, c2, c4);
	ImmediateTriangle(r, top_right, bottom_right, bottom_left, c2, c3, c4);	
}

internal void ImmediateQuad(ImmediateRenderer* r, Quad q, vec3 c)
{
	vec2 top_left = {q.x, q.y + q.Height};
	vec2 top_right = {q.x + q.Width, q.y + q.Height};
	vec2 bottom_left = {q.x, q.y};
	vec2 bottom_right = {q.x + q.Width, q.y};

	ImmediateTriangle(r, top_left, top_right, bottom_left, c, c, c);
	ImmediateTriangle(r, top_right, bottom_right, bottom_left, c, c, c);
}
