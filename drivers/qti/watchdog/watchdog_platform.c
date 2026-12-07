/*
 * Copyright (c) 2026, Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#include <common/debug.h>
#include <drivers/arm/gicv3.h>
#include <drivers/qti/watchdog/watchdog.h>
#include <drivers/qti/watchdog/watchdog_generic.h>
#include <watchdog_defs.h>

#ifdef QTI_FATAL_ERROR_HANDLER
#include <qti_fatal_error_handler.h>
#endif
#include <qti_interrupt_svc.h>
#include <qti_plat.h>

static void *bark_handler(void *ctx)
{
	qti_watchdog_pet();

	return ctx;
}

#ifdef QTI_WDOG_NSEC_BITE
static void *__dead2 nsec_bite_handler(void *ctx)
{
	(void)ctx;

#ifdef QTI_FATAL_ERROR_HANDLER
	qti_fatal_error_handler(QTI_FATAL_ERROR_NSEC_WDT);
#else
	ERROR("AP-NSEC watchdog bite\n");
	qti_watchdog_force_bite(WDOG_NSEC_RESET_DELAY_MS);

	for (;;) {
		/* Wait for the secure watchdog to reset the device. */
		wfi();
	}
#endif
}

static int qti_watchdog_nsec_bite_init(void)
{
	int ret;

	ret = qti_register_intr_type_el3(WDOG_NSEC_BITE_INT_ID,
					 nsec_bite_handler, NULL);
	if (ret != 0) {
		ERROR("Failure registering AP-NSEC watchdog bite: %d\n", ret);
		return ret;
	}

	gic_set_spi_routing(WDOG_NSEC_BITE_INT_ID, GICV3_IRM_ANY, 0U);

	return 0;
}
#endif

int qti_watchdog_platform_init(void)
{
	int ret;

	ret = qti_register_intr_type_el3(WDOG_BARK_INT_ID, bark_handler, NULL);
	if (ret != 0) {
		ERROR("Failure registering watchdog: %d\n", ret);
		return ret;
	}

	gic_set_spi_routing(WDOG_BARK_INT_ID, GICV3_IRM_ANY, 0U);

#ifdef QTI_WDOG_NSEC_BITE
	ret = qti_watchdog_nsec_bite_init();
	if (ret != 0) {
		qti_unregister_intr_type_el3(WDOG_BARK_INT_ID);
		return ret;
	}
#endif

	return 0;
}
