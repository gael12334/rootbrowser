/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#pragma once
#include <SDL2/SDL.h>

typedef struct Menu Menu;

struct Menu {
  int (*draw)(Menu* menu);
  int (*notify)(Menu* menu);
};
