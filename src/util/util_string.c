/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#include "util_string.h"

#include <string.h>

void String__assert_input_validity(String* str) {
  assert(str != NULL);
  assert(str->buffer != NULL);
}

void String__assert_output_validity(String* str) {
  assert(str != NULL);
  assert(str->buffer == NULL);
  assert(str->length == 0);
}

int String__(String* str, ShortString rejects, size_t*);

int String__substract(String* str, String* remains, ShortString rejects, String* out) {
  String__assert_input_validity(str);
  String__assert_input_validity(remains);
  String__assert_output_validity(out);

  char rejectbuf[sizeof(uintmax_t) + 1] = {0};
  memcpy(rejectbuf, rejects.list, sizeof(uintmax_t));

  String substract;
  substract.buffer = remains->buffer;
  substract.length = strcspn(remains->buffer, rejectbuf);
  substract.buffer[substract.length] = '\0';
  *out = substract;

  if (substract.length + 1 >= str->length) {
    remains->length = 0;
    remains->buffer = NULL;
    return STRING__OK;
  }

  String rejected;
  rejected.buffer = &substract.buffer[substract.length + 1];
  rejected.length = strspn(rejected.buffer, rejectbuf);

  if (rejected.length + 1 >= str->length) {
    remains->length = 0;
    remains->buffer = NULL;
    return STRING__OK;
  }

  String new_remains;
  new_remains.buffer = &rejected.buffer[rejected.length];
  new_remains.length = new_remains.buffer - remains->buffer;

  *out = substract;
  *remains = new_remains;
  return STRING__OK;
}
