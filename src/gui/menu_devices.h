/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#pragma once
#include "menu.h"
#include "util_string.h"

typedef struct DeviceMenu {
  Menu menu;
  String** devices;
  size_t number;
} DeviceMenu;

enum {
  DEVICEMENU__OK,
};

int DeviceMenu__init(DeviceMenu* menu, String** devices, size_t number);
int DeviceMenu__deinit(DeviceMenu* menu);
int DeviceMenu__draw(Menu* menu);
int DeviceMenu__notify(Menu* menu);
Menu* DeviceMenu_super(DeviceMenu* menu);
