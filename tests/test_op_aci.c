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

// Unit test functions for the ACI IMM8 instructions
void test_aci(void)
{
    uint8_t test_data_a[] = {0xA3, 0x00, 0x88};
    uint8_t test_data_imm[] = {0x3B, 0x00, 0x87};
    // We will test ADC with the following current carry flag values
    uint8_t test_data_carry[] = {1, 0, 1};
    uint8_t expected_result[] = {0xDF, 0x00, 0x10};
    uint8_t expected_s_flag[] = {1, 0, 0};
    uint8_t expected_z_flag[] = {0, 1, 0};
    uint8_t expected_c_flag[] = {0, 0, 1};
    uint8_t expected_ac_flag[] = {0, 0, 1};
    bool expected_p_flag[] = {0, 1, 0};
    int num_tests = sizeof(test_data_a) / sizeof(test_data_a[0]);
    for (int i = 0; i < num_tests; i++)
    {
        // Write the test instruction to RAM memory, the immediate value to be
        // tested should be stored right after
        mem_write(&cpu, RAM_START, 0xCE);
        mem_write(&cpu, RAM_START + 1, test_data_imm[i]);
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

    RUN_TEST(test_aci);

    return UNITY_END();
}
