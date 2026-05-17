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

static struct CPUState cpu;
static struct Hardware hardware;

// Set up, tear down, and helper functions for staging ////////////////////////
// NOLINTBEGIN(readability-magic-numbers)

void setUp()
{
    // set the cpu fields to zero
    memset(&cpu, 0, sizeof(cpu));
    cpu.memory = (uint8_t *)malloc(TOTAL_MEM);
    // allocates memory for cpu and zero's the state.
    memset(cpu.memory, 0, TOTAL_MEM);
    // Connects CPU to a hardware
    cpu.hardware = &hardware;
    // Initialize the input output tables
    build_io_tables(&cpu);
}

void tearDown()
{
    // Free the previous memory so we start with a fresh state on next setUp()
    free(cpu.memory);
}

// End set up, tear down, and helper functions ////////////////////////////////

// Unit test functions below here /////////////////////////////////////////////
void test_out()
{
    mem_write(&cpu, RAM_END, OUT);
    // Testing with port operand 255
    mem_write(&cpu, RAM_END + 1, 0xFF);
    cpu.pc = RAM_END;
    cpu.a = 0x55;

    emulate(&cpu);

    // Should put the value from register A into the port
    TEST_ASSERT_EQUAL_HEX(cpu.hardware->test_val, 0x55);
}

void test_in()
{
    mem_write(&cpu, RAM_END, IN);
    // Testing with port operand 255
    mem_write(&cpu, RAM_END + 1, 0xFF);
    cpu.pc = RAM_END;
    cpu.a = 0;

    emulate(&cpu);

    // Should store the port number in register A
    TEST_ASSERT_EQUAL_HEX(cpu.a, 0x55);
}

void test_ei(void)
{
    mem_write(&cpu, RAM_END, EI);
    cpu.pc = RAM_END;

    TEST_ASSERT_FALSE(cpu.enable_interrupt);

    emulate(&cpu);

    TEST_ASSERT(cpu.enable_interrupt);
    TEST_ASSERT_EQUAL_HEX16(RAM_END + 1, cpu.pc);
}

void test_ei_unchanged(void)
{
    mem_write(&cpu, RAM_START, EI);
    mem_write(&cpu, RAM_START + 1, EI);
    cpu.pc = RAM_START;

    emulate(&cpu);

    TEST_ASSERT_EQUAL(1, cpu.enable_interrupt);

    // Calling EI again when enable_interrupts is already set
    // doesn't clear the flag.
    emulate(&cpu);
    TEST_ASSERT_EQUAL(1, cpu.enable_interrupt);
}

void test_ei_no_side_effects(void)
{
    mem_write(&cpu, RAM_START, EI);
    cpu.pc = RAM_START;

    struct CPUState expected = cpu;
    expected.enable_interrupt = 1;
    expected.pc += 1;

    emulate(&cpu);

    TEST_ASSERT_EQUAL(expected.enable_interrupt, cpu.enable_interrupt);
    // Nothing else has been changed
    TEST_ASSERT_EQUAL_MEMORY(&expected, &cpu, sizeof(struct CPUState));
}

void test_di(void)
{
    mem_write(&cpu, RAM_END - 1, DI);
    cpu.pc = RAM_END - 1;
    cpu.enable_interrupt = 1;

    TEST_ASSERT(cpu.enable_interrupt);

    emulate(&cpu);

    TEST_ASSERT_FALSE(cpu.enable_interrupt);
    TEST_ASSERT_EQUAL_HEX16(RAM_END, cpu.pc);
}

void test_di_unchanged(void)
{
    mem_write(&cpu, RAM_END - 1, DI);
    mem_write(&cpu, RAM_END, DI);
    cpu.pc = RAM_END - 1;

    emulate(&cpu);

    TEST_ASSERT_EQUAL(0, cpu.enable_interrupt);

    // Calling EI again when enable_interrupts is already cleared
    // doesn't set the flag.
    emulate(&cpu);
    TEST_ASSERT_EQUAL(0, cpu.enable_interrupt);
}

void test_di_no_side_effects(void)
{
    mem_write(&cpu, RAM_END, DI);
    cpu.pc = RAM_END;

    struct CPUState expected = cpu;
    expected.pc += 1;

    cpu.enable_interrupt = 1; // Interrupts are enabled!

    emulate(&cpu);

    TEST_ASSERT_EQUAL(expected.enable_interrupt, cpu.enable_interrupt);
    // Nothing else has been changed
    TEST_ASSERT_EQUAL_MEMORY(&expected, &cpu, sizeof(struct CPUState));
}

// NOLINTEND(readability-magic-numbers)
// End unit test functions ////////////////////////////////////////////////////

int main(void)
{
    UNITY_BEGIN();
    // OUT TESTS ///////////////////////////////////////////////////////////////
    RUN_TEST(test_out);

    // IN TESTS ///////////////////////////////////////////////////////////////
    RUN_TEST(test_in);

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
