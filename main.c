#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_video.h>
#include <glad/glad.h>

int main() {
  int status = 1;

  // Initialize application
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Error: Could not initialize SDL: %s", SDL_GetError());
    goto terminate;
  }

  // Set attributes
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
  SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                      SDL_GL_CONTEXT_PROFILE_COMPATIBILITY);

  // Create window
  SDL_Window *window =
      SDL_CreateWindow("Hello OpenGL", 200, 200, SDL_WINDOW_OPENGL);
  if (!window) {
    SDL_Log("Error: Failed to create window: %s", SDL_GetError());
    goto terminate;
  }

  SDL_GLContext gl_context = SDL_GL_CreateContext(window);
  if (gl_context == NULL) {
    SDL_Log("Error: Failed to create GL context: %s", SDL_GetError());
    goto terminate;
  }

  if (!gladLoadGLLoader((GLADloadproc)SDL_GL_GetProcAddress)) {
    SDL_Log("Error: Failed to initialize GLAD");
    goto terminate;
  }

  SDL_GL_MakeCurrent(window, gl_context);
  SDL_GL_SetSwapInterval(1);

  bool running = true;
  while (running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT ||
          (event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED &&
           event.window.windowID == SDL_GetWindowID(window))) {
        running = false;
      }
    }

    // Render application
    {
      int w = 0, h = 0;
      SDL_GetWindowSize(window, &w, &h);
      glViewport(0, 0, w, h);

      glClearColor(0.2, 0.2, 0.5, 1.0);
      glClear(GL_COLOR_BUFFER_BIT);
    }
    SDL_GL_SwapWindow(window);
  }

  // successful execution
  status = 0;

terminate:
  // Terminate application
  if (gl_context != NULL) {
    SDL_GL_DestroyContext(gl_context);
  }

  if (window != NULL) {
    SDL_DestroyWindow(window);
  }
  SDL_Quit();
  return status;
}
