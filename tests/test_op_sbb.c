#include "cpu.h"
#include "mem.h" // Needed for TOTAL_MEM
#include "unity.h"

// needed to allow the build to work on Windows.
#ifdef noreturn
#undef noreturn
#endif

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static struct CPUState cpu;
static const char *TMP_ROM =
    "./temp_rom.bin"; // created inside build/<target> dir

// Re-using helper function from test_mem to write some values to memory
// This will allow these tests to use the mem.h functions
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

// NOLINTBEGIN(readability-magic-numbers)
void setUp()
{
    // set the cpu fields to zero, resets pc which is important for the tests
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

// Unit test functions for the SBB REG instructions
void test_sbb_b(void)
{
    // Our cpu memory is empty, so we can set the registers we need to test
    // manually and call emulate on a specific instruction
    // Test data
    uint8_t data[] = {0x98};
    size_t data_size = sizeof(data);
    long bytes_written = write_tmp_rom(data, data_size);

    // Load the bytes into memory
    long bytes_loaded = mem_load(&cpu, TMP_ROM);
    // Make sure the data was written to memory successfully
    TEST_ASSERT_EQUAL_MESSAGE(data_size, bytes_written,
                              "WRITE TMP ROM FAILED!");
    TEST_ASSERT_NOT_NULL_MESSAGE(cpu.memory, "CPU MEMORY ALLOCATION FAILED!");
    TEST_ASSERT_TRUE(bytes_loaded);

    uint8_t test_data_a[] = {0x04, 0x12, 0x00, 0xB5};
    uint8_t test_data_b[] = {0x02, 0x00, 0x00, 0xB8};
    // We will test SBB with the following current borrow (carry flag) values
    uint8_t test_data_carry[] = {1, 1, 0, 1};
    uint8_t expected_result[] = {0x01, 0x11, 0x00, 0xFC};
    uint8_t expected_s_flag[] = {0, 0, 0, 1};
    uint8_t expected_z_flag[] = {0, 0, 1, 0};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    uint8_t expected_ac_flag[] = {1, 1, 0, 0};
    bool expected_p_flag[] = {0, 1, 1, 1};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = 0;
        cpu.a = test_data_a[i];
        cpu.b = test_data_b[i];
        cpu.flags.c = test_data_carry[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.a);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }

    remove(TMP_ROM);
}

void test_sbb_c(void)
{
    // Test data
    uint8_t data[] = {0x99};
    size_t data_size = sizeof(data);
    long bytes_written = write_tmp_rom(data, data_size);

    // Load the bytes into memory
    long bytes_loaded = mem_load(&cpu, TMP_ROM);
    // Make sure the data was written to memory successfully
    TEST_ASSERT_EQUAL_MESSAGE(data_size, bytes_written,
                              "WRITE TMP ROM FAILED!");
    TEST_ASSERT_NOT_NULL_MESSAGE(cpu.memory, "CPU MEMORY ALLOCATION FAILED!");
    TEST_ASSERT_TRUE(bytes_loaded);

    uint8_t test_data_a[] = {0x04, 0x12, 0x00, 0xB5};
    uint8_t test_data_c[] = {0x02, 0x00, 0x00, 0xB8};
    // We will test SBB with the following current borrow (carry flag) values
    uint8_t test_data_carry[] = {1, 1, 0, 1};
    uint8_t expected_result[] = {0x01, 0x11, 0x00, 0xFC};
    uint8_t expected_s_flag[] = {0, 0, 0, 1};
    uint8_t expected_z_flag[] = {0, 0, 1, 0};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    uint8_t expected_ac_flag[] = {1, 1, 0, 0};
    bool expected_p_flag[] = {0, 1, 1, 1};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = 0;
        cpu.a = test_data_a[i];
        cpu.c = test_data_c[i];
        cpu.flags.c = test_data_carry[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.a);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }

    remove(TMP_ROM);
}

void test_sbb_d(void)
{
    // Test data
    uint8_t data[] = {0x9A};
    size_t data_size = sizeof(data);
    long bytes_written = write_tmp_rom(data, data_size);

    // Load the bytes into memory
    long bytes_loaded = mem_load(&cpu, TMP_ROM);
    // Make sure the data was written to memory successfully
    TEST_ASSERT_EQUAL_MESSAGE(data_size, bytes_written,
                              "WRITE TMP ROM FAILED!");
    TEST_ASSERT_NOT_NULL_MESSAGE(cpu.memory, "CPU MEMORY ALLOCATION FAILED!");
    TEST_ASSERT_TRUE(bytes_loaded);

    uint8_t test_data_a[] = {0x04, 0x12, 0x00, 0xB5};
    uint8_t test_data_d[] = {0x02, 0x00, 0x00, 0xB8};
    // We will test SBB with the following current borrow (carry flag) values
    uint8_t test_data_carry[] = {1, 1, 0, 1};
    uint8_t expected_result[] = {0x01, 0x11, 0x00, 0xFC};
    uint8_t expected_s_flag[] = {0, 0, 0, 1};
    uint8_t expected_z_flag[] = {0, 0, 1, 0};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    uint8_t expected_ac_flag[] = {1, 1, 0, 0};
    bool expected_p_flag[] = {0, 1, 1, 1};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = 0;
        cpu.a = test_data_a[i];
        cpu.d = test_data_d[i];
        cpu.flags.c = test_data_carry[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.a);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }

    remove(TMP_ROM);
}

void test_sbb_e(void)
{
    // Test data
    uint8_t data[] = {0x9B};
    size_t data_size = sizeof(data);
    long bytes_written = write_tmp_rom(data, data_size);

    // Load the bytes into memory
    long bytes_loaded = mem_load(&cpu, TMP_ROM);
    // Make sure the data was written to memory successfully
    TEST_ASSERT_EQUAL_MESSAGE(data_size, bytes_written,
                              "WRITE TMP ROM FAILED!");
    TEST_ASSERT_NOT_NULL_MESSAGE(cpu.memory, "CPU MEMORY ALLOCATION FAILED!");
    TEST_ASSERT_TRUE(bytes_loaded);

    uint8_t test_data_a[] = {0x04, 0x12, 0x00, 0xB5};
    uint8_t test_data_e[] = {0x02, 0x00, 0x00, 0xB8};
    // We will test SBB with the following current borrow (carry flag) values
    uint8_t test_data_carry[] = {1, 1, 0, 1};
    uint8_t expected_result[] = {0x01, 0x11, 0x00, 0xFC};
    uint8_t expected_s_flag[] = {0, 0, 0, 1};
    uint8_t expected_z_flag[] = {0, 0, 1, 0};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    uint8_t expected_ac_flag[] = {1, 1, 0, 0};
    bool expected_p_flag[] = {0, 1, 1, 1};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = 0;
        cpu.a = test_data_a[i];
        cpu.e = test_data_e[i];
        cpu.flags.c = test_data_carry[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.a);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }

    remove(TMP_ROM);
}

void test_sbb_h(void)
{
    // Test data
    uint8_t data[] = {0x9C};
    size_t data_size = sizeof(data);
    long bytes_written = write_tmp_rom(data, data_size);

    // Load the bytes into memory
    long bytes_loaded = mem_load(&cpu, TMP_ROM);
    // Make sure the data was written to memory successfully
    TEST_ASSERT_EQUAL_MESSAGE(data_size, bytes_written,
                              "WRITE TMP ROM FAILED!");
    TEST_ASSERT_NOT_NULL_MESSAGE(cpu.memory, "CPU MEMORY ALLOCATION FAILED!");
    TEST_ASSERT_TRUE(bytes_loaded);

    uint8_t test_data_a[] = {0x04, 0x12, 0x00, 0xB5};
    uint8_t test_data_h[] = {0x02, 0x00, 0x00, 0xB8};
    // We will test SBB with the following current borrow (carry flag) values
    uint8_t test_data_carry[] = {1, 1, 0, 1};
    uint8_t expected_result[] = {0x01, 0x11, 0x00, 0xFC};
    uint8_t expected_s_flag[] = {0, 0, 0, 1};
    uint8_t expected_z_flag[] = {0, 0, 1, 0};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    uint8_t expected_ac_flag[] = {1, 1, 0, 0};
    bool expected_p_flag[] = {0, 1, 1, 1};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = 0;
        cpu.a = test_data_a[i];
        cpu.h = test_data_h[i];
        cpu.flags.c = test_data_carry[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.a);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }

    remove(TMP_ROM);
}

void test_sbb_l(void)
{
    // Test data
    uint8_t data[] = {0x9D};
    size_t data_size = sizeof(data);
    long bytes_written = write_tmp_rom(data, data_size);

    // Load the bytes into memory
    long bytes_loaded = mem_load(&cpu, TMP_ROM);
    // Make sure the data was written to memory successfully
    TEST_ASSERT_EQUAL_MESSAGE(data_size, bytes_written,
                              "WRITE TMP ROM FAILED!");
    TEST_ASSERT_NOT_NULL_MESSAGE(cpu.memory, "CPU MEMORY ALLOCATION FAILED!");
    TEST_ASSERT_TRUE(bytes_loaded);

    uint8_t test_data_a[] = {0x04, 0x12, 0x00, 0xB5};
    uint8_t test_data_l[] = {0x02, 0x00, 0x00, 0xB8};
    // We will test SBB with the following current borrow (carry flag) values
    uint8_t test_data_carry[] = {1, 1, 0, 1};
    uint8_t expected_result[] = {0x01, 0x11, 0x00, 0xFC};
    uint8_t expected_s_flag[] = {0, 0, 0, 1};
    uint8_t expected_z_flag[] = {0, 0, 1, 0};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    uint8_t expected_ac_flag[] = {1, 1, 0, 0};
    bool expected_p_flag[] = {0, 1, 1, 1};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = 0;
        cpu.a = test_data_a[i];
        cpu.l = test_data_l[i];
        cpu.flags.c = test_data_carry[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.a);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }

    remove(TMP_ROM);
}

void test_sbb_m(void)
{
    // Test data
    // Data will be formatted as:
    // | Instruction | Data pointed to by HL | Data pointed to by HL | etc.
    // Note: These are the same test values as for the above tests, but now,
    // the addend values will be stored in memory instead of a register
    uint8_t data[] = {0x9E, 0x02, 0x00, 0x00, 0xB8};
    size_t data_size = sizeof(data);
    long bytes_written = write_tmp_rom(data, data_size);

    // Load the bytes into memory
    long bytes_loaded = mem_load(&cpu, TMP_ROM);
    // Make sure the data was written to memory successfully
    TEST_ASSERT_EQUAL_MESSAGE(data_size, bytes_written,
                              "WRITE TMP ROM FAILED!");
    TEST_ASSERT_NOT_NULL_MESSAGE(cpu.memory, "CPU MEMORY ALLOCATION FAILED!");
    TEST_ASSERT_TRUE(bytes_loaded);

    uint8_t test_data_a[] = {0x04, 0x12, 0x00, 0xB5};
    // We will test SBB with the following current borrow (carry flag) values
    uint8_t test_data_carry[] = {1, 1, 0, 1};
    uint8_t expected_result[] = {0x01, 0x11, 0x00, 0xFC};
    uint8_t expected_s_flag[] = {0, 0, 0, 1};
    uint8_t expected_z_flag[] = {0, 0, 1, 0};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    uint8_t expected_ac_flag[] = {1, 1, 0, 0};
    bool expected_p_flag[] = {0, 1, 1, 1};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    // Initialize H and L to point at address 0x0000 0000
    cpu.h = 0x0000;
    cpu.l = 0x0000;
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = 0;
        // Each iteration, we increment L by 1 to point at the next mem location
        cpu.l++;
        cpu.a = test_data_a[i];
        cpu.flags.c = test_data_carry[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.a);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }

    remove(TMP_ROM);
}

void test_sbb_a(void)
{
    // Test data
    uint8_t data[] = {0x9F};
    size_t data_size = sizeof(data);
    long bytes_written = write_tmp_rom(data, data_size);

    // Load the bytes into memory
    long bytes_loaded = mem_load(&cpu, TMP_ROM);
    // Make sure the data was written to memory successfully
    TEST_ASSERT_EQUAL_MESSAGE(data_size, bytes_written,
                              "WRITE TMP ROM FAILED!");
    TEST_ASSERT_NOT_NULL_MESSAGE(cpu.memory, "CPU MEMORY ALLOCATION FAILED!");
    TEST_ASSERT_TRUE(bytes_loaded);

    uint8_t test_data_a[] = {0x04, 0x12, 0xB5};
    // We will test SBB with the following current borrow (carry flag) values
    uint8_t test_data_carry[] = {1, 0, 1};
    uint8_t expected_result[] = {0xFF, 0x00, 0xFF};
    uint8_t expected_s_flag[] = {1, 0, 1};
    uint8_t expected_z_flag[] = {0, 1, 0};
    uint8_t expected_c_flag[] = {1, 0, 1};
    uint8_t expected_ac_flag[] = {0, 1, 0};
    bool expected_p_flag[] = {1, 1, 1};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = 0;
        cpu.a = test_data_a[i];
        cpu.flags.c = test_data_carry[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.a);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }

    remove(TMP_ROM);
}
// NOLINTEND(readability-magic-numbers)

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_sbb_b);
    RUN_TEST(test_sbb_c);
    RUN_TEST(test_sbb_d);
    RUN_TEST(test_sbb_e);
    RUN_TEST(test_sbb_h);
    RUN_TEST(test_sbb_l);
    RUN_TEST(test_sbb_m);
    RUN_TEST(test_sbb_a);

    return UNITY_END();
}
