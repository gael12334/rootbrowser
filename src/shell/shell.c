/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#include "shell.h"

static int Shell__error_was_thrown(int err, const char* func) {
  if (err) {
    printf("(%s) program error: %i\n", func, err);
  }

  return err;
}

static int Shell__command_failed(int code, const char* func) {
  if (code) {
    printf("(%s) error code: %i\n", func, code);
    return SHELL__COMMAND_FAILED;
  }

  return SHELL__OK;
}

int Shell__send_command(const char* cmd, String* out, int* code) {
  assert(cmd != NULL);
  assert(out != NULL);
  assert(out->buffer == NULL);
  assert(code != NULL);
  assert(*code == 0);

  FILE* stream = popen(cmd, "r");
  if (stream == NULL) {
    return SHELL__STREAM_ERROR;
  }

  size_t out_end = 0;
  size_t out_len = 0;
  char* out_buf = NULL;

  while (!feof(stream)) {
    if (out_end >= out_len) {
      out_len = (out_len + 1) * 2;
      void* new_buf = realloc(out_buf, out_len);
      assert(new_buf != NULL);
      out_buf = new_buf;
    }

    int ch = fgetc(stream);
    ch *= (ch != -1);
    out_buf[out_end] = ch;
    out_end++;
  }

  out->buffer = out_buf;
  out->length = out_end - 1;
  *code = pclose(stream);

  int failed = Shell__command_failed(*code, __func__);
  if (Shell__error_was_thrown(failed, __func__)) {
    return failed;
  }

  return SHELL__OK;
}

int Shell__get_connected_devices(DeviceIterator* iterator, int* code) {
  assert(iterator != NULL);
  assert(iterator->data.buffer == NULL);
  assert(code != NULL);
  assert(*code == 0);

  int err = Shell__send_command("adb devices -l", &iterator->data, code);
  if (Shell__error_was_thrown(err, __func__)) {
    return err;
  }

  String* data = &iterator->data;
  size_t start_index = strcspn(data->buffer, "\n") + 1;
  char* remaining = &data->buffer[start_index];
  size_t length = data->length - (remaining - data->buffer);

  iterator->remaining = (String){.buffer = remaining, .length = length};
  return SHELL__OK;
}

int Shell__has_next_device(DeviceIterator* iterator, int* has_next) {
  assert(iterator != NULL);
  assert(iterator->data.buffer != NULL);
  assert(has_next != NULL);
  assert(*has_next == 0);

  String* data = &iterator->data;
  String* remains = &iterator->remaining;
  *has_next = (remains->address < data->address + data->length);
  return SHELL__OK;
}

int Shell__get_next_device(DeviceIterator* iterator, Device* device) {
  assert(iterator != NULL);
  assert(iterator->data.buffer == NULL);
  assert(device != NULL);

  String* remains = &iterator->remaining;
  size_t start_index = strcspn(remains->buffer, "\n") + 1;
  char* remaining = &remains->buffer[start_index];
  size_t length = remains->length - (remaining - remains->buffer);
}
