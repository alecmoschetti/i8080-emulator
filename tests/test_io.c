#include "types.h"
#include "cpu.h"
#include "hardware.h"
#include "mem.h"
#include "io.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

#ifndef IO_H
#error "ERROR! io.h was not included!"
#endif

static struct Cabinet cab;

// Set up, tear down, and helper functions for staging ////////////////////////
// NOLINTBEGIN(readability-magic-numbers)

void setUp()
{
    // set the cabinet fields to zero
    memset(&cab, 0, sizeof(cab));
    cab.cpu.memory = (uint8_t *)malloc(TOTAL_MEM);
    // allocates memory for cpu and zero's the state.
    memset(cab.cpu.memory, 0, TOTAL_MEM);
    // Connects CPU and hardware to cabinet
    wire_cabinet(&cab);
}

void tearDown()
{
    // Free the previous memory so we start with a fresh state on next setUp()
    free(cab.cpu.memory);
}

// End set up, tear down, and helper functions ////////////////////////////////

// Unit test functions below here /////////////////////////////////////////////
void test_out()
{
    mem_write(&cab.cpu, RAM_END, OUT);
    // Testing with port operand 255
    mem_write(&cab.cpu, RAM_END + 1, 0xFF);
    cab.cpu.pc = RAM_END;
    cab.cpu.a = 0x55;

    emulate(&cab.cpu);

    // Should put the value from register A into the port
    TEST_ASSERT_EQUAL_HEX(cab.hardware.test_val, 0x55);
}

void test_in()
{
    mem_write(&cab.cpu, RAM_END, IN);
    // Testing with port operand 255
    mem_write(&cab.cpu, RAM_END + 1, 0xFF);
    cab.cpu.pc = RAM_END;
    cab.cpu.a = 0;
    cab.hardware.test_val = 0x55;

    emulate(&cab.cpu);

    // Should store the value at port in register A
    TEST_ASSERT_EQUAL_HEX(cab.cpu.a, 0x55);
}

void test_read_port1_left()
{
    mem_write(&cab.cpu, RAM_START, IN);
    // Testing with input port 1
    mem_write(&cab.cpu, RAM_START + 1, 0x01);
    cab.cpu.pc = RAM_START;
    cab.hardware.inp1 |= P1_1P_LEFT;

    emulate(&cab.cpu);

    uint8_t expected = P1_1P_LEFT | P1_BIT3;

    TEST_ASSERT_EQUAL_HEX(expected, cab.cpu.a);
}

void test_read_port1_right()
{
    mem_write(&cab.cpu, RAM_START, IN);
    // Testing with input port 1
    mem_write(&cab.cpu, RAM_START + 1, 0x01);
    cab.cpu.pc = RAM_START;
    cab.hardware.inp1 |= P1_1P_RIGHT;

    emulate(&cab.cpu);

    uint8_t expected = P1_1P_RIGHT | P1_BIT3;

    TEST_ASSERT_EQUAL_HEX(expected, cab.cpu.a);
}

void test_read_port1_shoot()
{
    mem_write(&cab.cpu, RAM_START, IN);
    // Testing with input port 1
    mem_write(&cab.cpu, RAM_START + 1, 0x01);
    cab.cpu.pc = RAM_START;
    cab.hardware.inp1 |= P1_1P_SHOOT;

    emulate(&cab.cpu);

    uint8_t expected = P1_1P_SHOOT | P1_BIT3;

    TEST_ASSERT_EQUAL_HEX(expected, cab.cpu.a);
}

void test_read_port1_coin()
{
    mem_write(&cab.cpu, RAM_START, IN);
    // Testing with input port 1
    mem_write(&cab.cpu, RAM_START + 1, 0x01);
    cab.cpu.pc = RAM_START;
    cab.hardware.inp1 |= P1_CREDIT;

    emulate(&cab.cpu);

    uint8_t expected = P1_CREDIT | P1_BIT3;

    TEST_ASSERT_EQUAL_HEX(expected, cab.cpu.a);
}

void test_read_port1_start()
{
    mem_write(&cab.cpu, RAM_START, IN);
    // Testing with input port 1
    mem_write(&cab.cpu, RAM_START + 1, 0x01);
    cab.cpu.pc = RAM_START;
    cab.hardware.inp1 |= P1_1P_START;

    emulate(&cab.cpu);

    uint8_t expected = P1_1P_START | P1_BIT3;

    TEST_ASSERT_EQUAL_HEX(expected, cab.cpu.a);
}

// CPU INSTRUCTION SET UNIT TESTS /////////////////////////////////////////////
void test_ei(void)
{
    mem_write(&cab.cpu, RAM_END, EI);
    cab.cpu.pc = RAM_END;

    TEST_ASSERT_FALSE(cab.cpu.enable_interrupt);

    emulate(&cab.cpu);

    TEST_ASSERT(cab.cpu.enable_interrupt);
    TEST_ASSERT_EQUAL_HEX16(RAM_END + 1, cab.cpu.pc);
}

void test_ei_unchanged(void)
{
    mem_write(&cab.cpu, RAM_START, EI);
    mem_write(&cab.cpu, RAM_START + 1, EI);
    cab.cpu.pc = RAM_START;

    emulate(&cab.cpu);

    TEST_ASSERT_EQUAL(1, cab.cpu.enable_interrupt);

    // Calling EI again when enable_interrupts is already set
    // doesn't clear the flag.
    emulate(&cab.cpu);
    TEST_ASSERT_EQUAL(1, cab.cpu.enable_interrupt);
}

void test_ei_no_side_effects(void)
{
    mem_write(&cab.cpu, RAM_START, EI);
    cab.cpu.pc = RAM_START;

    struct CPUState expected = cab.cpu;
    expected.enable_interrupt = 1;
    expected.pc += 1;

    emulate(&cab.cpu);

    TEST_ASSERT_EQUAL(expected.enable_interrupt, cab.cpu.enable_interrupt);
    // Nothing else has been changed
    TEST_ASSERT_EQUAL_MEMORY(&expected, &cab.cpu, sizeof(struct CPUState));
}

void test_di(void)
{
    mem_write(&cab.cpu, RAM_END - 1, DI);
    cab.cpu.pc = RAM_END - 1;
    cab.cpu.enable_interrupt = 1;

    TEST_ASSERT(cab.cpu.enable_interrupt);

    emulate(&cab.cpu);

    TEST_ASSERT_FALSE(cab.cpu.enable_interrupt);
    TEST_ASSERT_EQUAL_HEX16(RAM_END, cab.cpu.pc);
}

void test_di_unchanged(void)
{
    mem_write(&cab.cpu, RAM_END - 1, DI);
    mem_write(&cab.cpu, RAM_END, DI);
    cab.cpu.pc = RAM_END - 1;

    emulate(&cab.cpu);

    TEST_ASSERT_EQUAL(0, cab.cpu.enable_interrupt);

    // Calling EI again when enable_interrupts is already cleared
    // doesn't set the flag.
    emulate(&cab.cpu);
    TEST_ASSERT_EQUAL(0, cab.cpu.enable_interrupt);
}

void test_di_no_side_effects(void)
{
    mem_write(&cab.cpu, RAM_END, DI);
    cab.cpu.pc = RAM_END;

    struct CPUState expected = cab.cpu;
    expected.pc += 1;

    cab.cpu.enable_interrupt = 1; // Interrupts are enabled!

    emulate(&cab.cpu);

    TEST_ASSERT_EQUAL(expected.enable_interrupt, cab.cpu.enable_interrupt);
    // Nothing else has been changed
    TEST_ASSERT_EQUAL_MEMORY(&expected, &cab.cpu, sizeof(struct CPUState));
}

// NOLINTEND(readability-magic-numbers)
// End unit test functions ////////////////////////////////////////////////////

int main(void)
{
    UNITY_BEGIN();

    // OUT TESTS /////////////////////////////////////////////////////////
    RUN_TEST(test_out);

    // IN TESTS ///////////////////////////////////////////////////////////////
    RUN_TEST(test_in);
    RUN_TEST(test_read_port1_left);
    RUN_TEST(test_read_port1_right);
    RUN_TEST(test_read_port1_shoot);
    RUN_TEST(test_read_port1_coin);
    RUN_TEST(test_read_port1_start);

    // EI TESTS ///////////////////////////////////////////////////////////////
    RUN_TEST(test_ei);
    RUN_TEST(test_ei_unchanged);
    RUN_TEST(test_ei_no_side_effects);

    // DI TESTS ///////////////////////////////////////////////////////////////
    RUN_TEST(test_di);
    RUN_TEST(test_di_unchanged);
    RUN_TEST(test_di_no_side_effects);

    return UNITY_END();
}
