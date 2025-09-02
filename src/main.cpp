#include <stdio.h>
#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <base_inc.h>
#include <base_inc.cpp>


#include "base_math.h"
#include "base_math.cpp"

#include "renderer.cpp"

enum Keys
{
	Key_Up,
	Key_Down,
	Key_Left,
	Key_Right,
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
};

#define OnKeyDown(input, key) ((input)->Keys[(key)].IsDown && !(input)->Keys[(key)].WasDown)
#define OnKeyUp(input, key) (!(input)->Keys[(key)].IsDown && (input)->Keys[(key)].WasDown)
#define OnKey(input, key) ((input)->Keys[(key)].IsDown)

struct GameState
{
	b32 GameRunning;
	InputState Input;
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
		}
	}
	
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

	GameState game_state = {0};
	game_state.GameRunning = true;
    // Main loop
	
	Arena* arena = ArenaAllocDefault();
	u32 shader_program = CreateShader("./data/basic_vert.glsl", "./data/basic_frag.glsl");	

	mat4 projection = OrthoProjection(0, window_width, 0, window_height, -1.0f, 1.0f);
	ImmediateRenderer renderer = {0};	
	ImmediateInit(&renderer, projection);

#define WORLD_SIZE_X 80
#define WORLD_SIZE_Y 30
	
	u8 world_map[WORLD_SIZE_Y][WORLD_SIZE_X] = {
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 ,1, 1, 1, 1},
		{1, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 ,0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 ,0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 ,0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 ,0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 ,0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 ,0, 0, 0, 1},
		{1, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 ,0, 0, 0, 1},
		{1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1 ,0, 0, 0, 1},
		{1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1 ,1, 1, 1, 1},
	};
	
	f32 block_size = 50.0f;
	vec2 player_pos = {0};
	
	u64 last_frame_time = SDL_GetTicks();
    while (game_state.GameRunning)
	{		
		HandleEvents(&game_state);
        glClearColor(0.33f, 0.33f, 0.33f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);
		
		u64 current_frame_time = SDL_GetTicks();
		f32 delta_time = (current_frame_time - last_frame_time) / 1000.0f;
		
		ImmediateBegin(&renderer);

		Quad block = {
			.x = 0, .y = 0,
			.Width = block_size, .Height = block_size
		};
		
		for(u32 y = 0; y < WORLD_SIZE_Y; y++)
		{
			f32 y_pos = y * block_size;
			block.y = y_pos;
			for(u32 x = 0;  x < WORLD_SIZE_X; x++)
			{
				f32 x_pos = x * block_size;
				block.x = x_pos;
				if(world_map[y][x] == 0)
				{					
					ImmediateQuad(&renderer, block, Color_Gray);
				}
				else
				{
					ImmediateQuad(&renderer, block, Color_Cyan);					
				}
			}
		}

		// ImmediateQuad(&renderer, (Quad){.x = 10, .y = 10, .Width = 100, .Height = 100}, Color_Blue);
		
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
