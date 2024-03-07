# Toolchain and SDK paths; all can be overridden on the command line, e.g. make SDK_ROOT=/path/to/sdk
TOOL_PREFIX ?= riscv-none-embed-
CC := $(TOOL_PREFIX)gcc
OBJCOPY := $(TOOL_PREFIX)objcopy
SIZE := $(TOOL_PREFIX)size

