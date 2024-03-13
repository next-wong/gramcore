MODULES := app board config display drivers link measure platform
INCLUDES := $(foreach m,$(MODULES),-I$(TOP)/$(m))
INCLUDES += -I$(SDK_ROOT)/Core
INCLUDES += -I$(SDK_ROOT)/Peripheral/inc
INCLUDES += -I$(SDK_ROOT)/Debug
INCLUDES += -I$(SDK_ROOT)/Startup

