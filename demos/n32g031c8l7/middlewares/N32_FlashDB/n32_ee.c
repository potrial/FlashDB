/*
 * Copyright (c) 2020, Armink, <armink.ztl@gmail.com>
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include "n32_ee.h"
#include "n32g031_flash.h"
#include <flashdb.h>
#include <string.h>

#define N32_EE_SECTOR_SIZE 2048U
#define N32_EE_BLOCK_SIZE 256U

static struct fdb_kvdb ee_db;
static const char *const ee_keys[N32_EE_SIZE / N32_EE_BLOCK_SIZE] = { "ee0", "ee1", "ee2", "ee3" };
/* Keep the block buffer off the stack while KVDB runs garbage collection. */
static uint8_t ee_block[N32_EE_BLOCK_SIZE];
static bool flash_failed;

static bool flash_range_valid(long offset, size_t size)
{
    return offset >= 0 && (size_t)offset <= N32_EE_FLASH_SIZE
            && size <= N32_EE_FLASH_SIZE - (size_t)offset;
}

static int flash_error(const char *operation, uint32_t address)
{
    flash_failed = true;
    printf("[N32 EEPROM] %s at 0x%08lX\r\n", operation, (unsigned long)address);
    return -1;
}

static int flash_read(long offset, uint8_t *buffer, size_t size)
{
    if (!flash_range_valid(offset, size))
    {
        return flash_error("invalid read", N32_EE_FLASH_BASE + (uint32_t)offset);
    }
    if (size != 0)
    {
        memcpy(buffer, (const void *)(uintptr_t)(N32_EE_FLASH_BASE + (uint32_t)offset), size);
    }
    return (int)size;
}

static int flash_write(long offset, const uint8_t *buffer, size_t size)
{
    uint32_t address = N32_EE_FLASH_BASE + (uint32_t)offset;
    uint32_t word;
    size_t pos;

    if (!flash_range_valid(offset, size) || (address % sizeof(word)) != 0 || (size % sizeof(word)) != 0)
    {
        return flash_error("invalid write", address);
    }

    for (pos = 0; pos < size; pos += sizeof(word))
    {
        if (*(const volatile uint32_t *)(uintptr_t)(address + pos) != UINT32_MAX)
        {
            return flash_error("write requires an erased word", address + (uint32_t)pos);
        }
    }

    FLASH_Unlock();
    for (pos = 0; pos < size; pos += sizeof(word))
    {
        memcpy(&word, buffer + pos, sizeof(word));
        /* Preserve the erased state, including the ECC bits, for all-ones words. */
        if (word != UINT32_MAX && FLASH_ProgramWord(address + (uint32_t)pos, word) != FLASH_COMPL)
        {
            FLASH_Lock();
            return flash_error("program failed", address + (uint32_t)pos);
        }
    }
    FLASH_Lock();
    return (int)size;
}

static int flash_erase(long offset, size_t size)
{
    uint32_t address = N32_EE_FLASH_BASE + (uint32_t)offset;
    size_t pos;

    if (!flash_range_valid(offset, size) || (address % N32_EE_FLASH_PAGE_SIZE) != 0
            || (size % N32_EE_FLASH_PAGE_SIZE) != 0)
    {
        return flash_error("invalid erase", address);
    }

    FLASH_Unlock();
    for (pos = 0; pos < size; pos += N32_EE_FLASH_PAGE_SIZE)
    {
        if (FLASH_EraseOnePage(address + (uint32_t)pos) != FLASH_COMPL)
        {
            FLASH_Lock();
            return flash_error("erase failed", address + (uint32_t)pos);
        }
    }
    FLASH_Lock();
    return (int)size;
}

const struct fal_flash_dev n32_ee_flash =
{
    .name = N32_EE_FLASH_NAME,
    .addr = N32_EE_FLASH_BASE,
    .len = N32_EE_FLASH_SIZE,
    .blk_size = N32_EE_FLASH_PAGE_SIZE,
    .ops = { .read = flash_read, .write = flash_write, .erase = flash_erase },
    .write_gran = FDB_WRITE_GRAN
};

static uint32_t ee_result(fdb_err_t result)
{
    if (flash_failed)
    {
        /* Recovery must reload the on-flash state after a failed program or erase. */
        fdb_kvdb_deinit(&ee_db);
        return N32_EE_ERR_STORAGE;
    }
    if (result != FDB_NO_ERR)
    {
        printf("[N32 EEPROM] FlashDB error %d\r\n", (int)result);
        return N32_EE_ERR_STORAGE;
    }
    return N32_EE_OK;
}

uint32_t n32_ee_init(void)
{
    uint32_t sector_size = N32_EE_SECTOR_SIZE;

    if (ee_db.parent.init_ok)
    {
        return N32_EE_OK;
    }
    flash_failed = false;
    fdb_kvdb_control(&ee_db, FDB_KVDB_CTRL_SET_SEC_SIZE, &sector_size);
    return ee_result(fdb_kvdb_init(&ee_db, "n32_ee", N32_EE_PARTITION_NAME, NULL, NULL));
}

static uint32_t load_block(uint32_t address)
{
    struct fdb_kv kv;
    struct fdb_blob blob;

    if (!ee_db.parent.init_ok)
    {
        return N32_EE_ERR_NOT_READY;
    }
    if (address >= N32_EE_SIZE)
    {
        return N32_EE_ERR_ARGUMENT;
    }

    if (fdb_kv_get_obj(&ee_db, ee_keys[address / N32_EE_BLOCK_SIZE], &kv) == NULL)
    {
        memset(ee_block, 0xFF, sizeof(ee_block));
    }
    else
    {
        fdb_kv_to_blob(&kv, fdb_blob_make(&blob, ee_block, sizeof(ee_block)));
        if (blob.saved.len != sizeof(ee_block) || fdb_blob_read((fdb_db_t)&ee_db, &blob) != sizeof(ee_block))
        {
            return ee_result(FDB_READ_ERR);
        }
    }
    return ee_result(FDB_NO_ERR);
}

uint32_t write_ee8(uint32_t address, uint32_t value)
{
    struct fdb_blob blob;
    size_t offset = address % N32_EE_BLOCK_SIZE;
    uint32_t status;

    if (value > UINT8_MAX)
    {
        return N32_EE_ERR_ARGUMENT;
    }

    status = load_block(address);
    if (status != N32_EE_OK || ee_block[offset] == value)
    {
        return status;
    }

    ee_block[offset] = (uint8_t)value;
    return ee_result(fdb_kv_set_blob(&ee_db, ee_keys[address / N32_EE_BLOCK_SIZE],
            fdb_blob_make(&blob, ee_block, sizeof(ee_block))));
}

uint32_t read_ee8(uint32_t address)
{
    uint32_t status = load_block(address);

    if (status != N32_EE_OK)
    {
        return status;
    }
    return ee_block[address % N32_EE_BLOCK_SIZE];
}
