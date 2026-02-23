/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#pragma once
#include <assert.h>
#include <stddef.h>
#include <stdint.h>

typedef struct String {
  union {
    char* buffer;
    uintptr_t address;
  };

  size_t length;
} String;

typedef union StringRejects {
  char list[sizeof(uintmax_t)];
} ShortString;

enum {
  STRING__OK,
};

void String__assert_input_validity(String* str);
void String__assert_output_validity(String* str);
int String__substract(String* str, String* remains, ShortString rejects, String* out);
