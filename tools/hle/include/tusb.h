#pragma once
#include <stdbool.h>
#define MOUSE_BUTTON_LEFT 0x01
#define MOUSE_BUTTON_RIGHT 0x02
static inline bool tud_mounted(void) { return false; }