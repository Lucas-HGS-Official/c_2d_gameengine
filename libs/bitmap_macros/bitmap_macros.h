#pragma once

#include <stdint.h>

#define BITMASK(bit_number) (1 << ((bit_number) % sizeof(uint8_t)))
#define BITSLOT(bit_slot) ((bit_slot) / sizeof(uint8_t))
#define BITSET(bitmap, bit_to_set) ((bitmap)[BITSLOT(bit_to_set)] |= BITMASK(bit_to_set))
#define BITCLEAR(bitmap, bit_to_clear) ((bitmap)[BITSLOT(bit_to_clear)] &= ~BITMASK(bit_to_clear))
#define BITTEST(bitmap, bit_to_test) ((bitmap)[BITSLOT(bit_to_test)] & BITMASK(bit_to_test))
#define BITNSLOTS(bitmap_size) ((bitmap_size + sizeof(uint8_t) - 1) / sizeof(uint8_t))
