MODULES := app board config display drivers link measure platform
INCLUDES := $(foreach m,$(MODULES),-I$(TOP)/$(m))
INCLUDES += -I$(SDK_ROOT)/Core
INCLUDES += -I$(SDK_ROOT)/Peripheral/inc
INCLUDES += -I$(SDK_ROOT)/Debug
INCLUDES += -I$(SDK_ROOT)/Startup

ifeq ($(wildcard $(SDK_ROOT)/Core/ch32v10x.h),)
$(warning $(SDK_ROOT)/Core/ch32v10x.h not found; set SDK_ROOT to the CH32V103 SDK root directory)
endif

