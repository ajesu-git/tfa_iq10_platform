/*
 * Copyright (c) 2026 Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef QTI_PANIC_MACROS_S
#define QTI_PANIC_MACROS_S

#define QTI_FATAL_PANIC_REASON_VALID	0x80000000
	.extern qti_fatal_panic_reason

/* Preserve the TF-A exception or interrupt reason before crash reporting. */
.macro qti_report_unhandled report_handler
	msr	TPIDR_EL3, x30
	mov	x4, x0
	bl	plat_my_core_pos
	mov	x3, x0
	adr_l	x1, qti_fatal_panic_reason
	orr	w2, w4, #QTI_FATAL_PANIC_REASON_VALID
	str	w2, [x1, x3, lsl #2]
	mrs	x30, TPIDR_EL3
	b	\report_handler
.endm

#endif /* QTI_PANIC_MACROS_S */
