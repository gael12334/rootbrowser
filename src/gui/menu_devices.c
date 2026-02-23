/*
 *  Copyright (c) 2025 Gaël Fortier <gael.fortier.1@ens.etsmtl.ca>
 */

#include "menu_devices.h"

#include <assert.h>

int DeviceMenu__init(DeviceMenu* menu, String** devices, size_t number) {
  assert(menu != NULL);
  assert(devices != NULL);
  menu->menu.draw = DeviceMenu__draw;
  menu->menu.notify = DeviceMenu__notify;
  menu->devices = devices;
  menu->number = number;
  return DEVICEMENU__OK;
}

int DeviceMenu__deinit(DeviceMenu* menu) {
  memset(menu, 0, sizeof(*menu));
  return DEVICEMENU__OK;
}

int DeviceMenu__draw(Menu* menu) {
}

int DeviceMenu__notify(Menu* menu) {
}
