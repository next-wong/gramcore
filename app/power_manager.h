#ifndef GC_POWER_MANAGER_H
#define GC_POWER_MANAGER_H

#include <stdbool.h>
#include <stdint.h>

void power_manager_init(uint32_t now_ms);
void power_manager_touch(uint32_t now_ms);
bool power_manager_should_shutdown(uint32_t now_ms);

#endif
