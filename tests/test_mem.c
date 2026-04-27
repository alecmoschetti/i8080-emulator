#include "cpu.h" // Need this to set and check state
#include "mem.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

#ifndef MEM_H
#error "ERROR! mem.h was not included!"
#endif

static const char *TMP_ROM =
    "./temp_rom.bin"; // created inside build/<target> dir
static struct CPUState cpu;

// Set up, tear down, and helper functions for staging ////////////////////////

long write_tmp_rom(const uint8_t *data, size_t len)
{
    FILE *fp = fopen(TMP_ROM, "wb");
    if (fp == NULL)
    {
        return -1;
    }

    size_t bytes_written = fwrite(data, 1, len, fp);
    fclose(fp);

    if (bytes_written < len)
    {
        return -1;
    }

    return (long)bytes_written;
}

void setUp()
{
    // set the cpu fields to zero
    memset(&cpu, 0, sizeof(cpu));
    cpu.memory = (uint8_t *)malloc(TOTAL_MEM);
    // allocates memory for cpu and zero's the state.
    memset(cpu.memory, 0, TOTAL_MEM);
}

void tearDown()
{
    // Free the previous memory so we start with a fresh state on next setUp()
    free(cpu.memory);
}

// End set up, tear down, and helper functions ////////////////////////////////

// Unit test functions below here /////////////////////////////////////////////

void test_mem_load_easy(void)
{
    // NOLINTBEGIN(readability-magic-numbers)
    uint8_t data[] = {0x1B, 0xAD, 0xB0, 0x02};
    // NOLINTEND(readability-magic-numbers)
    size_t data_size = sizeof(data);
    long bytes_written = write_tmp_rom(data, data_size);

    long bytes_loaded = mem_load(&cpu, TMP_ROM);

    // Not really the tests we care about but still worth confirming
    TEST_ASSERT_EQUAL_MESSAGE(data_size, bytes_written,
                              "WRITE TMP ROM FAILED!");
    TEST_ASSERT_NOT_NULL_MESSAGE(cpu.memory, "CPU MEMORY ALLOCATION FAILED!");
    TEST_ASSERT_TRUE(bytes_loaded);

    for (unsigned i = 0; i < data_size; i++)
    {
        TEST_ASSERT_EQUAL_HEX(data[i], cpu.memory[i]);
    }

    remove(TMP_ROM);
}

void test_mem_load_failure(void)
{
    // Supplying a non-existant file to test failure
    long bytes_loaded = mem_load(&cpu, "./fake.bin");
    TEST_ASSERT_EQUAL(-1, bytes_loaded);

    // Everything else still zero
    for (unsigned i = 0; i < TOTAL_MEM; i++)
    {
        TEST_ASSERT_EQUAL_HEX8(0x00, cpu.memory[i]);
    }
}

void test_mem_load_no_extra_bytes(void)
{
    // NOLINTBEGIN(readability-magic-numbers)
    uint8_t data[] = {0x1B, 0xAD, 0xB0, 0x02};
    // NOLINTEND(readability-magic-numbers)
    size_t data_size = sizeof(data);

    write_tmp_rom(data, data_size);
    mem_load(&cpu, TMP_ROM);

    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.memory[4]);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.memory[RAM_START]);

    remove(TMP_ROM);
}

void test_mem_load_spaceinv_rom_size(void)
{
    // NOLINTBEGIN(readability-magic-numbers)
    uint8_t data[RAM_START];
    size_t data_size = sizeof(data);
    memset(data, 0xFF, data_size);
    // NOLINTEND(readability-magic-numbers)

    write_tmp_rom(data, data_size);
    long bytes_loaded = mem_load(&cpu, TMP_ROM);

    TEST_ASSERT_EQUAL(RAM_START, bytes_loaded);
    TEST_ASSERT_EQUAL_HEX8(0xFF, cpu.memory[ROM_START]);
    TEST_ASSERT_EQUAL_HEX8(0xFF, cpu.memory[ROM_END]);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.memory[RAM_START]);
    TEST_ASSERT_EQUAL_HEX8(0x00, cpu.memory[RAM_END]);

    remove(TMP_ROM);
}

void test_mem_init_and_mem_free_simple(void)
{
    // Different one that set up for accurate test
    struct CPUState new_cpu = {0};
    TEST_ASSERT_TRUE(mem_init(&new_cpu));
    mem_free(&new_cpu);
    TEST_ASSERT_NULL(new_cpu.memory);
}

// End unit test functions ////////////////////////////////////////////////////

int main(void)
{
    UNITY_BEGIN();

    // This is where I got a lot of this magic number hex data
    // https://en.wikipedia.org/wiki/Hexspeak

    // ROM LOADING TESTS //////////////////////////////////////////////////////
    RUN_TEST(test_mem_load_easy);
    RUN_TEST(test_mem_load_failure);
    RUN_TEST(test_mem_load_no_extra_bytes);
    RUN_TEST(test_mem_load_spaceinv_rom_size);

    // MEM INIT AND FREE TESTS ////////////////////////////////////////////////
    RUN_TEST(test_mem_init_and_mem_free_simple);

    return UNITY_END();
}
