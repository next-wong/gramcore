#ifndef GC_FLASH_KV_H
#define GC_FLASH_KV_H

#include <stdbool.h>
#include <stdint.h>

// Erase the page containing the target address and write data word by word; length must be a multiple of 4 and not exceed the usable area of one page
bool flash_kv_write_block(uint32_t address, const void* data, uint32_t length);

#endif
