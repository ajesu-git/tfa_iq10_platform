/*
 * Copyright (c) 2026, Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef QTIMER_H
#define QTIMER_H

#include <stdint.h>

#ifdef QTI_QTIMER_ENABLED

uint64_t qti_qtimer_get_usec(void);
uint64_t qti_qtimer_get_raw(void);
int qti_qtimer_init(void);

#else

static inline uint64_t qti_qtimer_get_usec(void)
{
	return 0U;
}

static inline uint64_t qti_qtimer_get_raw(void)
{
	return 0U;
}

static inline void qti_qtimer_init(void) {}

#endif /* QTI_QTIMER_ENABLED */

#endif /* QTIMER_H */
