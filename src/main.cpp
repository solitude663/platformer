#include <stdio.h>
#include <SDL3/SDL.h>
#include <glad/glad.h>

#include <base_inc.h>
#include <base_inc.cpp>

internal void MainEntry(int argc, char** argv)
{
	LogInfo(0, "Test");
	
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
    SDL_Window *window = SDL_CreateWindow(window_title, 800, 600, SDL_WINDOW_OPENGL);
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

    // Main loop
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_EVENT_QUIT) {
                running = false;
            }
        }

        // Clear screen (red for demo)
        glClearColor(1.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        // Swap buffers
        SDL_GL_SwapWindow(window);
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
