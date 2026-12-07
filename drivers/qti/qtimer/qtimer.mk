#
# Copyright (c) 2026, Qualcomm Technologies, Inc. and/or its subsidiaries.
#
# SPDX-License-Identifier: BSD-3-Clause
#

$(eval $(call add_define,QTI_QTIMER_ENABLED))

ifeq ($(CHIPSET),nord)
QTI_QTIMER_DEFS := nord
else ifneq ($(filter agatti shikra,$(CHIPSET)),)
QTI_QTIMER_DEFS := bruin
else ifneq ($(filter kodiak lemans monaco,$(CHIPSET)),)
QTI_QTIMER_DEFS := hoya
else
$(error Unsupported QTimer chipset: $(CHIPSET))
endif

PLAT_INCLUDES += -Iinclude/drivers/qti/qtimer/$(QTI_QTIMER_DEFS)
BL31_SOURCES += drivers/qti/qtimer/qtimer.c
