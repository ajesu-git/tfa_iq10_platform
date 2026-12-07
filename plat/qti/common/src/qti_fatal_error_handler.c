/*
 * Copyright (c) 2026 Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <stdbool.h>
#include <stdint.h>

#include <arch_helpers.h>
#include <common/debug.h>
#include <drivers/qti/watchdog/watchdog.h>
#include <lib/mmio.h>
#include <lib/spinlock.h>
#include <platform.h>
#include <watchdog_defs.h>

#include <platform_def.h>
#include <qti_fatal_error_handler.h>

#define QTI_FATAL_PANIC_REASON_VALID	BIT_32(31)

volatile uint32_t qti_fatal_panic_reason[PLATFORM_CORE_COUNT];

static bool reset_reason_recorded;
static spinlock_t reset_reason_lock;
static spinlock_t cache_flush_lock;

static void qti_flush_dcache(void)
{
	spin_lock(&cache_flush_lock);
	dcsw_op_all(DCCISW);
	spin_unlock(&cache_flush_lock);
}

static bool qti_record_reset_reason(uint32_t reset_reason)
{
	bool recorded = false;

	spin_lock(&reset_reason_lock);
	if (!reset_reason_recorded) {
		mmio_write_32(TFA_SHARED_RESET_REASON_ADDR, reset_reason);
		dsbsy();
		reset_reason_recorded = true;
		recorded = true;
	}
	spin_unlock(&reset_reason_lock);

	return recorded;
}

void __dead2 qti_fatal_el3_exception_handler(void)
{
	unsigned int core;
	unsigned int error_code = QTI_FATAL_ERROR_UNKNOWN;
	uint32_t reason;

	core = plat_my_core_pos();
	reason = qti_fatal_panic_reason[core];
	if ((reason & QTI_FATAL_PANIC_REASON_VALID) != 0U) {
		reason &= ~QTI_FATAL_PANIC_REASON_VALID;
		if (reason <= QTI_FATAL_EXCEPTION_REASON_MAX)
			error_code = QTI_FATAL_ERROR_EL3_EXCEPTION_FIRST + reason;
	}

	qti_fatal_error_handler(error_code);
}

void __dead2 qti_fatal_error_handler(unsigned int error_code)
{
	/* Arm the reset before any fatal handling that could stall. */
	qti_watchdog_force_bite(WDOG_FATAL_RESET_DELAY_MS);

	/* Flush the fatal CPU cache before continuing fatal handling. */
	qti_flush_dcache();

	if (qti_record_reset_reason(error_code))
		ERROR("TF-A fatal error: code %u\n", error_code);

	qti_fatal_panic();
}
