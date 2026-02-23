/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#pragma once
#include "form.h"
#include "util_string.h"

#include <SDL2/SDL.h>

typedef struct {
  Form form;
  String text;
  long clicked;
} ButtonForm;

int ButtonForm__init(ButtonForm* form, String* text, SDL_Rect* rect);
int ButtonForm__deinit(ButtonForm* form);
int ButtonForm__draw(Form* form);
int ButtonForm__notify(Form* form);
