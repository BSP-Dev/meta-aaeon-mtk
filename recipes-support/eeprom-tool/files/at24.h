// SPDX-License-Identifier: MIT
#pragma once
#include <stdbool.h>
#include <stdint.h>

enum { EEPROM_SIZE = 256 };
void at24_open(bool writable);
void at24_read(uint8_t *data);
void at24_update(const uint8_t *before, const uint8_t *after);
