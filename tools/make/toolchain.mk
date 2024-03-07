# Toolchain and SDK paths; all can be overridden on the command line, e.g. make SDK_ROOT=/path/to/sdk
TOOL_PREFIX ?= riscv-none-embed-
CC := $(TOOL_PREFIX)gcc
OBJCOPY := $(TOOL_PREFIX)objcopy
SIZE := $(TOOL_PREFIX)size

SDK_ROOT ?= $(TOP)/../ch32v103_sdk
SDK_ROOT := $(abspath $(SDK_ROOT))
LDSCRIPT ?= $(firstword $(wildcard $(SDK_ROOT)/.ld $(SDK_ROOT)/Link.ld \
                                   $(SDK_ROOT)/link.ld $(SDK_ROOT)/Core/Link.ld))

BUILD_DIR ?= $(TOP)/build
TARGET := $(BUILD_DIR)/gramcore
WCHISP ?= wchisp
