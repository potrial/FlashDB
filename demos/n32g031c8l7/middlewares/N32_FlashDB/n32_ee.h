/*
 * Copyright (c) 2020, Armink, <armink.ztl@gmail.com>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef N32_EE_H
#define N32_EE_H

#include <stdint.h>

#define N32_EE_SIZE 1024U

enum n32_ee_status
{
    N32_EE_OK = 0,
    N32_EE_ERR_NOT_READY = 0x100,
    N32_EE_ERR_ARGUMENT,
    N32_EE_ERR_STORAGE
};

/* These functions are called from the demo's main loop. */
uint32_t n32_ee_init(void);
uint32_t write_ee8(uint32_t address, uint32_t value);
/* Returns a byte, 0xFF for an unwritten address, or a status above 0xFF. */
uint32_t read_ee8(uint32_t address);

#endif
