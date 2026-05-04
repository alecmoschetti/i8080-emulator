#include "types.h"
#include "cpu.h"
#include "mem.h"
#include "transfer.h"
#include "unity.h"

#include <stdlib.h>
#include <string.h>

#ifndef TRANS_H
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

void test_mov_bc(void)
{
    uint8_t val_to_move = 0x66;
    cpu.c = val_to_move;
    TEST_ASSERT_NOT_EQUAL_HEX8(val_to_move, cpu.b);

    cpu.memory[0] = MOVBC;
    cpu.pc = 0x0001;
    op_mov(&cpu);

    TEST_ASSERT_EQUAL_HEX8(val_to_move, cpu.b);
    TEST_ASSERT_EQUAL_HEX16(0x0001, cpu.pc); // No change to PC
}

void test_mov_eb(void)
{
    uint8_t val_to_move = 0xFA;
    cpu.b = val_to_move;
    TEST_ASSERT_NOT_EQUAL_HEX8(val_to_move, cpu.e);

    cpu.memory[0] = MOVEB;
    cpu.pc = 0x0001;
    op_mov(&cpu);

    TEST_ASSERT_EQUAL_HEX8(val_to_move, cpu.e);
    TEST_ASSERT_EQUAL_HEX16(0x0001, cpu.pc); // No change to PC
}

void test_mov_mc(void)
{
    uint8_t val_to_move = 0x55;
    cpu.c = val_to_move;
    // HL -> RAM 0x2000
    cpu.h = 0x20;
    cpu.l = 0x00;
    TEST_ASSERT_NOT_EQUAL_HEX8(val_to_move, get_pseudoreg_m_val(&cpu));

    cpu.memory[0] = MOVMC;
    cpu.pc = 0x0001;
    op_mov(&cpu);

    TEST_ASSERT_EQUAL_HEX8(val_to_move, get_pseudoreg_m_val(&cpu));
    TEST_ASSERT_EQUAL_HEX16(0x0001, cpu.pc); // No change to PC
}

void test_mov_dm(void)
{
    uint8_t val_to_move = 0x66;
    // HL -> RAM 0x2000
    cpu.h = 0x20;
    cpu.l = 0x00;

    set_pseudoreg_m_val(&cpu, val_to_move);
    TEST_ASSERT_EQUAL_HEX8(val_to_move, get_pseudoreg_m_val(&cpu));

    cpu.memory[0] = MOVDM;
    cpu.pc = 0x0001;
    op_mov(&cpu);

    TEST_ASSERT_EQUAL_HEX8(val_to_move, cpu.d);
    TEST_ASSERT_EQUAL_HEX16(0x0001, cpu.pc); // No change to PC
}

void test_mov_no_flag_mod(void)
{
    // set flag-bits
    cpu.flags.s = 1;
    cpu.flags.z = 1;
    cpu.flags.ac = 1;
    cpu.flags.p = 1;
    cpu.flags.c = 1;

    uint8_t val_to_move = 0xBC;
    cpu.l = val_to_move;
    TEST_ASSERT_NOT_EQUAL_HEX8(val_to_move, cpu.h);

    cpu.memory[0] = MOVHL;
    cpu.pc = 0x0001;
    op_mov(&cpu);

    TEST_ASSERT_EQUAL_HEX8(val_to_move, cpu.h);
    TEST_ASSERT(cpu.flags.s && cpu.flags.z && cpu.flags.ac && cpu.flags.p &&
                cpu.flags.c);
    TEST_ASSERT_EQUAL_HEX16(0x0001, cpu.pc); // No change to PC
}

void test_mvi_b(void)
{
    cpu.memory[0] = MVIB;
    uint8_t imm = 0xAB;
    cpu.memory[1] = imm;
    cpu.pc = 0x0001;

    op_mvi(&cpu);

    TEST_ASSERT_EQUAL_HEX8(imm, cpu.b);
    TEST_ASSERT_EQUAL_HEX16(0x0002, cpu.pc); // Advances PC by 1
}

void test_mvi_a(void)
{
    cpu.memory[0] = MVIA;
    uint8_t imm = 0xBB;
    cpu.memory[1] = imm;
    cpu.pc = 0x0001;

    op_mvi(&cpu);

    TEST_ASSERT_EQUAL_HEX8(imm, cpu.a);
    TEST_ASSERT_EQUAL(0x0002, cpu.pc); // Advances PC by 1
}

void test_mvi_m(void)
{
    // HL = 0x2000 START OF RAM
    cpu.h = 0x20;
    cpu.l = 0x00;

    cpu.memory[0] = MVIM;
    uint8_t imm = 0xBC;
    cpu.memory[1] = imm;
    cpu.pc = 0x0001;

    op_mvi(&cpu);

    TEST_ASSERT_EQUAL_HEX8(imm, mem_read(&cpu, RAM_START));
    TEST_ASSERT_EQUAL_HEX16(0x0002, cpu.pc); // Advances PC by 1
}

void test_lxi_b(void)
{
    uint8_t higher = 0xCA;
    uint8_t lower = 0xFE;
    uint16_t expected = ((uint16_t)higher << SHIFT_BYTE) | lower;

    cpu.memory[0] = LXIB;
    cpu.memory[1] = lower;
    cpu.memory[2] = higher;
    cpu.pc = 0x0001;

    TEST_ASSERT_NOT_EQUAL_HEX16(expected, get_bc(&cpu));

    op_lxi(&cpu);

    TEST_ASSERT_EQUAL_HEX8(lower, cpu.c);
    TEST_ASSERT_EQUAL_HEX8(higher, cpu.b);
    TEST_ASSERT_EQUAL_HEX16(expected, get_bc(&cpu));
    TEST_ASSERT_EQUAL_HEX16(0x0003, cpu.pc); // Advances PC by 2
}

void test_lxi_sp(void)
{
    uint8_t higher = 0xD0;
    uint8_t lower = 0x0D;
    uint16_t result = ((uint16_t)higher << SHIFT_BYTE) | lower;

    cpu.memory[0] = LXISP;
    cpu.memory[1] = lower;
    cpu.memory[2] = higher;
    cpu.pc = 0x0001;

    TEST_ASSERT_NOT_EQUAL_HEX16(result, cpu.sp);

    op_lxi(&cpu);

    TEST_ASSERT_EQUAL_HEX16(result, cpu.sp);
    TEST_ASSERT_EQUAL_HEX16(0x0003, cpu.pc); // Advances PC by 2
}

void test_ldax_b(void)
{
    uint8_t higher = 0x24;
    uint8_t lower = 0x00;
    uint8_t result = 0xFF;

    cpu.memory[0] = LDAXB;
    mem_write(&cpu, VRAM_START, result);
    cpu.b = higher;
    cpu.c = lower;
    cpu.pc = 0x0001;

    TEST_ASSERT_NOT_EQUAL_HEX8(result, cpu.a);

    op_ldax(&cpu);

    TEST_ASSERT_EQUAL_HEX8(result, cpu.a);
    TEST_ASSERT_EQUAL_HEX16(0x0001, cpu.pc); // Unchanged PC
}

void test_ldax_d(void)
{
    uint8_t higher = 0x24;
    uint8_t lower = 0x00;
    uint8_t expected = 0xFF;

    cpu.memory[0] = LDAXD;
    mem_write(&cpu, VRAM_START, expected);
    cpu.d = higher;
    cpu.e = lower;
    cpu.pc = 0x0001;

    TEST_ASSERT_NOT_EQUAL_HEX8(expected, cpu.a);

    op_ldax(&cpu);

    TEST_ASSERT_EQUAL_HEX8(expected, cpu.a);
    TEST_ASSERT_EQUAL_HEX16(0x0001, cpu.pc); // Unchanged PC
}

void test_stax_b(void)
{
    uint8_t higher = 0x24;
    uint8_t lower = 0x00;
    uint8_t expected = 0xFF;

    cpu.memory[0] = STAXB;
    cpu.a = expected;
    cpu.b = higher;
    cpu.c = lower;
    cpu.pc = 0x0001;

    TEST_ASSERT_NOT_EQUAL_HEX8(expected, mem_read(&cpu, VRAM_START));

    op_stax(&cpu);

    TEST_ASSERT_EQUAL_HEX8(expected, mem_read(&cpu, VRAM_START));
    TEST_ASSERT_EQUAL_HEX16(0x0001, cpu.pc); // Unchanged PC
}

void test_stax_d(void)
{
    uint8_t higher = 0x24;
    uint8_t lower = 0x00;
    uint8_t result = 0xFF;

    cpu.memory[0] = STAXD;
    cpu.a = result;
    cpu.d = higher;
    cpu.e = lower;
    cpu.pc = 0x0001;

    TEST_ASSERT_NOT_EQUAL_HEX8(result, mem_read(&cpu, VRAM_START));

    op_stax(&cpu);

    TEST_ASSERT_EQUAL_HEX8(result, mem_read(&cpu, VRAM_START));
    TEST_ASSERT_EQUAL_HEX16(0x0001, cpu.pc); // Unchanged PC
}

void test_sta(void)
{
    uint8_t higher = 0x20;
    uint8_t lower = 0x00;
    uint8_t expected = 0xFF;

    cpu.memory[0] = STA;
    cpu.memory[1] = lower;
    cpu.memory[2] = higher;
    cpu.a = expected;
    cpu.pc = 0x0001;

    TEST_ASSERT_NOT_EQUAL_HEX8(expected, mem_read(&cpu, RAM_START));

    op_sta(&cpu);

    TEST_ASSERT_EQUAL_HEX8(expected, mem_read(&cpu, RAM_START));
    TEST_ASSERT_EQUAL_HEX16(0x0003, cpu.pc); // Advances PC by 2
}

void test_lda(void)
{
    uint8_t higher = 0x20;
    uint8_t lower = 0x00;
    uint8_t expected = 0xCC;

    cpu.memory[0] = LDA;
    cpu.memory[1] = lower;
    cpu.memory[2] = higher;
    cpu.memory[RAM_START] = expected;
    cpu.pc = 0x0001;

    TEST_ASSERT_NOT_EQUAL_HEX8(expected, cpu.a);

    op_lda(&cpu);

    TEST_ASSERT_EQUAL_HEX8(expected, cpu.a);
    TEST_ASSERT_EQUAL_HEX16(0x0003, cpu.pc); // Advances PC by 2
}

void test_shld(void)
{
    uint8_t expected_lower = 0xDE;
    uint8_t expected_higher = 0xBC;

    // Address passed as arguments following opcode
    // RAM_START in this test
    cpu.memory[1] = 0x00; // Lower
    cpu.memory[2] = 0x20; // Higher

    cpu.pc = 0x0001;
    cpu.h = expected_higher;
    cpu.l = expected_lower;

    TEST_ASSERT_NOT_EQUAL_HEX8(expected_lower, mem_read(&cpu, RAM_START));
    TEST_ASSERT_NOT_EQUAL_HEX8(expected_higher, mem_read(&cpu, RAM_START + 1));

    op_shld(&cpu);

    TEST_ASSERT_EQUAL_HEX8(expected_lower, mem_read(&cpu, RAM_START));
    TEST_ASSERT_EQUAL_HEX8(expected_higher, mem_read(&cpu, RAM_START + 1));
    TEST_ASSERT_EQUAL_HEX16(0x0003, cpu.pc); // Advances PC by 2
}

void test_lhld(void)
{
    uint8_t expected_l = 0xAB;
    uint8_t expected_h = 0xBC;

    // Address passed as arguments following opcode
    // RAM_END in this test
    cpu.memory[1] = 0xFF; // Lower
    cpu.memory[2] = 0x23; // Higher
    mem_write(&cpu, RAM_END, expected_l);
    mem_write(&cpu, VRAM_START, expected_h);

    cpu.pc = 0x0001;

    TEST_ASSERT_NOT_EQUAL_HEX8(expected_h, cpu.h);
    TEST_ASSERT_NOT_EQUAL_HEX8(expected_l, cpu.l);

    op_lhld(&cpu);

    TEST_ASSERT_EQUAL_HEX8(expected_h, cpu.h);
    TEST_ASSERT_EQUAL_HEX8(expected_l, cpu.l);
    TEST_ASSERT_EQUAL_HEX16(0x0003, cpu.pc); // Advances PC by 2
}

void test_xchg(void)
{
    cpu.l = 0x11;
    cpu.h = 0x22;

    cpu.e = 0x33;
    cpu.d = 0x44;

    uint16_t cur_de = 0x4433;
    uint16_t cur_hl = 0x2211;

    uint16_t expected_de = cur_hl;
    uint16_t expected_hl = cur_de;

    TEST_ASSERT_NOT_EQUAL_HEX16(expected_de, get_de(&cpu));
    TEST_ASSERT_NOT_EQUAL_HEX16(expected_hl, get_hl(&cpu));

    op_xchg(&cpu);

    TEST_ASSERT_EQUAL_HEX16(expected_de, get_de(&cpu));
    TEST_ASSERT_EQUAL_HEX16(expected_hl, get_hl(&cpu));
    TEST_ASSERT_EQUAL_HEX16(0x0000, cpu.pc); // No change to PC
}

// NOLINTEND(readability-magic-numbers)
// End unit test functions ////////////////////////////////////////////////////

int main(void)
{
    UNITY_BEGIN();

    // MOV TESTS //////////////////////////////////////////////////////////////
    RUN_TEST(test_mov_bc);
    RUN_TEST(test_mov_eb);
    RUN_TEST(test_mov_mc);
    RUN_TEST(test_mov_dm);
    RUN_TEST(test_mov_no_flag_mod);

    // MVI TESTS //////////////////////////////////////////////////////////////
    RUN_TEST(test_mvi_b);
    RUN_TEST(test_mvi_a);
    RUN_TEST(test_mvi_m);

    // LXI TESTS //////////////////////////////////////////////////////////////
    RUN_TEST(test_lxi_b);
    RUN_TEST(test_lxi_sp);

    // LDAX TESTS /////////////////////////////////////////////////////////////
    RUN_TEST(test_ldax_b);
    RUN_TEST(test_ldax_d);

    // STAX TESTS /////////////////////////////////////////////////////////////
    RUN_TEST(test_stax_b);
    RUN_TEST(test_stax_d);

    // STA TESTS //////////////////////////////////////////////////////////////
    RUN_TEST(test_sta);

    // LDA TESTS //////////////////////////////////////////////////////////////
    RUN_TEST(test_lda);

    // SHLD TESTS /////////////////////////////////////////////////////////////
    RUN_TEST(test_shld);

    // LHLD TESTS /////////////////////////////////////////////////////////////
    RUN_TEST(test_lhld);

    // XCHG TESTS /////////////////////////////////////////////////////////////
    RUN_TEST(test_xchg);

    return UNITY_END();
}
