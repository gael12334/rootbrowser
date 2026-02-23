/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#include "util/util_string.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct {
  SDL_Window* window;
  SDL_Renderer* renderer;
  SDL_Event event;
} Main;

enum {
  MAIN__OK,
  MAIN__STREAM_ERROR,
};



int Main__load_graphics(void) {
  SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_TIMER);
  IMG_Init(IMG_INIT_JPG | IMG_INIT_PNG | IMG_INIT_WEBP);
  TTF_Init();

  // Init window
  {
    const char title[] = "Root Browser";
    int x = SDL_WINDOWPOS_CENTERED;
    int y = SDL_WINDOWPOS_CENTERED;
    int w = 640;
    int h = 480;
    uint32_t flags = SDL_WINDOW_RESIZABLE | SDL_WINDOW_SHOWN;
    Main.window = SDL_CreateWindow(title, x, y, w, h, flags);
    assert(Main.window != NULL);
  }

  // Init renderer
  {
    SDL_Window* window = Main.window;
    int index = -1;
    uint32_t flags = SDL_RENDERER_ACCELERATED;
    Main.renderer = SDL_CreateRenderer(window, -1, flags);
    assert(Main.renderer != NULL);
  }

  return MAIN__OK;
}

int main(int argc, char** argv) {
  Main__load_graphics();

  const char cmd[] = "adb shell \"ls -l\"";
  String str = {0};
  int code = 0;
  int err;

  err = Main__send_command(cmd, &str, &code);

  if (err) {
    printf("failed\n");
    return 0;
  }

  printf("%s\n", output);
  free(output);
  return 0;
}
