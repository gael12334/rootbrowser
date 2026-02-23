/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#pragma once
#include <SDL2/SDL.h>

typedef struct Form {
  SDL_Rect rect;
  void (*draw)(struct Menu* menu);
  void (*notify)(struct Menu* menu);
} Form;
