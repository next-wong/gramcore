MODULES := app board config display drivers link measure platform
INCLUDES := $(foreach m,$(MODULES),-I$(TOP)/$(m))
INCLUDES += -I$(SDK_ROOT)/Core
INCLUDES += -I$(SDK_ROOT)/Peripheral/inc
INCLUDES += -I$(SDK_ROOT)/Debug
INCLUDES += -I$(SDK_ROOT)/Startup

ifeq ($(wildcard $(SDK_ROOT)/Core/ch32v10x.h),)
$(warning $(SDK_ROOT)/Core/ch32v10x.h not found; set SDK_ROOT to the CH32V103 SDK root directory)
endif

MCU_FLAGS := -march=rv32imac -mabi=ilp32 -msmall-data-limit=8 -mno-save-restore \
             -fsigned-char -ffunction-sections -fdata-sections -fno-common

CFLAGS := $(MCU_FLAGS) -Os -std=gnu99 -Wall -Wextra -Wno-unused-parameter $(INCLUDES)
ASFLAGS := $(MCU_FLAGS) $(INCLUDES) -x assembler-with-cpp

LDFLAGS := $(MCU_FLAGS) -T $(LDSCRIPT) -nostartfiles -Wl,--gc-sections \
           -Wl,-Map,$(TARGET).map --specs=nano.specs --specs=nosys.specs

APP_SOURCES := $(wildcard $(addsuffix /*.c,$(addprefix $(TOP)/,$(MODULES))))

SDK_CORE_C := $(wildcard $(SDK_ROOT)/Core/*.c)
SDK_PERIPH_C := $(wildcard $(SDK_ROOT)/Peripheral/src/*.c)
SDK_STARTUP_S := $(wildcard $(SDK_ROOT)/Startup/*.S)
SDK_DEBUG_C := $(wildcard $(SDK_ROOT)/Debug/*.c)
SDK_SYSTEM_C := $(wildcard $(SDK_ROOT)/Core/system_ch32v10x.c) \
                $(wildcard $(SDK_ROOT)/Startup/system_ch32v10x.c) \
                $(wildcard $(SDK_ROOT)/User/system_ch32v10x.c)
SDK_SOURCES := $(sort $(SDK_CORE_C) $(SDK_PERIPH_C) $(SDK_STARTUP_S) \
                      $(SDK_DEBUG_C) $(SDK_SYSTEM_C))

APP_OBJS := $(patsubst $(TOP)/%.c,$(BUILD_DIR)/obj/%.o,$(APP_SOURCES))
SDK_OBJS := $(patsubst $(SDK_ROOT)/%.c,$(BUILD_DIR)/sdk/%.o,$(filter %.c,$(SDK_SOURCES))) \
            $(patsubst $(SDK_ROOT)/%.S,$(BUILD_DIR)/sdk/%.o,$(filter %.S,$(SDK_SOURCES)))
