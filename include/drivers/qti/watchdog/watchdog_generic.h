/*
 * Copyright (c) 2026, Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef WATCHDOG_GENERIC_H
#define WATCHDOG_GENERIC_H

#include <stdint.h>

/*
 * Internal hooks between the family-agnostic core driver (watchdog.c) and the
 * per-hardware-variant register implementation and the platform
 * initialization code. Not part of the public watchdog.h API and not for use
 * outside the watchdog driver itself.
 */

/* Hardware-variant hooks. */
void qti_watchdog_enable(void);
void qti_watchdog_disable(void);
void qti_watchdog_configure(uint32_t bark, uint32_t bite);
void qti_watchdog_prepare_for_start(void);
void qti_watchdog_reset(void);

/* Platform-service hook. */
int qti_watchdog_platform_init(void);

#endif /* WATCHDOG_GENERIC_H */
