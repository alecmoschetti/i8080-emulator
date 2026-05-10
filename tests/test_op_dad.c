#include "cpu.h"
#include "mem.h"
#include "unity.h"

// needed to allow the build to work on Windows.
#ifdef noreturn
#undef noreturn
#endif

#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static struct CPUState cpu;

// NOLINTBEGIN(readability-magic-numbers)
void setUp()
{
    // Reset all fields in CPU, including memory
    memset(&cpu, 0, sizeof(cpu));
    cpu.memory = (uint8_t *)malloc(TOTAL_MEM);
    memset(cpu.memory, 0, TOTAL_MEM);
}

void tearDown()
{
    free(cpu.memory);
}

// Unit test functions for the DAD REG instructions
void test_dad_b(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x09);
    uint8_t test_data_b[] = {0x33, 0x00, 0x80, 0xFF};
    uint8_t test_data_c[] = {0x9F, 0x00, 0x00, 0xFF};
    uint8_t test_data_h[] = {0xA1, 0x00, 0x80, 0xFF};
    uint8_t test_data_l[] = {0x7B, 0x00, 0x00, 0xFF};
    uint8_t expected_h[] = {0xD5, 0x00, 0x00, 0xFF};
    uint8_t expected_l[] = {0x1A, 0x00, 0x00, 0xFE};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    int num_tests = sizeof(test_data_b) / sizeof(test_data_b[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.b = test_data_b[i];
        cpu.c = test_data_c[i];
        cpu.h = test_data_h[i];
        cpu.l = test_data_l[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_h[i], cpu.h);
        TEST_ASSERT_EQUAL_HEX(expected_l[i], cpu.l);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        // Also make sure register pair BC remains unchanged
        TEST_ASSERT_EQUAL_HEX(test_data_b[i], cpu.b);
        TEST_ASSERT_EQUAL_HEX(test_data_c[i], cpu.c);
    }
}

void test_dad_d(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x19);
    uint8_t test_data_d[] = {0x33, 0x00, 0x80, 0xFF};
    uint8_t test_data_e[] = {0x9F, 0x00, 0x00, 0xFF};
    uint8_t test_data_h[] = {0xA1, 0x00, 0x80, 0xFF};
    uint8_t test_data_l[] = {0x7B, 0x00, 0x00, 0xFF};
    uint8_t expected_h[] = {0xD5, 0x00, 0x00, 0xFF};
    uint8_t expected_l[] = {0x1A, 0x00, 0x00, 0xFE};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    int num_tests = sizeof(test_data_d) / sizeof(test_data_d[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.d = test_data_d[i];
        cpu.e = test_data_e[i];
        cpu.h = test_data_h[i];
        cpu.l = test_data_l[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_h[i], cpu.h);
        TEST_ASSERT_EQUAL_HEX(expected_l[i], cpu.l);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        // Also make sure register pair BC remains unchanged
        TEST_ASSERT_EQUAL_HEX(test_data_d[i], cpu.d);
        TEST_ASSERT_EQUAL_HEX(test_data_e[i], cpu.e);
    }
}

void test_dad_h(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x29);
    uint8_t test_data_h[] = {0xA1, 0x00, 0x80, 0xFF};
    uint8_t test_data_l[] = {0x7B, 0x00, 0x00, 0xFF};
    uint8_t expected_h[] = {0x42, 0x00, 0x00, 0xFF};
    uint8_t expected_l[] = {0xF6, 0x00, 0x00, 0xFE};
    uint8_t expected_c_flag[] = {1, 0, 1, 1};
    int num_tests = sizeof(test_data_h) / sizeof(test_data_h[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.h = test_data_h[i];
        cpu.l = test_data_l[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_h[i], cpu.h);
        TEST_ASSERT_EQUAL_HEX(expected_l[i], cpu.l);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
    }
}

void test_dad_sp(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x39);
    uint16_t test_data_sp[] = {0x339F, 0x0000, 0x8000, 0xFFFF};
    uint8_t test_data_h[] = {0xA1, 0x00, 0x80, 0xFF};
    uint8_t test_data_l[] = {0x7B, 0x00, 0x00, 0xFF};
    uint8_t expected_h[] = {0xD5, 0x00, 0x00, 0xFF};
    uint8_t expected_l[] = {0x1A, 0x00, 0x00, 0xFE};
    uint8_t expected_c_flag[] = {0, 0, 1, 1};
    int num_tests = sizeof(test_data_sp) / sizeof(test_data_sp[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.sp = test_data_sp[i];
        cpu.h = test_data_h[i];
        cpu.l = test_data_l[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_h[i], cpu.h);
        TEST_ASSERT_EQUAL_HEX(expected_l[i], cpu.l);
        TEST_ASSERT_EQUAL(expected_c_flag[i], cpu.flags.c);
        // Also make sure register SP remains unchanged
        TEST_ASSERT_EQUAL_HEX(test_data_sp[i], cpu.sp);
    }
}
// NOLINTEND(readability-magic-numbers)

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_dad_b);
    RUN_TEST(test_dad_d);
    RUN_TEST(test_dad_h);
    RUN_TEST(test_dad_sp);

    return UNITY_END();
}
