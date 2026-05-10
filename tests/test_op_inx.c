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

// Unit test functions for the INX REG instructions
void test_inx_b(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x03);
    uint8_t test_data_b[] = {0x38, 0xFF, 0x00, 0x5D};
    uint8_t test_data_c[] = {0xFF, 0xFF, 0x00, 0x9E};
    uint8_t expected_b[] = {0x39, 0x00, 0x00, 0x5D};
    uint8_t expected_c[] = {0x00, 0x00, 0x01, 0x9F};
    int num_tests = sizeof(test_data_b) / sizeof(test_data_b[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.b = test_data_b[i];
        cpu.c = test_data_c[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_b[i], cpu.b);
        TEST_ASSERT_EQUAL_HEX(expected_c[i], cpu.c);
    }
}

void test_inx_d(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x13);
    uint8_t test_data_d[] = {0x38, 0xFF, 0x00, 0x5D};
    uint8_t test_data_e[] = {0xFF, 0xFF, 0x00, 0x9E};
    uint8_t expected_d[] = {0x39, 0x00, 0x00, 0x5D};
    uint8_t expected_e[] = {0x00, 0x00, 0x01, 0x9F};
    int num_tests = sizeof(test_data_d) / sizeof(test_data_d[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.d = test_data_d[i];
        cpu.e = test_data_e[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_d[i], cpu.d);
        TEST_ASSERT_EQUAL_HEX(expected_e[i], cpu.e);
    }
}

void test_inx_h(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x23);
    uint8_t test_data_h[] = {0x38, 0xFF, 0x00, 0x5D};
    uint8_t test_data_l[] = {0xFF, 0xFF, 0x00, 0x9E};
    uint8_t expected_h[] = {0x39, 0x00, 0x00, 0x5D};
    uint8_t expected_l[] = {0x00, 0x00, 0x01, 0x9F};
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
    }
}

void test_inx_sp(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x33);
    uint16_t test_data_sp[] = {0x38FF, 0xFFFF, 0x000, 0x5D9E};
    uint16_t expected_sp[] = {0x3900, 0x0000, 0x0001, 0x5D9F};
    int num_tests = sizeof(test_data_sp) / sizeof(test_data_sp[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.sp = test_data_sp[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_sp[i], cpu.sp);
    }
}
// NOLINTEND(readability-magic-numbers)

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_inx_b);
    RUN_TEST(test_inx_d);
    RUN_TEST(test_inx_h);
    RUN_TEST(test_inx_sp);

    return UNITY_END();
}
