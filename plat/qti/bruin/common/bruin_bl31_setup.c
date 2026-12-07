/*
 * Copyright (c) 2026 Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifdef QTI_FATAL_ERROR_HANDLER
#include <arch_helpers.h>

#include <bruin_plat.h>
#endif
#include <qti_plat.h>

void plat_qti_bl31_setup_pre(void)
{
	plat_cpuss_early_config();
}

void plat_qti_bl31_setup_post(void)
{
	plat_cpuss_late_config();
}

#ifdef QTI_FATAL_ERROR_HANDLER
void __dead2 bruin_panic(void)
{
	for (;;) {
		wfi();
	}
}

void __dead2 qti_panic(void)
{
	bruin_panic();
}

void __dead2 qti_fatal_panic(void)
{
	bruin_panic();
}
#endif /* QTI_FATAL_ERROR_HANDLER */
