/*
 * Copyright (c) 2026 Qualcomm Technologies, Inc. and/or its subsidiaries.
 *
 * SPDX-License-Identifier: BSD-3-Clause
 */

#ifndef QTI_FATAL_ERROR_HANDLER_H
#define QTI_FATAL_ERROR_HANDLER_H

#include <cdefs.h>

/*
 * Fatal error codes are written unchanged as reset reasons. Zero is reserved
 * for an unset shared-IMEM reset-reason cookie.
 *
 * Values 1..16 encode TF-A EL3 vector reasons 0..15.
 */
#define QTI_FATAL_ERROR_EL3_EXCEPTION_FIRST	1U
#define QTI_FATAL_EXCEPTION_REASON_MAX		15U

#define QTI_FATAL_ERROR_NSEC_WDT		17U
#define QTI_FATAL_ERROR_NOC			18U
#define QTI_FATAL_ERROR_XPU			19U
#define QTI_FATAL_ERROR_UNKNOWN			20U

/* Add direct fatal source codes here with the previous fatal error code + 1. */

void __dead2 qti_fatal_error_handler(unsigned int error_code);
void __dead2 qti_fatal_panic(void);

#endif /* QTI_FATAL_ERROR_HANDLER_H */
