#include <stdio.h>
#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <base_inc.h>
#include <base_inc.cpp>

#include "base_math.h"
#include "base_math.cpp"

#define STB_IMAGE_IMPLEMENTATION
#include "./stb_image.h"


#include "renderer.cpp"

enum Keys
{
	Key_Up,
	Key_Down,
	Key_Left,
	Key_Right,

	Mouse_Left,
	Mouse_Right,
	
	Key_Count,
};

struct Key
{
	b8 IsDown;
	b8 WasDown;
};
	
struct InputState
{
	Key Keys[Key_Count];
	vec2 MousePos;
};

#define OnKeyDown(input, key) ((input)->Keys[(key)].IsDown && !(input)->Keys[(key)].WasDown)
#define OnKeyUp(input, key) (!(input)->Keys[(key)].IsDown && (input)->Keys[(key)].WasDown)
#define OnKey(input, key) ((input)->Keys[(key)].IsDown)

#define WORLD_SIZE_X 50
#define WORLD_SIZE_Y 20	

struct WorldState
{
	i8 Cells[WORLD_SIZE_Y][WORLD_SIZE_X];
};

struct GameState
{
	b32 GameRunning;
	InputState Input;
	WorldState World;
};

internal void HandleEvents(GameState* state)
{
	for(u32 i = 0; i < Key_Count; i++)
	{
		state->Input.Keys[i].WasDown = state->Input.Keys[i].IsDown;
	}
	
	SDL_Event event;
	while (SDL_PollEvent(&event))
	{
		switch(event.type)
		{
			case(SDL_EVENT_QUIT):
			{
				state->GameRunning = false;				
			}break;

			case(SDL_EVENT_KEY_UP):
			case(SDL_EVENT_KEY_DOWN):
			{
				u32 key = event.key.key;
				b32 is_down = event.key.down || event.key.repeat;
				if(key == SDLK_W) state->Input.Keys[Key_Up].IsDown = is_down;
				else if(key == SDLK_S) state->Input.Keys[Key_Down].IsDown = is_down;
				else if(key == SDLK_A) state->Input.Keys[Key_Left].IsDown = is_down;
				else if(key == SDLK_D) state->Input.Keys[Key_Right].IsDown = is_down;
				else if(key == SDLK_ESCAPE) state->GameRunning = is_down;
			}break;

			case(SDL_EVENT_MOUSE_BUTTON_UP):
			case(SDL_EVENT_MOUSE_BUTTON_DOWN):
			{
				u32 button = event.button.button;
				b32 is_down = event.button.down;
				if(button == 1) state->Input.Keys[Mouse_Left].IsDown = is_down;
				else if(button == 3) state->Input.Keys[Mouse_Right].IsDown = is_down;
			}break;
		}
		
	}

	f32 mouse_x, mouse_y;
	SDL_GetMouseState(&mouse_x, &mouse_y);

	state->Input.MousePos = {mouse_x, mouse_y};
}

struct Texture
{
	String8 Path;
	u32 Id;
	u32 Width, Height;
	u8* Data;	
};

internal Texture LoadTexture(const char* texture_path)
{
	Texture result = {0};
    i32 img_width, img_height, n_channels;
    u8* data = stbi_load(texture_path, &img_width, &img_height, &n_channels, 3);
	
	if(data)
	{
		u32 tex_id;
		glGenTextures(1, &tex_id);
		glBindTexture(GL_TEXTURE_2D, tex_id);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);	
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, img_width, img_height, 0, GL_RGB,
					 GL_UNSIGNED_BYTE, data);
		glGenerateMipmap(GL_TEXTURE_2D);

		result.Id = tex_id;
		// result.Path = Str8Copy(arena, texture_path);
		result.Width = img_width;
		result.Height = img_height;
		result.Data = data;
	}
	else
	{
		LogPanicF(0, "Failed to load texture %s", texture_path);
	}
	
	return result;
}

enum BlockType
{
	Block_Top,
	Block_Left,
	Block_Right,
};

internal void SetWorldCell(WorldState* world, u32 x, u32 y, i8 state)
{
	if(x >= WORLD_SIZE_X && y >= WORLD_SIZE_Y) return;
	world->Cells[y][x] = state;
}

internal i8 GetWorldCell(WorldState* world, u32 x, u32 y)
{
	i8 result = -1;
	if(x < WORLD_SIZE_X && y < WORLD_SIZE_Y)
		result = world->Cells[y][x];
	return result;
}

internal void MainEntry(int argc, char** argv)
{
    // Initialize SDL
    if(SDL_Init(SDL_INIT_VIDEO) < 0)
	{
        LogErrorF(0, "Failed to initialize SDL: %s", SDL_GetError());
        exit(1);
    }

    // Set OpenGL attributes
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

	const char* window_title = "Platformer";
	u32 window_width = 1366,
		window_height = 768;
    SDL_Window *window = SDL_CreateWindow(window_title, window_width, window_height, SDL_WINDOW_OPENGL);
    if(!window)
	{
        LogErrorF(0, "Failed to create window: %s", SDL_GetError());
        SDL_Quit();
        exit(1);
    }

    // Create OpenGL context
    SDL_GLContext context = SDL_GL_CreateContext(window);
    if (!context)
	{
        LogErrorF(0, "Failed to create OpenGL context: %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        exit(1);
    }

    // Load OpenGL functions with GLAD
    if (!gladLoadGLLoader((GLADloadproc) SDL_GL_GetProcAddress)) {
        LogError(0, "Failed to initialize GLAD");
        SDL_GL_DestroyContext(context);
        SDL_DestroyWindow(window);
        SDL_Quit();
        exit(1);
    }

    LogInfo(0, "OpenGL loaded");
    LogInfoF(0, "Vendor:   %s", glGetString(GL_VENDOR));
    LogInfoF(0, "Renderer: %s", glGetString(GL_RENDERER));
    LogInfoF(0, "Version:  %s", glGetString(GL_VERSION));

		
	mat4 projection = OrthoProjection(0, window_width, 0, window_height, -1.0f, 1.0f);
	ImmediateRenderer renderer = {0};	
	ImmediateInit(&renderer, projection);
	
	f32 block_size = window_width / WORLD_SIZE_X;
	vec2 player_pos = {0};

	Texture wall_texture = LoadTexture("./data/wall.jpg");
	Texture block_up = LoadTexture("./data/block_up.png");
	Texture block_left = LoadTexture("./data/block_left.png");
	Texture block_right = LoadTexture("./data/block_right.png");
	
	vec2 uvs[4] = {
		{0.0f, 1.0f}, {1.0f, 1.0f}, {1.0f, 0.0f}, {0.0, 0.0}
	};
	
	GameState game_state = {0};
	game_state.GameRunning = true;

	WorldState* world = &game_state.World;
	InputState* input = &game_state.Input;

	u64 last_frame_time = SDL_GetTicks();
    while (game_state.GameRunning)
	{		
		HandleEvents(&game_state);
        glClearColor(0.33f, 0.33f, 0.33f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		
		u64 current_frame_time = SDL_GetTicks();
		f32 delta_time = (current_frame_time - last_frame_time) / 1000.0f;
		
		ImmediateBegin(&renderer);
		
		
		vec2 mouse_in_world_pos = ScreenSpaceToWorldSpace(projection, window_width,
														  window_height,
														  game_state.Input.MousePos).v2;

		vec2 block_pos_in_grid = {
			FloorTo(mouse_in_world_pos.x, block_size),
			FloorTo(mouse_in_world_pos.y, block_size)
		};
		
		if(OnKeyDown(input, Mouse_Left))
		{			
			i32 world_x = (i32)(block_pos_in_grid.x / block_size);
			i32 world_y = (i32)(block_pos_in_grid.y / block_size);
			
			SetWorldCell(world, world_x, world_y, 1);
		}

#if 0
		for(u32 i = 0; i < current_world_size; i++)
		{
			vec2 coord = world[i];
			ImmediateQuad(&renderer, {coord.x, coord.y, block_size, block_size}, Color_Cyan);
		}
#else
		for(u32 y = 0; y < WORLD_SIZE_Y; y++)
		{
			for(u32 x = 0; x < WORLD_SIZE_X; x++)
			{
				i32 tex = GetWorldCell(world, x, y);
				if(tex)
				{
					Quad q = {
						x * block_size, y * block_size,
						block_size, block_size
					};
					ImmediateQuad(&renderer, q, Color_Cyan);				
					// ImmediateTexturedQuad(&renderer, q, tex, uvs[0], uvs[1], uvs[2], uvs[3]);				
				}
			}
		}
#endif
		
		Quad q = {
			.x = block_pos_in_grid.x,
			.y = block_pos_in_grid.y,
			.Width = block_size, .Height = block_size
		};
		// ImmediateQuad(&renderer, q, Color_Blue);
		ImmediateTexturedQuad(&renderer, q, wall_texture.Id,
							  vec2{0.0f, 1.0f}, vec2{1.0f, 1.0f},
							  vec2{1.0f, 0.0f}, vec2{0.0f, 0.0f});

		ImmediateEnd(&renderer);
		
        // Swap buffers
        SDL_GL_SwapWindow(window);
		last_frame_time = current_frame_time;
    }

    // Cleanup
    SDL_GL_DestroyContext(context);
    SDL_DestroyWindow(window);
    SDL_Quit();

}

int main(int argc, char *argv[])
{
	BaseMainThreadEntry(MainEntry, argc, argv);
    return 0;
}
