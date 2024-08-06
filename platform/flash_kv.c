#include "flash_kv.h"

#include <string.h>

#include "build_config.h"
#include "ch32v10x.h"
#include "ch32v10x_flash.h"

bool flash_kv_write_block(uint32_t address, const void* data, uint32_t length) {
  if (data == 0 || length == 0u) {
    return false;
  }
  if ((address & 3u) != 0u || (length & 3u) != 0u) {
    return false;
  }
  if (length > GC_SETTINGS_FLASH_MAX_BYTES) {
    return false;
  }

  FLASH_Unlock();

  if (FLASH_ErasePage(address) != FLASH_COMPLETE) {
    FLASH_Lock();
    return false;
  }

  const uint8_t* bytes = (const uint8_t*)data;
  for (uint32_t offset = 0; offset < length; offset += 4u) {
    uint32_t word = 0;
    memcpy(&word, bytes + offset, sizeof(word));
    if (FLASH_ProgramWord(address + offset, word) != FLASH_COMPLETE) {
      FLASH_Lock();
      return false;
    }
  }

  FLASH_Lock();
  return true;
}
