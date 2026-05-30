#include "hardware.h"
#include "mem.h"

// This function is similar to the opcode handler `op_rst`
// except that it's not a CPU instruction to be called by a program
// but rather for the system bus to send the interrupt vector to the CPU.
// This function should be called at the screen refresh cycle times.
// This is based on Kevin's (emulator101 author) `GenerateInterrupt` function.
void send_interrupt(struct CPUState *cpu, enum RSTVector rst)
{
    if (cpu && cpu->enable_interrupt)
    {
        // The interrupt handler should not be interrupted,
        // The handler at rst location will re-enable interrupts via EI
        cpu->enable_interrupt = 0;

        // Push return address (current PC) onto the stack
        uint16_t ret_addr = cpu->pc;

        cpu->sp -= 1;
        mem_write(cpu, cpu->sp, (ret_addr >> BYTE_SHIFT) & BYTE_MASK);
        cpu->sp -= 1;
        mem_write(cpu, cpu->sp, ret_addr & BYTE_MASK);

        // Set PC to the correct interrupt handler pointed at by rst
        cpu->pc = (uint16_t)rst;
    }
}

// IOInterface methods ///////////////////////////////////////////////////////
uint8_t io_read(void *device, uint8_t port)
{
    struct Hardware *hw = device;
    if (hw->input_table[port])
    {
        return hw->input_table[port](hw);
    }
    // Unhandled port function. Don't panic, just return nothing
    return 0;
}

void io_write(void *device, uint8_t port, uint8_t value)
{
    struct Hardware *hw = device;
    if (hw->output_table[port])
    {
        hw->output_table[port](hw, value);
    }
    // unhandled port function does nothing.
}

// IOInterface installation ///////////////////////////////////////////////////

// Install I/O functions into the I/O router tables
static void build_io_tables(struct Hardware *hw)
{
    // Storing at the end of the table for now, for demonstration purposes
    // For Space Invaders, we will only use input ports 0, 1, 2, and 3 and
    // output ports 2, 3, 4, 5, and 6 as described by Computer Archeology:
    // Read
    // 00       INPUTS
    // 01       INPUTS
    // 02       INPUTS
    // 03       bit shift register read
    // Write
    // 02       shift amount (3bits)
    // 03       sounds bits
    // 04       shift data
    // 05       sound bits
    // 06       watch-dog
    // ------------------------------------------
    hw->input_table[0] = inp0_read;
    hw->input_table[1] = inp1_read;
    hw->input_table[2] = inp2_read;
    hw->input_table[3] = shift_read;

    hw->output_table[2] = shift_set_offset;
    hw->output_table[3] = out3_write;
    hw->output_table[4] = shift_write;
    hw->output_table[5] = out5_write;

    hw->input_table[255] = input_test;
    hw->output_table[255] = output_test;
}

static void hardware_ports_init(struct Hardware *hw)
{
    hw->inp0 = P0_VALUE;
    hw->inp1 |= P1_BIT3; // always set
    hw->inp2 |= P2_COIN; // show coin message after demo game

    // Output ports are initialized to have no bits set
    hw->out3 = OUT_INIT;
    hw->out5 = OUT_INIT;

    build_io_tables(hw);
}

void wire_cabinet(struct Cabinet *cab)
{
    hardware_ports_init(&cab->hardware);

    cab->cpu.io.read = io_read;
    cab->cpu.io.write = io_write;
    cab->cpu.io.device = &cab->hardware;
}

// ----------------------------------------
// Hardware I/O peripheral functions
// ----------------------------------------
// For example, add appropriate functions to implement the shift register
//
uint8_t input_test(struct Hardware *hardware)
{
    return hardware->test_val;
}

void output_test(struct Hardware *hardware, uint8_t val)
{
    hardware->test_val = val;
}

uint8_t inp0_read(struct Hardware *hardware)
{
    return hardware->inp0;
}

uint8_t inp1_read(struct Hardware *hardware)
{
    return hardware->inp1;
}

uint8_t inp2_read(struct Hardware *hardware)
{
    return hardware->inp2;
}

// OUT 4: An 8-bit value is moved into the 16-bit shift register. The current
// highest byte of the shift register are moved to the low byte,
//  while the new 8-bit value is written into the high byte.
void shift_write(struct Hardware *hardware, uint8_t val)
{
    hardware->shift.value = (hardware->shift.value >> 8) | (val << 8);
}

// OUT 2: An 8-bit value is taken in by the function, and the lowest three bits
// are stored in shift.offset.
void shift_set_offset(struct Hardware *hardware, uint8_t val)
{
    hardware->shift.offset = val & 0x07;
}

// IN 3: 8 bits of the 16-bit shift register are returned. These 8 bits will be
// the high byte, offset by the number of bits stored in shift.offset.
//  An offset of 0 returns the high byte. An offset of 4 returns the low nibble
//  of the high byte and the high nibble of the low byte.
uint8_t shift_read(struct Hardware *hardware)
{
    return (hardware->shift.value >> (8 - hardware->shift.offset)) & 0xFF;
}

// Writes the specified value to output port 3
void out3_write(struct Hardware *hardware, uint8_t val)
{
    hardware->out3 = val;
}

// Writes the specified value to output port 5
void out5_write(struct Hardware *hardware, uint8_t val)
{
    hardware->out5 = val;
}
