#include "cpu.h" // Need this to set and check state
#include "branch.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

#ifndef BRANCH_H
#error "ERROR! branch.h was not included!"
#endif

#define TOTAL_MEM 0x10000

// NOLINTBEGIN(readability-function-size, readability-magic-numbers)

static struct CPUState cpu;

// Include anything you'd like to run before each test
void setUp()
{
    static int initialized = 0;

    if (!initialized)
    {
        build_opcode_table();
        initialized = 1;
    }
    
    // set the cpu fields to zero
    memset(&cpu, 0, sizeof(cpu));
    cpu.memory = (uint8_t *)malloc(TOTAL_MEM);
    // allocates memory for cpu and zero's the state.
    memset(cpu.memory, 0, TOTAL_MEM);
}

// Include anything you'd like to run after each test
void tearDown()
{
    // Free the previous memory so we start with a fresh state on next setUp()
    free(cpu.memory);
}

// End set up, tear down, and helper functions

void test_ret_unconditional(void)
{
    cpu.pc = 0x0100;
    cpu.sp = 0x2000;

    // Set RE opcode
    cpu.memory[cpu.pc] = 0xC9;

    // Return address on the stack
    cpu.memory[cpu.sp] = 0x34;
    cpu.memory[cpu.sp + 1] = 0x12;

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x1234, cpu.pc);
    TEST_ASSERT_EQUAL_HEX16(0x2002, cpu.sp);
}

void test_rz_should_return_when_zero_set(void)
{
    cpu.pc = 0x0100;
    cpu.sp = 0x2000;

    // Set RZ opcode
    cpu.memory[cpu.pc] = 0xC8;

    // Set Flag
    cpu.flags.z = 1;

    // Return address on the stack
    cpu.memory[cpu.sp] = 0x78;
    cpu.memory[cpu.sp + 1] = 0x56;

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x5678, cpu.pc);
    TEST_ASSERT_EQUAL_HEX16(0x2002, cpu.sp);
}

void test_rz_should_not_return_when_zero_clear(void)
{
    cpu.pc = 0x0100;
    cpu.sp = 0x2000;

    // Set RZ opcode
    cpu.memory[cpu.pc] = 0xC8;

    // Set Flag
    cpu.flags.z = 0;

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x0101, cpu.pc);
    TEST_ASSERT_EQUAL_HEX16(0x2000, cpu.sp);
}

void test_jmp_unconditional(void)
{
    cpu.pc = 0x0100;

    // JMP opcode
    cpu.memory[cpu.pc] = 0xC3;

    // Target address = 0x5678
    cpu.memory[cpu.pc + 1] = 0x78; // low byte
    cpu.memory[cpu.pc + 2] = 0x56; // high byte

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x5678, cpu.pc);
}

void test_jz_should_jump_when_zero_set(void)
{
    cpu.pc = 0x0100;
    cpu.flags.z = 1;

    // JZ opcode
    cpu.memory[cpu.pc] = 0xCA;

    // Target address = 0x3456
    cpu.memory[cpu.pc + 1] = 0x56;
    cpu.memory[cpu.pc + 2] = 0x34;

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x3456, cpu.pc);
}

void test_jz_should_not_jump_when_zero_clear(void)
{
    cpu.pc = 0x0100;
    cpu.flags.z = 0;

    // JZ opcode
    cpu.memory[cpu.pc] = 0xCA;

    // Dummy target address
    cpu.memory[cpu.pc + 1] = 0xAA;
    cpu.memory[cpu.pc + 2] = 0xBB;

    emulate(&cpu);

    // PC should advance past opcode + 16-bit immediate
    TEST_ASSERT_EQUAL_HEX16(0x0103, cpu.pc);
}

void test_call_unconditional(void)
{
    cpu.pc = 0x0100;
    cpu.sp = 0x2000;

    // CALL opcode
    cpu.memory[cpu.pc] = 0xCD;

    // Target address = 0x3456
    cpu.memory[cpu.pc + 1] = 0x56; // low
    cpu.memory[cpu.pc + 2] = 0x34; // high

    emulate(&cpu);

    // PC should jump to target
    TEST_ASSERT_EQUAL_HEX16(0x3456, cpu.pc);

    // SP should decrease by 2
    TEST_ASSERT_EQUAL_HEX16(0x1FFE, cpu.sp);

    // Return address should be 0x0103
    TEST_ASSERT_EQUAL_HEX8(0x01, cpu.memory[0x1FFF]); // high byte
    TEST_ASSERT_EQUAL_HEX8(0x03, cpu.memory[0x1FFE]); // low byte
}

void test_cz_should_call_when_zero_set(void)
{
    cpu.pc = 0x0200;
    cpu.sp = 0x3000;
    cpu.flags.z = 1;

    // CZ opcode
    cpu.memory[cpu.pc] = 0xCC;

    // Target address = 0x4000
    cpu.memory[cpu.pc + 1] = 0x00;
    cpu.memory[cpu.pc + 2] = 0x40;

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x4000, cpu.pc);
    TEST_ASSERT_EQUAL_HEX16(0x2FFE, cpu.sp);

    // Return address = 0x0203
    TEST_ASSERT_EQUAL_HEX8(0x02, cpu.memory[0x2FFF]);
    TEST_ASSERT_EQUAL_HEX8(0x03, cpu.memory[0x2FFE]);
}

void test_cz_should_not_call_when_zero_clear(void)
{
    cpu.pc = 0x0100;
    cpu.sp = 0x2000;
    cpu.flags.z = 0;

    // CZ opcode
    cpu.memory[cpu.pc] = 0xCC;

    // Dummy target address
    cpu.memory[cpu.pc + 1] = 0xAA;
    cpu.memory[cpu.pc + 2] = 0xBB;

    emulate(&cpu);

    // PC should skip opcode + 2 immediate bytes
    TEST_ASSERT_EQUAL_HEX16(0x0103, cpu.pc);

    // Stack unchanged
    TEST_ASSERT_EQUAL_HEX16(0x2000, cpu.sp);
}

void test_pchl_sets_pc_from_hl(void)
{
    cpu.pc = 0x0100;

    cpu.h = 0x12;
    cpu.l = 0x34;

    // PCHL opcode
    cpu.memory[cpu.pc] = 0xE9;

    emulate(&cpu);

    TEST_ASSERT_EQUAL_HEX16(0x1234, cpu.pc);
}

void test_rst_0(void)
{
    cpu.pc = 0x0200;
    cpu.sp = 0x3000;

    // RST 0 opcode
    cpu.memory[cpu.pc] = 0xC7;

    emulate(&cpu);

    // PC should jump to 0x0000
    TEST_ASSERT_EQUAL_HEX16(0x0000, cpu.pc);

    // SP should decrease by 2
    TEST_ASSERT_EQUAL_HEX16(0x2FFE, cpu.sp);

    // Return address = 0x0201
    TEST_ASSERT_EQUAL_HEX8(0x02, cpu.memory[0x2FFF]);
    TEST_ASSERT_EQUAL_HEX8(0x01, cpu.memory[0x2FFE]);
}

void test_rst_7(void)
{
    cpu.pc = 0x1234;
    cpu.sp = 0x4000;

    // RST 7 opcode
    cpu.memory[cpu.pc] = 0xFF;

    emulate(&cpu);

    // PC should jump to 0x0038
    TEST_ASSERT_EQUAL_HEX16(0x0038, cpu.pc);

    // SP should decrease by 2
    TEST_ASSERT_EQUAL_HEX16(0x3FFE, cpu.sp);

    // Return address = 0x1235
    TEST_ASSERT_EQUAL_HEX8(0x12, cpu.memory[0x3FFF]);
    TEST_ASSERT_EQUAL_HEX8(0x35, cpu.memory[0x3FFE]);
}


// Starts unity and runs the tests
int main(void)
{
    UNITY_BEGIN();
    
    RUN_TEST(test_ret_unconditional);
    RUN_TEST(test_rz_should_return_when_zero_set);
    RUN_TEST(test_rz_should_not_return_when_zero_clear);

    RUN_TEST(test_jmp_unconditional);
    RUN_TEST(test_jz_should_jump_when_zero_set);
    RUN_TEST(test_jz_should_not_jump_when_zero_clear);

    RUN_TEST(test_call_unconditional);
    RUN_TEST(test_cz_should_call_when_zero_set);
    RUN_TEST(test_cz_should_not_call_when_zero_clear);

    RUN_TEST(test_pchl_sets_pc_from_hl);

    RUN_TEST(test_rst_0);
    RUN_TEST(test_rst_7);

    return UNITY_END();
}

// NOLINTEND(readability-function-size, readability-magic-numbers)