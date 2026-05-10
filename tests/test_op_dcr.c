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

// Unit test functions for the DCR REG instructions
void test_dcr_b(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x05);
    uint8_t test_data_b[] = {0x40, 0x00, 0xFF, 0x7F, 0x01};
    uint8_t expected_result[] = {0x3F, 0xFF, 0xFE, 0x7E, 0x00};
    uint8_t expected_s_flag[] = {0, 1, 1, 0, 0};
    uint8_t expected_z_flag[] = {0, 0, 0, 0, 1};
    uint8_t expected_ac_flag[] = {0, 0, 1, 1, 1};
    bool expected_p_flag[] = {1, 1, 0, 1, 1};
    int num_tests = sizeof(test_data_b) / sizeof(test_data_b[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.b = test_data_b[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.b);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }
}

void test_dcr_c(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x0D);
    uint8_t test_data_c[] = {0x40, 0x00, 0xFF, 0x7F};
    uint8_t expected_result[] = {0x3F, 0xFF, 0xFE, 0x7E};
    uint8_t expected_s_flag[] = {0, 1, 1, 0};
    uint8_t expected_z_flag[] = {0, 0, 0, 0};
    uint8_t expected_ac_flag[] = {0, 0, 1, 1};
    bool expected_p_flag[] = {1, 1, 0, 1};
    int num_tests = sizeof(test_data_c) / sizeof(test_data_c[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.c = test_data_c[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.c);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }
}

void test_dcr_d(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x15);
    uint8_t test_data_d[] = {0x40, 0x00, 0xFF, 0x7F};
    uint8_t expected_result[] = {0x3F, 0xFF, 0xFE, 0x7E};
    uint8_t expected_s_flag[] = {0, 1, 1, 0};
    uint8_t expected_z_flag[] = {0, 0, 0, 0};
    uint8_t expected_ac_flag[] = {0, 0, 1, 1};
    bool expected_p_flag[] = {1, 1, 0, 1};
    int num_tests = sizeof(test_data_d) / sizeof(test_data_d[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.d = test_data_d[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.d);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }
}

void test_dcr_e(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x1D);
    uint8_t test_data_e[] = {0x40, 0x00, 0xFF, 0x7F};
    uint8_t expected_result[] = {0x3F, 0xFF, 0xFE, 0x7E};
    uint8_t expected_s_flag[] = {0, 1, 1, 0};
    uint8_t expected_z_flag[] = {0, 0, 0, 0};
    uint8_t expected_ac_flag[] = {0, 0, 1, 1};
    bool expected_p_flag[] = {1, 1, 0, 1};
    int num_tests = sizeof(test_data_e) / sizeof(test_data_e[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.e = test_data_e[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.e);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }
}

void test_dcr_h(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x25);
    uint8_t test_data_h[] = {0x40, 0x00, 0xFF, 0x7F};
    uint8_t expected_result[] = {0x3F, 0xFF, 0xFE, 0x7E};
    uint8_t expected_s_flag[] = {0, 1, 1, 0};
    uint8_t expected_z_flag[] = {0, 0, 0, 0};
    uint8_t expected_ac_flag[] = {0, 0, 1, 1};
    bool expected_p_flag[] = {1, 1, 0, 1};
    int num_tests = sizeof(test_data_h) / sizeof(test_data_h[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.h = test_data_h[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.h);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }
}

void test_dcr_l(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x2D);
    uint8_t test_data_l[] = {0x40, 0x00, 0xFF, 0x7F};
    uint8_t expected_result[] = {0x3F, 0xFF, 0xFE, 0x7E};
    uint8_t expected_s_flag[] = {0, 1, 1, 0};
    uint8_t expected_z_flag[] = {0, 0, 0, 0};
    uint8_t expected_ac_flag[] = {0, 0, 1, 1};
    bool expected_p_flag[] = {1, 1, 0, 1};
    int num_tests = sizeof(test_data_l) / sizeof(test_data_l[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.l = test_data_l[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.l);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }
}

void test_dcr_m(void)
{
    // Data will be formatted as:
    // | Instruction | Data pointed to by HL | Data pointed to by HL | etc.
    // Note: These are the same test values as for the above tests, but now,
    // the addend values will be stored in memory instead of a register
    // Write data to RAM memory
    uint8_t data[] = {0x35, 0x40, 0x00, 0xFF, 0x7F};
    for (int i = 0; i < 5; i++)
    {
        mem_write(&cpu, RAM_START + i, data[i]);
    }

    uint8_t expected_result[] = {0x3F, 0xFF, 0xFE, 0x7E};
    uint8_t expected_s_flag[] = {0, 1, 1, 0};
    uint8_t expected_z_flag[] = {0, 0, 0, 0};
    uint8_t expected_ac_flag[] = {0, 0, 1, 1};
    bool expected_p_flag[] = {1, 1, 0, 1};
    int num_tests = sizeof(expected_result) / sizeof(expected_result[0]);
    // Initialize H and L to point at address RAM_START 0x2000
    cpu.h = 0x20;
    cpu.l = 0x00;
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        // Each iteration, we increment L by 1 to point at the next mem location
        cpu.l++;
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], get_pseudoreg_m_val(&cpu));
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }
}

void test_dcr_a(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x3D);
    uint8_t test_data_a[] = {0x40, 0x00, 0xFF, 0x7F};
    uint8_t expected_result[] = {0x3F, 0xFF, 0xFE, 0x7E};
    uint8_t expected_s_flag[] = {0, 1, 1, 0};
    uint8_t expected_z_flag[] = {0, 0, 0, 0};
    uint8_t expected_ac_flag[] = {0, 0, 1, 1};
    bool expected_p_flag[] = {1, 1, 0, 1};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
        cpu.a = test_data_a[i];
        emulate(&cpu);
        TEST_ASSERT_EQUAL_HEX(expected_result[i], cpu.a);
        TEST_ASSERT_EQUAL(expected_s_flag[i], cpu.flags.s);
        TEST_ASSERT_EQUAL(expected_z_flag[i], cpu.flags.z);
        TEST_ASSERT_EQUAL(expected_ac_flag[i], cpu.flags.ac);
        TEST_ASSERT_EQUAL(expected_p_flag[i], cpu.flags.p);
    }
}
// NOLINTEND(readability-magic-numbers)

int main(void)
{
    UNITY_BEGIN();

    RUN_TEST(test_dcr_b);
    RUN_TEST(test_dcr_c);
    RUN_TEST(test_dcr_d);
    RUN_TEST(test_dcr_e);
    RUN_TEST(test_dcr_h);
    RUN_TEST(test_dcr_l);
    RUN_TEST(test_dcr_m);
    RUN_TEST(test_dcr_a);

    return UNITY_END();
}
