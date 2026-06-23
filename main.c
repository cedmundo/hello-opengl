#include <SDL3/SDL.h>
#include <SDL3/SDL_init.h>

int main() {
  if (!SDL_Init(SDL_INIT_VIDEO)) {
    SDL_Log("Could not initialize SDL: %s", SDL_GetError());
    return -1;
  }

  SDL_Log("Hello OpenGL");
  SDL_Quit();
  return 0;
}
