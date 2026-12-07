#
# Copyright (c) 2026, Qualcomm Technologies, Inc. and/or its subsidiaries.
#
# SPDX-License-Identifier: BSD-3-Clause
#

$(eval $(call add_define,QTI_WATCHDOG_ENABLED))

ifneq ($(filter nord,$(CHIPSET)),)
QTI_WDOG_DEFS := nord
QTI_WDOG_VARIANT := windowed
QTI_WDOG_NSEC_BITE := 1
else ifneq ($(filter shikra,$(CHIPSET)),)
QTI_WDOG_DEFS := bruin
QTI_WDOG_VARIANT := legacywdog
QTI_WDOG_NSEC_BITE := 1
else ifneq ($(filter kodiak lemans monaco,$(CHIPSET)),)
QTI_WDOG_DEFS := hoya
QTI_WDOG_VARIANT := legacywdog
else
$(error Unsupported watchdog chipset: $(CHIPSET))
endif

PLAT_INCLUDES += -Iinclude/drivers/qti/watchdog/$(QTI_WDOG_DEFS)

ifeq ($(QTI_WDOG_VARIANT),legacywdog)
QTI_WDOG_VARIANT_SRC := drivers/qti/watchdog/legacywdog/watchdog_ver.c
else ifeq ($(QTI_WDOG_VARIANT),windowed)
QTI_WDOG_VARIANT_SRC := drivers/qti/watchdog/wdog/watchdog_ver_windowed.c
else
$(error Unsupported QTI_WDOG_VARIANT: $(QTI_WDOG_VARIANT))
endif

ifeq ($(QTI_WDOG_NSEC_BITE),1)
$(eval $(call add_define,QTI_WDOG_NSEC_BITE))
endif

BL31_SOURCES += drivers/qti/watchdog/watchdog.c \
			$(QTI_WDOG_VARIANT_SRC) \
			drivers/qti/watchdog/watchdog_platform.c
