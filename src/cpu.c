#include "clock.h"
#include "cpu.h"
#include "hardware.h"
#include "mem.h"

// Include instruction group implementations
#include "arithmetic.h"
#include "transfer.h"
#include "logic.h"
#include "control.h"
#include "stack.h"
#include "io.h"
#include "branch.h"

#include <stdio.h>

#define OPCODE_COUNT 256

#ifdef CPUDIAG

#include <string.h>

static bool is_cpudiag_passed = false;

bool get_is_cpudiag_passed(void)
{
    return is_cpudiag_passed;
}
#endif

// clang-format off
static const uint8_t opcode_cycles[OPCODE_COUNT] = {
	/*			0,	1,	2,	3,	4,	5,	6,	7,	8,	9,	A,	B,	C,	D,	E,	F */
	/* 0x0 */	4, 10,  7,  5,  5,  5,  7,  4,  4, 10,  7,  5,  5,  5, 	7, 	4,
	/* 0x1 */	4, 10,  7,  5,  5,  5,  7,  4,  4, 10,  7,  5,  5,  5,  7,  4,
	/* 0x2 */	4, 10,  16, 5,  5,  5,  7,  4,  4, 10,  16, 5,  5,  5,  7,  4,
	/* 0x3 */	4, 10,	13, 5, 10, 10, 10,  4,  4, 10,  13, 5,  5,  5,  7,  4,
	/* 0x4 */	5,  5,   5, 5,  5,  5,  7,  5,  5,  5,   5, 5,  5,  5,  7,  5,
	/* 0x5 */	5,	5,	 5, 5,  5,  5,  7,  5,  5,  5,   5, 5,  5,  5,  7,  5,
	/* 0x6 */	5,	5,	 5, 5,  5,  5,  7,  5,  5,  5,   5, 5,  5,  5,  7,  5,
	/* 0x7 */	7,	7,	 7, 7,	7,	7,	7,	7,	5,	5,	 5,	5,	5,	5,	7,	5,
	/* 0x8 */	4,	4,	 4,	4,	4,	4,	7,	4,	4,	4,	 4,	4,	4,	4,	7,	4,
	/* 0x9 */	4,	4,	 4,	4,	4,	4,	7,	4,	4,	4,	 4,	4,	4,	4,	7,	4,
	/* 0xA */	4,	4,	 4,	4,	4,	4,	7,	4,	4,	4,	 4,	4,	4,	4,	7,	4,
	/* 0xB */	4,	4,	 4,	4,	4,	4,	7,	4,	4,	4,	 4,	4,	4,	4,	7,	4,
	/* 0xC */	5, 10,	10,10, 11, 11,  7, 11,  5, 10,  10,10, 11, 17,  7, 11,
	/* 0xD */	5, 10,	10,10, 11, 11,  7, 11,  5, 10,  10,10, 11, 17,  7, 11,
	/* 0xE */	5, 10,  10,18, 11, 11,  7, 11,  5,  5,  10, 5, 11, 17,  7, 11,
	/* 0xF */	5, 10,  10, 4, 11, 11,  7, 11,  5,  5,  10, 4, 11, 17,  7, 11,
};

uint8_t get_opcode_cycles(uint8_t opcode)
{
    return opcode_cycles[opcode];
}
// clang-format on

static void build_opcode_table(void);

/* These helper functions for getting register contents
 * assume that the cpu state is not NULL since they are called
 * from within other opcode handlers where presumably we are defensively
 * checking that the cpu state is not NULL.
 */

// This helper function advances the state of PC by 2
uint16_t get_addr_from_operands(struct CPUState *cpu)
{
    uint8_t lower = mem_read(cpu, cpu->pc++);
    uint8_t higher = mem_read(cpu, cpu->pc++);
    return ((uint16_t)higher << SHIFT_BYTE) | lower;
}

uint16_t get_bc(struct CPUState *cpu)
{
    return ((uint16_t)cpu->b << SHIFT_BYTE) | cpu->c;
}

uint16_t get_de(struct CPUState *cpu)
{
    return ((uint16_t)cpu->d << SHIFT_BYTE) | cpu->e;
}

uint16_t get_hl(struct CPUState *cpu)
{
    return ((uint16_t)cpu->h << SHIFT_BYTE) | cpu->l;
}

// Gets the dereferenced value pointed at by pseudo-register M
uint8_t get_pseudoreg_m_val(struct CPUState *cpu)
{
    uint16_t reg_hl = get_hl(cpu);
    return mem_read(cpu, reg_hl);
}

// Sets a value in memory pointed at by register HL.
void set_pseudoreg_m_val(struct CPUState *cpu, uint8_t val)
{
    uint16_t reg_hl = get_hl(cpu);
    mem_write(cpu, reg_hl, val);
}

typedef void (*opcode_router)(struct CPUState *state);
static opcode_router opcode_table[OPCODE_COUNT];

void cpu_init(void)
{
    build_opcode_table();
}

// NOLINTBEGIN(readability-function-size, readability-magic-numbers)
static void build_opcode_table(void)
{
    // NOP Functions
    opcode_table[0x00] = op_nop;
    opcode_table[0x10] = op_nop;
    opcode_table[0x20] = op_nop;
    opcode_table[0x30] = op_nop;
    opcode_table[0x08] = op_nop;
    opcode_table[0x18] = op_nop;
    opcode_table[0x28] = op_nop;
    opcode_table[0x38] = op_nop;
    // LXI Functions
    opcode_table[0x01] = op_lxi;
    opcode_table[0x11] = op_lxi;
    opcode_table[0x21] = op_lxi;
    opcode_table[0x31] = op_lxi;
    // STAX Functions
    opcode_table[0x02] = op_stax;
    opcode_table[0x12] = op_stax;
    // INX Functions
    opcode_table[0x03] = op_inx;
    opcode_table[0x13] = op_inx;
    opcode_table[0x23] = op_inx;
    opcode_table[0x33] = op_inx;
    // INR Functions
    opcode_table[0x04] = op_inr;
    opcode_table[0x14] = op_inr;
    opcode_table[0x24] = op_inr;
    opcode_table[0x34] = op_inr;
    opcode_table[0x0C] = op_inr;
    opcode_table[0x1C] = op_inr;
    opcode_table[0x2C] = op_inr;
    opcode_table[0x3C] = op_inr;
    // DCR Functions
    opcode_table[0x05] = op_dcr;
    opcode_table[0x15] = op_dcr;
    opcode_table[0x25] = op_dcr;
    opcode_table[0x35] = op_dcr;
    opcode_table[0x0D] = op_dcr;
    opcode_table[0x1D] = op_dcr;
    opcode_table[0x2D] = op_dcr;
    opcode_table[0x3D] = op_dcr;
    // MVI Functions
    opcode_table[0x06] = op_mvi;
    opcode_table[0x16] = op_mvi;
    opcode_table[0x26] = op_mvi;
    opcode_table[0x36] = op_mvi;
    opcode_table[0x0E] = op_mvi;
    opcode_table[0x1E] = op_mvi;
    opcode_table[0x2E] = op_mvi;
    opcode_table[0x3E] = op_mvi;
    // DAD Functions
    opcode_table[0x09] = op_dad;
    opcode_table[0x19] = op_dad;
    opcode_table[0x29] = op_dad;
    opcode_table[0x39] = op_dad;
    // LDAX Functions
    opcode_table[0x0A] = op_ldax;
    opcode_table[0x1A] = op_ldax;
    // DCX Functions
    opcode_table[0x0B] = op_dcx;
    opcode_table[0x1B] = op_dcx;
    opcode_table[0x2B] = op_dcx;
    opcode_table[0x3B] = op_dcx;
    // MOV Functions
    for (unsigned i = 0x40; i <= 0x75; i++)
    {
        opcode_table[i] = op_mov;
    }
    // 0x76 is an HLT instruction
    for (unsigned i = 0x77; i <= 0x7F; i++)
    {
        opcode_table[i] = op_mov;
    }
    // ADD Functions
    for (unsigned i = 0x80; i <= 0x87; i++)
    {
        opcode_table[i] = op_add;
    }
    // ADC Functions
    for (unsigned i = 0x88; i <= 0x8F; i++)
    {
        opcode_table[i] = op_adc;
    }
    // SUB Functions
    for (unsigned i = 0x90; i <= 0x97; i++)
    {
        opcode_table[i] = op_sub;
    }
    // SBB Functions
    for (unsigned i = 0x98; i <= 0x9F; i++)
    {
        opcode_table[i] = op_sbb;
    }
    // ANA Functions
    for (unsigned i = 0xA0; i <= 0xA7; i++)
    {
        opcode_table[i] = op_ana;
    }
    // XRA Functions
    for (unsigned i = 0xA8; i <= 0xAF; i++)
    {
        opcode_table[i] = op_xra;
    }
    // ORA Functions
    for (unsigned i = 0xB0; i <= 0xB7; i++)
    {
        opcode_table[i] = op_ora;
    }
    // CMP Functions
    for (unsigned i = 0xB8; i <= 0xBF; i++)
    {
        opcode_table[i] = op_cmp;
    }
    // POP Functions
    opcode_table[0xC1] = op_pop;
    opcode_table[0xD1] = op_pop;
    opcode_table[0xE1] = op_pop;
    opcode_table[0xF1] = op_pop;
    // PUSH Functions
    opcode_table[0xC5] = op_push;
    opcode_table[0xD5] = op_push;
    opcode_table[0xE5] = op_push;
    opcode_table[0xF5] = op_push;
    // RST Functions
    opcode_table[0xC7] = op_rst;
    opcode_table[0xD7] = op_rst;
    opcode_table[0xE7] = op_rst;
    opcode_table[0xF7] = op_rst;
    opcode_table[0xCF] = op_rst;
    opcode_table[0xDF] = op_rst;
    opcode_table[0xEF] = op_rst;
    opcode_table[0xFF] = op_rst;
    // CALL Functions
    opcode_table[0xCD] = op_call;
    opcode_table[0xDD] = op_call;
    opcode_table[0xED] = op_call;
    opcode_table[0xFD] = op_call;
    opcode_table[0xC4] = op_call;
    opcode_table[0xCC] = op_call;
    opcode_table[0xD4] = op_call;
    opcode_table[0xE4] = op_call;
    opcode_table[0xF4] = op_call;
    opcode_table[0xDC] = op_call;
    opcode_table[0xEC] = op_call;
    opcode_table[0xFC] = op_call;
    // Immedidate Arithmitic and Logic Functions
    opcode_table[0xC6] = op_adi;
    opcode_table[0xD6] = op_sui;
    opcode_table[0xE6] = op_ani;
    opcode_table[0xF6] = op_ori;
    opcode_table[0xCE] = op_aci;
    opcode_table[0xDE] = op_sbi;
    opcode_table[0xEE] = op_xri;
    opcode_table[0xFE] = op_cpi;
    // Jump Functions
    opcode_table[0xC2] = op_jump;
    opcode_table[0xD2] = op_jump;
    opcode_table[0xE2] = op_jump;
    opcode_table[0xF2] = op_jump;
    opcode_table[0xC3] = op_jump;
    opcode_table[0xCA] = op_jump;
    opcode_table[0xDA] = op_jump;
    opcode_table[0xEA] = op_jump;
    opcode_table[0xFA] = op_jump;
    opcode_table[0xCB] = op_jump;
    // Return Functions
    opcode_table[0xC0] = op_return;
    opcode_table[0xD0] = op_return;
    opcode_table[0xE0] = op_return;
    opcode_table[0xF0] = op_return;
    opcode_table[0xC8] = op_return;
    opcode_table[0xD8] = op_return;
    opcode_table[0xE8] = op_return;
    opcode_table[0xF8] = op_return;
    opcode_table[0xC9] = op_return;
    opcode_table[0xD9] = op_return;
    // I/O and Interrupt Control Functions
    opcode_table[0x76] = op_hlt;
    opcode_table[0xD3] = op_out;
    opcode_table[0xDB] = op_in;
    opcode_table[0xF3] = op_di;
    opcode_table[0xFB] = op_ei;
    // Rotate Functions
    opcode_table[0x07] = op_rlc;
    opcode_table[0x17] = op_ral;
    opcode_table[0x27] = op_daa;
    opcode_table[0x37] = op_stc;
    opcode_table[0x0F] = op_rrc;
    opcode_table[0x1F] = op_rar;
    opcode_table[0x2F] = op_cma;
    opcode_table[0x3F] = op_cmc;
    // Load and Store Functions
    opcode_table[0x22] = op_shld;
    opcode_table[0x32] = op_sta;
    opcode_table[0x2A] = op_lhld;
    opcode_table[0x3A] = op_lda;
    // Onesey Twosey Functions
    opcode_table[0xE3] = op_xthl;
    opcode_table[0xEB] = op_xchg;
    opcode_table[0xF9] = op_sphl;
    opcode_table[0xE9] = op_pchl;
}
// NOLINTEND(readability-function-size, readability-magic-numbers)

void print_CPUState(struct CPUState *state)
{
    // Helper function to print all current members of a given CPUState instance
    printf("(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)\n");
    printf("------- Printing current CPU state -------\n\n");
    printf("---------- 8-bit Registers -----------\n");
    printf("Reg A:\t\t\t%02x\n", state->a);
    printf("Reg B:\t\t\t%02x\n", state->b);
    printf("Reg C:\t\t\t%02x\n", state->c);
    printf("Reg D:\t\t\t%02x\n", state->d);
    printf("Reg E:\t\t\t%02x\n", state->e);
    printf("Reg H:\t\t\t%02x\n", state->h);
    printf("Reg L:\t\t\t%02x\n", state->l);
    printf("\n---------- 16-bit PC & SP ------------\n");
    printf("Program Counter:\t%04x\n", state->pc);
    printf("Stack Pointer:\t\t%04x\n", state->sp);
    printf("\n------------ Memory at PC ------------\n");
    printf("memory[pc]:\t\t%02x\n", state->memory[state->pc]);
    printf("\n---------- Status Register -----------\n\n");
    printf("  7   6   5   4    3   2   1   0\n");
    printf("----------------------------------\n");
    printf("| S | Z | 0 | AC | 0 | P | 1 | C |\n");
    printf("----------------------------------\n");
    printf("| %u | %u | %u | %u  | %u | %u | %u | %u |\n", state->flags.s,
           state->flags.z, state->flags.pad_5, state->flags.ac,
           state->flags.pad_3, state->flags.p, state->flags.pad_1,
           state->flags.c);
    printf("\n---------- Interrupt Enable ----------\n");
    if (state->enable_interrupt)
    {
        printf("Interrupt:\t\tON\n");
    }
    else
    {
        printf("Interrupt:\t\tOFF\n");
    }
    printf("\n------------- CPU Halted -------------\n");
    if (state->halted)
    {
        printf("Halted:\t\t\tYES\n");
    }
    else
    {
        printf("Halted:\t\t\tNO\n");
    }
    printf("\n(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)(╭ರ_•́)\n");
}

// This function counts the set bits in result
// If that count is even, returns True
// Otherwise, returns False
bool parity(uint16_t result)
{
    unsigned count = 0;
    // Get bits from result
    result = result & 0xFF;
    while (result)
    {
        // Removes least significant set bit from result
        // Each time this happens, we increment count since one set
        // bit has been counted and removed
        result &= (result - 1);
        count++;
    }

    return (count % 2 == 0);
}

// NOLINTBEGIN(readability-magic-numbers)
// This function checks if an auxiliary carry occurred when adding
// the two given operands
// If yes, returns True, otherwise False
bool aux_carry_add(uint8_t first_operand, uint8_t second_operand)
{
    // Calculate aux result and capture in a full byte to capture potential
    // aux carry
    uint8_t result = 0;

    // Get the lower nibble of each operand
    uint8_t first_nibble = first_operand & 0x0F;
    uint8_t second_nibble = second_operand & 0x0F;

    result = first_nibble + second_nibble;
    // If the result overflows the lower 4 bits, there was an aux carry
    return (result > 0x0F);
}

// This function checks if an auxiliary carry occurred when adding
// the two given operands plus the current value of the carry flag
// If yes, returns True, otherwise False
bool aux_carry_adc(uint8_t first_operand, uint8_t second_operand, uint8_t carry)
{
    // Calculate aux result and capture in a full byte to capture potential
    // aux carry
    uint8_t result = 0;

    // Get the lower nibble of each operand
    uint8_t first_nibble = first_operand & 0x0F;
    uint8_t second_nibble = second_operand & 0x0F;

    result = first_nibble + second_nibble + carry;
    // If the result overflows the lower 4 bits, there was an aux carry
    return (result > 0x0F);
}
// NOLINTEND(readability-magic-numbers)

// Helper functions to set individual flags
// Note: These all still contain the NULL ptr guard since they may be called
// individually by certain instructions
// Takes a current CPU state and calculation result
// Sets the sign flag if result is negative
// Clears the sign flag if result is non-negative
void set_sign_flag(struct CPUState *state, uint16_t result)
{
    // Guard for possibility of state being a NULL pointer
    if (state)
    {
        // Check if bit 7 is set, if so, the result is negative and we set the
        // sign flag
        state->flags.s = ((result & 0x80) != 0);
        return;
    }

    printf(
        "set_sign_flag: Could not set sign flag. CPUState pointer is NULL.\n");
}

// Takes a current CPU state and calculation result
// Sets the zero flag if result is zero
// Clears the zero flag if result is non-zero
void set_zero_flag(struct CPUState *state, uint16_t result)
{
    // Guard for possibility of state being a NULL pointer
    if (state)
    {
        state->flags.z = ((result & 0xFF) == 0);
        return;
    }

    printf(
        "set_zero_flag: Could not set zero flag. CPUState pointer is NULL.\n");
}

// Takes a current CPU state and calculation result
// Sets the carry flag if result overflowed 1 byte
// Clears the carry flag otherwise
void set_carry_flag_add(struct CPUState *state, uint16_t result)
{
    // Guard for possibility of state being a NULL pointer
    if (state)
    {
        state->flags.c = (result > 0xFF);
        return;
    }

    printf("set_carry_flag_add: Could not set carry flag. CPUState pointer is "
           "NULL.\n");
}

// Takes a current CPU state and calculation result
// Sets the carry flag if a borrow occurred (no carry out of the highest-order
// bit)
// Clears the carry flag is result overflowed 1 byte
void set_carry_flag_sub(struct CPUState *state, uint16_t result)
{
    // Guard for possibility of state being a NULL pointer
    if (state)
    {
        state->flags.c = (result <= 0xFF);
        return;
    }

    printf("set_carry_flag_sub: Could not set carry flag. CPUState pointer is "
           "NULL.\n");
}

// Takes a current CPU state and Boolean aux_carry
// Sets the aux carry flag is aux_carry is True
// Resets the aux carry flag otherwise
// Made this a separate function since some instructions may set this flag but
// not others
void set_aux_carry_flag(struct CPUState *state, bool aux_carry)
{
    // Guard for possibility of state being a NULL pointer
    if (state)
    {
        state->flags.ac = aux_carry;
        return;
    }

    printf("set_aux_carry_flag: Could not set aux carry flag. CPUState pointer "
           "is NULL.\n");
}

// Takes a current CPU state and calculation result
// Sets the parity flag if result has even parity
// Clears the parity flag if result has uneven parity
void set_parity_flag(struct CPUState *state, uint16_t result)
{
    // Guard for possibility of state being a NULL pointer
    if (state)
    {
        state->flags.p = parity(result);
        return;
    }

    printf("set_parity_flag: Could not set parity flag. CPUState pointer is "
           "NULL.\n");
}

// This helper function sets the status flags for a calculated addition-based
// result
void set_flags_add(struct CPUState *state, uint16_t result, bool aux_carry)
{
    // Guard for possibility of state being a NULL pointer
    if (state)
    {
        set_sign_flag(state, result);
        set_zero_flag(state, result);
        set_carry_flag_add(state, result);
        set_aux_carry_flag(state, aux_carry);
        set_parity_flag(state, result);
        return;
    }

    printf("set_flags_add: Could not set flags. CPUState pointer is NULL.\n");
}

// This helper function sets the status flags for a calculated subtraction-based
// result
void set_flags_sub(struct CPUState *state, uint16_t result, bool aux_carry)
{
    // Guard for possibility of state being a NULL pointer
    if (state)
    {
        set_sign_flag(state, result);
        set_zero_flag(state, result);
        set_carry_flag_sub(state, result);
        set_aux_carry_flag(state, aux_carry);
        set_parity_flag(state, result);
        return;
    }

    printf("set_flags_sub: Could not set flags. CPUState pointer is NULL.\n");
}

void unimplemented_instruction(struct CPUState *state)
{
    // Decrement the program counter
    state->pc--;
    printf("Error: Unimplemented instruction\n");
    op_hlt(state);
}

uint8_t emulate(struct CPUState *state)
{
    static int init = 0;

    if (!init)
    {
        build_opcode_table();
        init = 1;
    }

#ifdef CPUDIAG
    // Needed for cpudiag printing routine
    // Taken from Kevin's (emulator101 author) full emulation page
    if (state->pc == PRINT_ADDR)
    {
        if (state->c == 9)
        {
            unsigned char msg_buffer[0x100] = {0};
            unsigned idx = 0;
            uint16_t offset = get_de(state) + 3; // skip prefix bytes
            while (mem_read(state, offset) != '$')
            {
                printf("%c", mem_read(state, offset));
                msg_buffer[idx++] = mem_read(state, offset++);
            }
            printf("\n");

            if (strstr((const char *)msg_buffer, "CPU IS OPERATIONAL"))
            {
                is_cpudiag_passed = true;
            }
        }

        // Essentially the op_return function here!
        // Pop the return address off of the stack
        uint8_t low = mem_read(state, state->sp++);
        uint8_t high = mem_read(state, state->sp++);

        // Set PC to that return address
        state->pc = ((uint16_t)high << 8) | low;
        return 0;
    }
#endif

    // state->pc++ increments PC after it's value is passed in
    uint8_t opcode = mem_read(state, state->pc++);

    // Dispatch Table to route op-codes to execution functions.
    opcode_table[opcode](state);

    return opcode_cycles[opcode];
}

void emulate_frame(struct CPUState *state)
{
    uint64_t interrupt_cycles = 0;
    uint8_t identify_interrupt = 1;
    uint64_t total_cycles = 0;
    double start_time = get_time();

    while (total_cycles < CYCLES_PER_FRAME)
    {
        uint8_t cycles = emulate(state);

        total_cycles += cycles;
        interrupt_cycles += cycles;

        // Interrupt handling
        if (interrupt_cycles >= CYCLES_PER_INTERRUPT)
        {
            interrupt_cycles -= CYCLES_PER_INTERRUPT;

            if (identify_interrupt == 1)
            {
                send_interrupt(state, RST_1);
                identify_interrupt = 2;
            }
            else
            {
                send_interrupt(state, RST_2);
                identify_interrupt = 1;
            }
        }

        // Timing throttle
        sleep_8080((double)total_cycles, start_time);
    }
}

void run_emulation_until(struct CPUState *state, uint16_t target_pc, int mode)
{
    while (!state->halted)
    {
        emulate(state);
        if ((mode == 1 && state->pc == target_pc) || mode == 2)
        {
            break;
        }
    }
}

void step_emulate(struct CPUState *state, int argc, char *argv[])
{
    uint16_t target_pc;

    // Default to 0 if no address provided
    if (argc < 4)
    {
        target_pc = 0;
        printf("No start address provided. Defaulting to 0x0000\n");
    }
    else
    {
        target_pc = (uint16_t)strtol(argv[3], NULL, 0);
        printf("Starting step mode near 0x%04x\n", target_pc);
    }

    // Run normally until we reach the target_pc
    run_emulation_until(state, target_pc, 1);

    // Enter Step Mode!!
    printf("\n--- Entering step mode ---\n");

    // Stepping Loop

    while (!state->halted)
    {
        print_CPUState(state);

        printf("Press ENTER to step (q to quit)...\n");

        int input = getchar();
        if (input == 'q')
        {
            printf("Exiting step mode\n");
            break;
        }

        if (input != '\n')
        {
            getchar();
        }

        // one instruction with full emulator logic
        run_emulation_until(state, 0, 2);
    }
}
