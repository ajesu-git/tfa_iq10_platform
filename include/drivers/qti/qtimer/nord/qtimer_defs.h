/*
 * Copyright (c) 2026, Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef QTIMER_DEFS_H
#define QTIMER_DEFS_H

/*
 * APSS_QTMR0_QTMR_AC base -> QTI_QTIMER_BASE (AC regs); the frame-2 counter
 * view sits at a fixed offset above the AC base.
 */
#define QTI_QTIMER_BASE			0x17810000

#define QTIMER0_F2V1_BASE_ADDRESS	(QTI_QTIMER_BASE + 0x5000)

/* NCC cluster sleep-timer frames use a 0x2000-byte frame stride. */
#define QTIMER0_F3V1_BASE_ADDRESS	(QTI_QTIMER_BASE + 0x7000)
#define QTIMER0_F4V1_BASE_ADDRESS	(QTI_QTIMER_BASE + 0x9000)
#define QTIMER0_F5V1_BASE_ADDRESS	(QTI_QTIMER_BASE + 0xb000)

#define QTIMER_NBR_FRAMES		7

/* NORD uses the CP15 and QTimer frame-2 secure interrupts. */
#define TIMER_SEC_CP15_INT_ID		29
#define TIMER_SEC_QTMR_INT_ID		72
#define TIMER_SEC_QTMR_FR3_INT_ID	73
#define TIMER_SEC_QTMR_FR4_INT_ID	74
#define TIMER_SEC_QTMR_FR5_INT_ID	75

/* NCC-specific secure QTimer frames 3, 4, and 5. */
#define QTI_QTIMER_NCC_SECURE_FRAMES	0x38

#endif /* QTIMER_DEFS_H */
