/*
 * Copyright (c) 2006-2018, RT-Thread Development Team
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#ifndef N32_FAL_CFG_H
#define N32_FAL_CFG_H

/* The Keil target limits firmware to 0x08000000 through 0x0800E7FF. */
#define N32_EE_FLASH_BASE 0x0800E800U
#define N32_EE_FLASH_SIZE 0x1800U
#define N32_EE_FLASH_PAGE_SIZE 512U
#define N32_EE_PARTITION_NAME "n32_ee"
#define N32_EE_FLASH_NAME "n32g031_ee"

extern const struct fal_flash_dev n32_ee_flash;

#define FAL_FLASH_DEV_TABLE { &n32_ee_flash }
#define FAL_PART_HAS_TABLE_CFG
#define FAL_PART_TABLE \
    { { FAL_PART_MAGIC_WORD, N32_EE_PARTITION_NAME, N32_EE_FLASH_NAME, 0, N32_EE_FLASH_SIZE, 0 } }

#endif
