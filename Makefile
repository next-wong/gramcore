SHELL := /bin/sh
TOP := $(abspath $(dir $(firstword $(MAKEFILE_LIST))))

include $(TOP)/tools/make/toolchain.mk
include $(TOP)/tools/make/flags.mk
include $(TOP)/tools/make/rules.mk
include $(TOP)/tools/make/flash.mk
