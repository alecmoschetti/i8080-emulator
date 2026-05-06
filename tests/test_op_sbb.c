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
    // Reset CPU fields
    memset(&cpu, 0, sizeof(cpu));
    cpu.memory = (uint8_t *)malloc(TOTAL_MEM);
    memset(cpu.memory, 0, TOTAL_MEM);
}

void tearDown()
{
    free(cpu.memory);
}

// Unit test functions for the SBB REG instructions
void test_sbb_b(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x98);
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
        cpu.pc = RAM_START;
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
}

void test_sbb_c(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x99);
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
        cpu.pc = RAM_START;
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
}

void test_sbb_d(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x9A);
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
        cpu.pc = RAM_START;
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
}

void test_sbb_e(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x9B);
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
        cpu.pc = RAM_START;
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
}

void test_sbb_h(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x9C);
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
        cpu.pc = RAM_START;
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
}

void test_sbb_l(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x9D);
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
        cpu.pc = RAM_START;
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
}

void test_sbb_m(void)
{
    // Test data
    // Data will be formatted as:
    // | Instruction | Data pointed to by HL | Data pointed to by HL | etc.
    // Note: These are the same test values as for the above tests, but now,
    // the addend values will be stored in memory instead of a register
    // Write data to RAM memory
    uint8_t data[] = {0x9E, 0x02, 0x00, 0x00, 0xB8};
    for (int i = 0; i < 5; i++)
    {
        mem_write(&cpu, RAM_START + i, data[i]);
    }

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
    // Initialize H and L to point at RAM_START 0x2000
    cpu.h = 0x20;
    cpu.l = 0x00;
    for (int i = 0; i < num_tests; i++)
    {
        // Reset pc to test the same instruction again with new values
        cpu.pc = RAM_START;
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
}

void test_sbb_a(void)
{
    // Write the test instruction to RAM memory
    mem_write(&cpu, RAM_START, 0x9F);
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
        cpu.pc = RAM_START;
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
