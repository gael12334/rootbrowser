/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#pragma once
#include "../util/util_string.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  const char* id;
  const char* type;
  const char* product;
  const char* model;
  const char* device;
} Device;

typedef struct {
  String data;
  String remaining;
} DeviceIterator;

enum {
  SHELL__OK,
  SHELL__STREAM_ERROR,
  SHELL__COMMAND_FAILED,
};

int Shell__send_command(const char* cmd, String* cmd_out, int* cmd_code);
int Shell__get_connected_devices(DeviceIterator* iterator, int* code);
int Shell__has_next_device(DeviceIterator* iterator, int* has_next);
int Shell__get_next_device(DeviceIterator* iterator, Device* device);
