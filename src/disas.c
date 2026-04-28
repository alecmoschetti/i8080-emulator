// NOLINTBEGIN(readability-function-size, readability-magic-numbers)
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

#include "disas.h"

typedef unsigned (*opcode_router)(
    const unsigned char *opcode,
    unsigned pc
);

static opcode_router opcode_table[256];

build_opcode_table()
{
    // Initial population of the table
    for (i = 0; i < 256; i++){
        opcode_table[i] = op_unknown;
    }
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

    // MOV Functions
    for (i = 0x40; i < 0x76; i++){
        opcode_table[i] = op_mov;
    }
    // 0x76 is an HLT instruction
    for (i = 0x77; i <= 0x7F; i++){
        opcode_table[i] = op_mov;
    }
    // ADD Functions
    for (i = 0x80; i <= 0x87; i++){
        opcode_table[i] = op_add;
    }
    // ADC Functions
    for (i = 0x88; i <= 0x8F; i++){
        opcode_table[i] = op_adc;
    }
    // SUB Functions
    for (i = 0x90; i <= 0x97; i++){
        opcode_table[i] = op_sub;
    }
    // SBB Functions
    for (i = 0x98; i <= 0x9F; i++){
        opcode_table[i] = op_sbb;
    }
    // ANA Functions
    for (i = 0xA0; i <= 0xA7; i++){
        opcode_table[i] = op_ana;
    }
    // XRA Functions
    for (i = 0xA8; i <= 0xAF; i++){
        opcode_table[i] = op_xra;
    }
    // ORA Functions
    for (i = 0xB0; i <= 0xB7; i++){
        opcode_table[i] = op_ora;
    }
    // CMP Functions
    for (i = 0xB8; i <= 0xBF; i++){
        opcode_table[i] = op_cmp;
    }
}

unsigned disassemble_opcode(unsigned char *opcode_addr, unsigned pc)
{
    // Fetch current opcode
    unsigned char *opcode = &opcode_addr[pc];
    // Keep track of how many bytes the current instruction takes
    unsigned opbytes = 1;
    printf("0x%04x: ", pc);

    // clang-format off
    switch (*opcode)
    {
    // Misc and control group opcodes
    case 0x00:  // Fall-through to 0x30
    case 0x10:
    case 0x20:
    case 0x30: printf("%02x\tNOP", opcode[0]); break;
    case 0xD3: printf("%02x %02x\tOUT\td8", opcode[0], opcode[1]); opbytes = 2; break;
    case 0xF3: printf("%02x\tDI", opcode[0]); break;
    case 0x76: printf("%02x\tHLT", opcode[0]); break;
    case 0x08:  // Fall-through to 0x38
    case 0x18:
    case 0x28:
    case 0x38: printf("%02x\t*NOP", opcode[0]); break;
    case 0xDB: printf("%02x %02x\tIN\td8", opcode[0], opcode[1]); opbytes = 2; break;
    case 0xFB: printf("%02x\tEI", opcode[0]); break;

    // Load/Store/Move group opcodes
    // 8-bit variants
    // 8-bit store instructions (moves register A -> register pair (BC, or DE))
    case 0x02: printf("%02x\tSTAX\tB", opcode[0]); break;
    case 0x12: printf("%02x\tSTAX\tD", opcode[0]); break;

    // 8-bit store reigster A into immediate address
    case 0x32: printf("%02x %02x %02x\tSTA\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;

    // 8-bit load register A with register pair (BC, or DE))
    case 0x0A: printf("%02x\tLDAX\tB", opcode[0]); break;
    case 0x1A: printf("%02x\tLDAX\tD", opcode[0]); break;

    // 8-bit load register A with contents from immediate address
    case 0x3A: printf("%02x %02x %02x\tLDA\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break; 

    // 8-bit move immediate into register
    case 0x06: printf("%02x %02x\tMVI\tB\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0x0E: printf("%02x %02x\tMVI\tC\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0x16: printf("%02x %02x\tMVI\tD\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0x1E: printf("%02x %02x\tMVI\tE\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0x26: printf("%02x %02x\tMVI\tH\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0x2E: printf("%02x %02x\tMVI\tL\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0x36: printf("%02x %02x\tMVI\tM\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0x3E: printf("%02x %02x\tMVI\tA\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;

    // 8-bit move register into register
    case 0x40: printf("%02x\tMOV\tB\tB", opcode[0]); break; // Effective NOP
    case 0x41: printf("%02x\tMOV\tB\tC", opcode[0]); break;
    case 0x42: printf("%02x\tMOV\tB\tD", opcode[0]); break;
    case 0x43: printf("%02x\tMOV\tB\tE", opcode[0]); break;
    case 0x44: printf("%02x\tMOV\tB\tH", opcode[0]); break;
    case 0x45: printf("%02x\tMOV\tB\tL", opcode[0]); break;
    case 0x46: printf("%02x\tMOV\tB\tM", opcode[0]); break;
    case 0x47: printf("%02x\tMOV\tB\tA", opcode[0]); break;
    case 0x48: printf("%02x\tMOV\tC\tB", opcode[0]); break;
    case 0x49: printf("%02x\tMOV\tC\tC", opcode[0]); break; // Effective NOP
    case 0x4A: printf("%02x\tMOV\tC\tD", opcode[0]); break;
    case 0x4B: printf("%02x\tMOV\tC\tE", opcode[0]); break;
    case 0x4C: printf("%02x\tMOV\tC\tH", opcode[0]); break;
    case 0x4D: printf("%02x\tMOV\tC\tL", opcode[0]); break;
    case 0x4E: printf("%02x\tMOV\tC\tM", opcode[0]); break;
    case 0x4F: printf("%02x\tMOV\tC\tA", opcode[0]); break;
    case 0x50: printf("%02x\tMOV\tD\tB", opcode[0]); break;
    case 0x51: printf("%02x\tMOV\tD\tC", opcode[0]); break;
    case 0x52: printf("%02x\tMOV\tD\tD", opcode[0]); break;  // Effective NOP
    case 0x53: printf("%02x\tMOV\tD\tE", opcode[0]); break;
    case 0x54: printf("%02x\tMOV\tD\tH", opcode[0]); break;
    case 0x55: printf("%02x\tMOV\tD\tL", opcode[0]); break;
    case 0x56: printf("%02x\tMOV\tD\tM", opcode[0]); break;
    case 0x57: printf("%02x\tMOV\tD\tA", opcode[0]); break;
    case 0x58: printf("%02x\tMOV\tE\tB", opcode[0]); break;
    case 0x59: printf("%02x\tMOV\tE\tC", opcode[0]); break;
    case 0x5A: printf("%02x\tMOV\tE\tD", opcode[0]); break;
    case 0x5B: printf("%02x\tMOV\tE\tE", opcode[0]); break;  // Effective NOP
    case 0x5C: printf("%02x\tMOV\tE\tH", opcode[0]); break;
    case 0x5D: printf("%02x\tMOV\tE\tL", opcode[0]); break;
    case 0x5E: printf("%02x\tMOV\tE\tM", opcode[0]); break;
    case 0x5F: printf("%02x\tMOV\tE\tA", opcode[0]); break;
    case 0x60: printf("%02x\tMOV\tH\tB", opcode[0]); break;
    case 0x61: printf("%02x\tMOV\tH\tC", opcode[0]); break;
    case 0x62: printf("%02x\tMOV\tH\tD", opcode[0]); break;
    case 0x63: printf("%02x\tMOV\tH\tE", opcode[0]); break;
    case 0x64: printf("%02x\tMOV\tH\tH", opcode[0]); break;  // Effective NOP
    case 0x65: printf("%02x\tMOV\tH\tL", opcode[0]); break;
    case 0x66: printf("%02x\tMOV\tH\tM", opcode[0]); break;
    case 0x67: printf("%02x\tMOV\tH\tA", opcode[0]); break;
    case 0x68: printf("%02x\tMOV\tL\tB", opcode[0]); break;
    case 0x69: printf("%02x\tMOV\tL\tC", opcode[0]); break;
    case 0x6A: printf("%02x\tMOV\tL\tD", opcode[0]); break;
    case 0x6B: printf("%02x\tMOV\tL\tE", opcode[0]); break;
    case 0x6C: printf("%02x\tMOV\tL\tH", opcode[0]); break;
    case 0x6D: printf("%02x\tMOV\tL\tL", opcode[0]); break;  // Effective NOP
    case 0x6E: printf("%02x\tMOV\tL\tM", opcode[0]); break;
    case 0x6F: printf("%02x\tMOV\tL\tA", opcode[0]); break;
    case 0x70: printf("%02x\tMOV\tM\tB", opcode[0]); break;
    case 0x71: printf("%02x\tMOV\tM\tC", opcode[0]); break;
    case 0x72: printf("%02x\tMOV\tM\tD", opcode[0]); break;
    case 0x73: printf("%02x\tMOV\tM\tE", opcode[0]); break;
    case 0x74: printf("%02x\tMOV\tM\tH", opcode[0]); break;
    case 0x75: printf("%02x\tMOV\tM\tL", opcode[0]); break;
    case 0x77: printf("%02x\tMOV\tM\tA", opcode[0]); break;
    case 0x78: printf("%02x\tMOV\tA\tB", opcode[0]); break;
    case 0x79: printf("%02x\tMOV\tA\tC", opcode[0]); break;
    case 0x7A: printf("%02x\tMOV\tA\tD", opcode[0]); break;
    case 0x7B: printf("%02x\tMOV\tA\tE", opcode[0]); break;
    case 0x7C: printf("%02x\tMOV\tA\tH", opcode[0]); break;
    case 0x7D: printf("%02x\tMOV\tA\tL", opcode[0]); break;
    case 0x7E: printf("%02x\tMOV\tA\tM", opcode[0]); break;
    case 0x7F: printf("%02x\tMOV\tA\tA", opcode[0]); break;  // Effective NOP

    // 16-bit load/store/move instructions
    case 0x01: printf("%02x %02x %02x\tLXI\tB\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0x11: printf("%02x %02x %02x\tLXI\tD\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0x21: printf("%02x %02x %02x\tLXI\tH\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0x31: printf("%02x %02x %02x\tLXI\tSP\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xC1: printf("%02x\tPOP\tB", opcode[0]); break;
    case 0xD1: printf("%02x\tPOP\tD", opcode[0]); break;
    case 0xE1: printf("%02x\tPOP\tH", opcode[0]); break;
    case 0xF1: printf("%02x\tPOP\tPSW", opcode[0]); break;
    case 0x22: printf("%02x %02x %02x\tSHLD\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xE3: printf("%02x\tXTHL", opcode[0]); break;
    case 0xC5: printf("%02x\tPUSH\tB", opcode[0]); break;
    case 0xD5: printf("%02x\tPUSH\tD", opcode[0]); break;
    case 0xE5: printf("%02x\tPUSH\tH", opcode[0]); break;
    case 0xF5: printf("%02x\tPUSH\tPSW", opcode[0]); break;
    case 0xF9: printf("%02x\tSPHL", opcode[0]); break;
    case 0x2A: printf("%02x %02x %02x\tLHLD\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xEB: printf("%02x\tXCHG", opcode[0]); break;

    // Arithmetic group opcodes
    // 8-bit arithmetic instructions
    case 0x04: printf("%02x\tINR\tB", opcode[0]); break;
    case 0x05: printf("%02x\tDCR\tB", opcode[0]); break;
    case 0x07: printf("%02x\tRLC", opcode[0]); break;
    case 0x0C: printf("%02x\tINR\tC", opcode[0]); break;
    case 0x0D: printf("%02x\tDCR\tC", opcode[0]); break;
    case 0x0F: printf("%02x\tRRC", opcode[0]); break;
    // --------------------------------
    case 0x14: printf("%02x\tINR\tD", opcode[0]); break;
    case 0x15: printf("%02x\tDCR\tD", opcode[0]); break;
    case 0x17: printf("%02x\tRAL", opcode[0]); break;
    case 0x1C: printf("%02x\tINR\tE", opcode[0]); break;
    case 0x1D: printf("%02x\tDCR\tE", opcode[0]); break;
    case 0x1F: printf("%02x\tRAR", opcode[0]); break;
    // --------------------------------
    case 0x24: printf("%02x\tINR\tH", opcode[0]); break;
    case 0x25: printf("%02x\tDCR\tH", opcode[0]); break;
    case 0x27: printf("%02x\tDAA", opcode[0]); break;
    case 0x2C: printf("%02x\tINR\tL", opcode[0]); break;
    case 0x2D: printf("%02x\tDCR\tL", opcode[0]); break;
    case 0x2F: printf("%02x\tCMA", opcode[0]); break;
    // --------------------------------
    case 0x34: printf("%02x\tINR\tM", opcode[0]); break;
    case 0x35: printf("%02x\tDCR\tM", opcode[0]); break;
    case 0x37: printf("%02x\tSTC", opcode[0]); break;
    case 0x3C: printf("%02x\tINR\tA", opcode[0]); break;
    case 0x3D: printf("%02x\tDCR\tA", opcode[0]); break;
    case 0x3F: printf("%02x\tCMC", opcode[0]); break;
    // --------------------------------
    case 0x80: printf("%02x\tADD\tB", opcode[0]); break;
    case 0x81: printf("%02x\tADD\tC", opcode[0]); break;
    case 0x82: printf("%02x\tADD\tD", opcode[0]); break;
    case 0x83: printf("%02x\tADD\tE", opcode[0]); break;
    case 0x84: printf("%02x\tADD\tH", opcode[0]); break;
    case 0x85: printf("%02x\tADD\tL", opcode[0]); break;
    case 0x86: printf("%02x\tADD\tM", opcode[0]); break;
    case 0x87: printf("%02x\tADD\tA", opcode[0]); break;
    case 0x88: printf("%02x\tADC\tB", opcode[0]); break;
    case 0x89: printf("%02x\tADC\tC", opcode[0]); break;
    case 0x8A: printf("%02x\tADC\tD", opcode[0]); break;
    case 0x8B: printf("%02x\tADC\tE", opcode[0]); break;
    case 0x8C: printf("%02x\tADC\tH", opcode[0]); break;
    case 0x8D: printf("%02x\tADC\tL", opcode[0]); break;
    case 0x8E: printf("%02x\tADC\tM", opcode[0]); break;
    case 0x8F: printf("%02x\tADC\tA", opcode[0]); break;
    // --------------------------------
    case 0x90: printf("%02x\tSUB\tB", opcode[0]); break;
    case 0x91: printf("%02x\tSUB\tC", opcode[0]); break;
    case 0x92: printf("%02x\tSUB\tD", opcode[0]); break;
    case 0x93: printf("%02x\tSUB\tE", opcode[0]); break;
    case 0x94: printf("%02x\tSUB\tH", opcode[0]); break;
    case 0x95: printf("%02x\tSUB\tL", opcode[0]); break;
    case 0x96: printf("%02x\tSUB\tM", opcode[0]); break;
    case 0x97: printf("%02x\tSUB\tA", opcode[0]); break;
    case 0x98: printf("%02x\tSBB\tB", opcode[0]); break;
    case 0x99: printf("%02x\tSBB\tC", opcode[0]); break;
    case 0x9A: printf("%02x\tSBB\tD", opcode[0]); break;
    case 0x9B: printf("%02x\tSBB\tE", opcode[0]); break;
    case 0x9C: printf("%02x\tSBB\tH", opcode[0]); break;
    case 0x9D: printf("%02x\tSBB\tL", opcode[0]); break;
    case 0x9E: printf("%02x\tSBB\tM", opcode[0]); break;
    case 0x9F: printf("%02x\tSBB\tA", opcode[0]); break;
    // --------------------------------
    case 0xA0: printf("%02x\tANA\tB", opcode[0]); break;
    case 0xA1: printf("%02x\tANA\tC", opcode[0]); break;
    case 0xA2: printf("%02x\tANA\tD", opcode[0]); break;
    case 0xA3: printf("%02x\tANA\tE", opcode[0]); break;
    case 0xA4: printf("%02x\tANA\tH", opcode[0]); break;
    case 0xA5: printf("%02x\tANA\tL", opcode[0]); break;
    case 0xA6: printf("%02x\tANA\tM", opcode[0]); break;
    case 0xA7: printf("%02x\tANA\tA", opcode[0]); break;
    case 0xA8: printf("%02x\tXRA\tB", opcode[0]); break;
    case 0xA9: printf("%02x\tXRA\tC", opcode[0]); break;
    case 0xAA: printf("%02x\tXRA\tD", opcode[0]); break;
    case 0xAB: printf("%02x\tXRA\tE", opcode[0]); break;
    case 0xAC: printf("%02x\tXRA\tH", opcode[0]); break;
    case 0xAD: printf("%02x\tXRA\tL", opcode[0]); break;
    case 0xAE: printf("%02x\tXRA\tM", opcode[0]); break;
    case 0xAF: printf("%02x\tXRA\tA", opcode[0]); break;
    // --------------------------------
    case 0xB0: printf("%02x\tORA\tB", opcode[0]); break;
    case 0xB1: printf("%02x\tORA\tC", opcode[0]); break;
    case 0xB2: printf("%02x\tORA\tD", opcode[0]); break;
    case 0xB3: printf("%02x\tORA\tE", opcode[0]); break;
    case 0xB4: printf("%02x\tORA\tH", opcode[0]); break;
    case 0xB5: printf("%02x\tORA\tL", opcode[0]); break;
    case 0xB6: printf("%02x\tORA\tM", opcode[0]); break;
    case 0xB7: printf("%02x\tORA\tA", opcode[0]); break;
    case 0xB8: printf("%02x\tCMP\tB", opcode[0]); break;
    case 0xB9: printf("%02x\tCMP\tC", opcode[0]); break;
    case 0xBA: printf("%02x\tCMP\tD", opcode[0]); break;
    case 0xBB: printf("%02x\tCMP\tE", opcode[0]); break;
    case 0xBC: printf("%02x\tCMP\tH", opcode[0]); break;
    case 0xBD: printf("%02x\tCMP\tL", opcode[0]); break;
    case 0xBE: printf("%02x\tCMP\tM", opcode[0]); break;
    case 0xBF: printf("%02x\tCMP\tA", opcode[0]); break;
    // --------------------------------
    case 0xC6: printf("%02x %02x\tADI\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0xCE: printf("%02x %02x\tACI\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0xD6: printf("%02x %02x\tSUI\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0xDE: printf("%02x %02x\tSBI\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0xE6: printf("%02x %02x\tANI\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0xEE: printf("%02x %02x\tXRI\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0xF6: printf("%02x %02x\tORI\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    case 0xFE: printf("%02x %02x\tCPI\t$00%02x", opcode[0], opcode[1], opcode[1]); opbytes = 2; break;
    // 16-bit arithmetic instructions
    case 0x03: printf("%02x\tINX\tB", opcode[0]); break;
    case 0x09: printf("%02x\tDAD\tB", opcode[0]); break;
    case 0x0B: printf("%02x\tDCX\tB", opcode[0]); break;
    case 0x13: printf("%02x\tINX\tD", opcode[0]); break;
    case 0x19: printf("%02x\tDAD\tD", opcode[0]); break;
    case 0x1B: printf("%02x\tDCX\tD", opcode[0]); break;
    case 0x23: printf("%02x\tINX\tH", opcode[0]); break;
    case 0x29: printf("%02x\tDAD\tH", opcode[0]); break;
    case 0x2B: printf("%02x\tDCX\tH", opcode[0]); break;
    case 0x33: printf("%02x\tINX\tSP", opcode[0]); break;
    case 0x39: printf("%02x\tDAD\tSP", opcode[0]); break;
    case 0x3B: printf("%02x\tDCX\tSP", opcode[0]); break;
    // Jumps/Calls
    case 0xC0: printf("%02x\tRNZ", opcode[0]); break;
    case 0xD0: printf("%02x\tRNC", opcode[0]); break;
    case 0xE0: printf("%02x\tRPO", opcode[0]); break;
    case 0xF0: printf("%02x\tRP", opcode[0]); break;
    case 0xC8: printf("%02x\tRZ", opcode[0]); break;
    case 0xD8: printf("%02x\tRC", opcode[0]); break;
    case 0xE8: printf("%02x\tRPE", opcode[0]); break;
    case 0xF8: printf("%02x\tRM", opcode[0]); break;
    case 0xC9: // Fall-through to 0xD9
    case 0xD9: printf("%02x\tRET", opcode[0]); break;
    case 0xE9: printf("%02x\tPCHL", opcode[0]); break;
    //----------------------------------------------------
    case 0xC2: printf("%02x %02x %02x\tJNZ\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xD2: printf("%02x %02x %02x\tJNC\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xE2: printf("%02x %02x %02x\tJPO\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xF2: printf("%02x %02x %02x\tJP\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xC3: printf("%02x %02x %02x\tJMP\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;    
    case 0xCA: printf("%02x %02x %02x\tJZ\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xDA: printf("%02x %02x %02x\tJC\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xEA: printf("%02x %02x %02x\tJPE\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xFA: printf("%02x %02x %02x\tJM\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xCB: printf("%02x %02x %02x\tJMP\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    //----------------------------------------------------
    case 0xC4: printf("%02x %02x %02x\tCNZ\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xD4: printf("%02x %02x %02x\tCNC\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xE4: printf("%02x %02x %02x\tCPO\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xF4: printf("%02x %02x %02x\tCP\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xCC: printf("%02x %02x %02x\tCZ\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xDC: printf("%02x %02x %02x\tCC\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xEC: printf("%02x %02x %02x\tCPE\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    case 0xFC: printf("%02x %02x %02x\tCM\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    //----------------------------------------------------
    case 0xCD:  // Fall-through to 0xFD
    case 0xDD:
    case 0xED:
    case 0xFD: printf("%02x %02x %02x\tCALL\t$%02x%02x", opcode[0], opcode[1], opcode[2], opcode[2], opcode[1]); opbytes = 3; break;
    //----------------------------------------------------
    case 0xC7: printf("%02x\tRST\t0", opcode[0]); break;
    case 0xCF: printf("%02x\tRST\t1", opcode[0]); break;
    case 0xD7: printf("%02x\tRST\t2", opcode[0]); break;
    case 0xDF: printf("%02x\tRST\t3", opcode[0]); break;
    case 0xE7: printf("%02x\tRST\t4", opcode[0]); break;
    case 0xEF: printf("%02x\tRST\t5", opcode[0]); break;
    case 0xF7: printf("%02x\tRST\t6", opcode[0]); break;
    case 0xFF: printf("%02x\tRST\t7", opcode[0]); break;
    default: printf("Unknown instruction: 0x%02x", *opcode);
    }
    // clang-format on

    printf("\n");

    return opbytes;
}
// NOLINTEND(readability-function-size, readability-magic-numbers)
