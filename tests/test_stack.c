#include "types.h"
// #include "cpu.h"
#include "mem.h"
#include "stack.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

#ifndef STACK_H
#error "ERROR! transfer.h was not included!"
#endif

static struct CPUState cpu;

// Set up, tear down, and helper functions for staging ////////////////////////
// NOLINTBEGIN(readability-magic-numbers)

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

// This test is based off an example from the 8080 programmer manual page 23
void test_push_d(void)
{
    cpu.d = 0x8F;
    cpu.e = 0x9D;
    cpu.sp = 0x3A2C;
    cpu.memory[0x0000] = PUSHD;
    cpu.pc = 0x01;

    uint16_t expected_sp = cpu.sp - 2;

    op_push(&cpu);

    TEST_ASSERT_EQUAL_HEX8(cpu.d, mem_read(&cpu, cpu.sp + 1));
    TEST_ASSERT_EQUAL_HEX8(cpu.e, mem_read(&cpu, cpu.sp));
    TEST_ASSERT_EQUAL_HEX16(expected_sp, cpu.sp);
}

// This test is also based off an example from the 8080 programmer manual page
// 23
void test_push_psw(void)
{
    cpu.a = 0x1F;
    cpu.sp = 0x3A2C;
    cpu.flags.c = 1;
    cpu.flags.z = 1;
    cpu.flags.p = 1;
    cpu.memory[0x0000] = PUSHPSW;
    cpu.pc = 0x01;

    uint16_t expected_sp = cpu.sp - 2;
    uint8_t expected_flags = 0x47;

    op_push(&cpu);

    TEST_ASSERT_EQUAL_HEX8(cpu.a, mem_read(&cpu, cpu.sp + 1));
    TEST_ASSERT_EQUAL_HEX8(expected_flags, mem_read(&cpu, cpu.sp));
    TEST_ASSERT_EQUAL_HEX16(expected_sp, cpu.sp);
}

void test_pack_psw(void)
{
    cpu.a = 0xCE;
    cpu.sp = 0x25FE;
    cpu.memory[0x0000] = PUSHPSW;
    cpu.pc = 0x01;

    uint8_t expected_flags = 0x02; // Empty flags plus 1 reserved bit at bit 1

    op_push(&cpu);

    TEST_ASSERT_EQUAL_HEX8(expected_flags, mem_read(&cpu, cpu.sp));
}

void test_pop_h(void)
{
    uint16_t cur_sp = RAM_START + 32;
    uint8_t expected_l = 0x3D;
    uint8_t expected_h = 0x93;
    cpu.sp = cur_sp;
    mem_write(&cpu, cpu.sp, expected_l);
    mem_write(&cpu, cpu.sp + 1, expected_h);
    cpu.memory[0x0000] = POPH;
    cpu.pc = 0x01;

    op_pop(&cpu);

    TEST_ASSERT_EQUAL_HEX8(expected_l, cpu.l);
    TEST_ASSERT_EQUAL_HEX8(expected_h, cpu.h);
    TEST_ASSERT_EQUAL_HEX16(cur_sp + 2, cpu.sp);
}

void test_pop_psw(void)
{
    uint16_t cur_sp = RAM_START + 64;

    // PSW = 1100 0011
    // 		sign = 1
    // 		zero = 1
    // 		AC = 0
    // 		parity = 0
    // 		carry = 1
    uint8_t expected_psw = 0xC3;
    uint8_t expected_a = 0xFF;
    cpu.sp = cur_sp;
    mem_write(&cpu, cpu.sp, expected_psw);
    mem_write(&cpu, cpu.sp + 1, expected_a);
    cpu.memory[0x0000] = POPPSW;
    cpu.pc = 0x01;

    op_pop(&cpu);

    TEST_ASSERT_EQUAL_HEX8(expected_a, cpu.a);

    TEST_ASSERT_EQUAL(1, cpu.flags.s);
    TEST_ASSERT_EQUAL(1, cpu.flags.z);
    TEST_ASSERT_EQUAL(0, cpu.flags.ac);
    TEST_ASSERT_EQUAL(0, cpu.flags.p);
    TEST_ASSERT_EQUAL(1, cpu.flags.c);

    TEST_ASSERT_EQUAL_HEX16(cur_sp + 2, cpu.sp);
}

void test_xthl(void)
{
    uint8_t mem_low = 0xF0;
    uint8_t mem_high = 0x0D;

    uint8_t initial_l = 0x3C;
    uint8_t initial_h = 0x0B;

    uint16_t expected_sp = RAM_START + 256;

    cpu.l = initial_l;
    cpu.h = initial_h;
    cpu.sp = expected_sp;

    mem_write(&cpu, cpu.sp, mem_low);
    mem_write(&cpu, cpu.sp + 1, mem_high);

    op_xthl(&cpu);

    TEST_ASSERT_EQUAL_HEX8(mem_high, cpu.h);
    TEST_ASSERT_EQUAL_HEX8(mem_low, cpu.l);
    TEST_ASSERT_EQUAL_HEX8(initial_h, mem_read(&cpu, cpu.sp + 1));
    TEST_ASSERT_EQUAL_HEX8(initial_l, mem_read(&cpu, cpu.sp));
    TEST_ASSERT_EQUAL_HEX16(expected_sp, cpu.sp); // SP left unchanged
}

void test_sphl(void)
{
    uint8_t initial_h = 0xD0;
    uint8_t initial_l = 0x0F;
    uint16_t expected_sp = ((uint16_t)initial_h << 8) | (uint16_t)initial_l;

    cpu.h = initial_h;
    cpu.l = initial_l;

    op_sphl(&cpu);

    TEST_ASSERT_EQUAL_HEX16(expected_sp, cpu.sp);
    // h and l are unchanged
    TEST_ASSERT_EQUAL_HEX8(initial_h, cpu.h);
    TEST_ASSERT_EQUAL_HEX8(initial_l, cpu.l);
}

// NOLINTEND(readability-magic-numbers)
// End unit test functions ////////////////////////////////////////////////////

int main(void)
{
    UNITY_BEGIN();

    // PUSH TESTS /////////////////////////////////////////////////////////////
    RUN_TEST(test_push_d);
    RUN_TEST(test_push_psw);
    RUN_TEST(test_pack_psw);

    // POP TESTS //////////////////////////////////////////////////////////////
    RUN_TEST(test_pop_h);
    RUN_TEST(test_pop_psw);

    // XTHL TESTS /////////////////////////////////////////////////////////////
    RUN_TEST(test_xthl);

    // SPHL TESTS /////////////////////////////////////////////////////////////
    RUN_TEST(test_sphl);

    return UNITY_END();
}
