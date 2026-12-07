/*
 * Copyright (c) 2026, Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef WATCHDOG_H
#define WATCHDOG_H

#include <stdint.h>

#ifdef QTI_WATCHDOG_ENABLED

void qti_watchdog_start(uint32_t bark, uint32_t bite);
void qti_watchdog_force_bite(uint32_t bite_ms);
void qti_watchdog_stop(void);
void qti_watchdog_pet(void);
int qti_watchdog_init(void);

#else

static inline void qti_watchdog_start(uint32_t bark, uint32_t bite)
{
	(void)bark;
	(void)bite;
}

static inline void qti_watchdog_force_bite(uint32_t bite_ms)
{
	(void)bite_ms;
}

static inline void qti_watchdog_stop(void) {}

static inline void qti_watchdog_pet(void) {}

static inline int qti_watchdog_init(void)
{
	return 0;
}

#endif /* QTI_WATCHDOG_ENABLED */

#endif /* WATCHDOG_H */
