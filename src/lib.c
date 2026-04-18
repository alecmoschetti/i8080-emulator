// Placeholder file to hold future function implementations
// Will likely need to be renamed, example "cpu.c"
// Added as dummy file to test library linking

#include "cpu.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

void print_confirmation()
{
    printf("Linking of emulator library successful!\n");
}

int disassemble_opcode(unsigned char *opcode_addr, int pc)
{
    // Fetch current opcode
    unsigned char *opcode  = &opcode_addr[pc];
    // Keep track of how many bytes the current instruction takes
    int            opbytes = 1;
    printf("0x%04x  ", pc);

    switch (*opcode)
    {
    case 0x00:
        printf("NOP");
        break;
    // Arithmetic group opcodes
    // 8-bit arithmetic instructions
    case 0x04:
        printf("INR\tB");
        break;
    case 0x05:
        printf("DCR\tB");
        break;
    case 0x07:
        printf("RLC");
        break;
    case 0x0C:
        printf("INR\tC");
        break;
    case 0x0D:
        printf("DCR\tC");
        break;
    case 0x0F:
        printf("RRC");
        break;
    // --------------------------------
    case 0x14:
        printf("INR\tD");
        break;
    case 0x15:
        printf("DCR\tD");
        break;
    case 0x17:
        printf("RAL");
        break;
    case 0x1C:
        printf("INR\tE");
        break;
    case 0x1D:
        printf("DCR\tE");
        break;
    case 0x1F:
        printf("RAR");
        break;
    // --------------------------------
    case 0x24:
        printf("INR\tH");
        break;
    case 0x25:
        printf("DCR\tH");
        break;
    case 0x27:
        printf("DAA");
        break;
    case 0x2C:
        printf("INR\tL");
        break;
    case 0x2D:
        printf("DCR\tL");
        break;
    case 0x2F:
        printf("CMA");
        break;
    // --------------------------------
    case 0x34:
        printf("INR\tM");
        break;
    case 0x35:
        printf("DCR\tM");
        break;
    case 0x37:
        printf("STC");
        break;
    case 0x3C:
        printf("INR\tA");
        break;
    case 0x3D:
        printf("DCR\tA");
        break;
    case 0x3F:
        printf("CMC");
        break;
    // --------------------------------
    case 0x80:
        printf("ADD\tB");
        break;
    case 0x81:
        printf("ADD\tC");
        break;
    case 0x82:
        printf("ADD\tD");
        break;
    case 0x83:
        printf("ADD\tE");
        break;
    case 0x84:
        printf("ADD\tH");
        break;
    case 0x85:
        printf("ADD\tL");
        break;
    case 0x86:
        printf("ADD\tM");
        break;
    case 0x87:
        printf("ADD\tA");
        break;
    case 0x88:
        printf("ADC\tB");
        break;
    case 0x89:
        printf("ADC\tC");
        break;
    case 0x8A:
        printf("ADC\tD");
        break;
    case 0x8B:
        printf("ADC\tE");
        break;
    case 0x8C:
        printf("ADC\tH");
        break;
    case 0x8D:
        printf("ADC\tL");
        break;
    case 0x8E:
        printf("ADC\tM");
        break;
    case 0x8F:
        printf("ADC\tA");
        break;
    // --------------------------------
    case 0x90:
        printf("SUB\tB");
        break;
    case 0x91:
        printf("SUB\tC");
        break;
    case 0x92:
        printf("SUB\tD");
        break;
    case 0x93:
        printf("SUB\tE");
        break;
    case 0x94:
        printf("SUB\tH");
        break;
    case 0x95:
        printf("SUB\tL");
        break;
    case 0x96:
        printf("SUB\tM");
        break;
    case 0x97:
        printf("SUB\tA");
        break;
    case 0x98:
        printf("SBB\tB");
        break;
    case 0x99:
        printf("SBB\tC");
        break;
    case 0x9A:
        printf("SBB\tD");
        break;
    case 0x9B:
        printf("SBB\tE");
        break;
    case 0x9C:
        printf("SBB\tH");
        break;
    case 0x9D:
        printf("SBB\tL");
        break;
    case 0x9E:
        printf("SBB\tM");
        break;
    case 0x9F:
        printf("SBB\tA");
        break;
    // --------------------------------
    case 0xA0:
        printf("ANA\tB");
        break;
    case 0xA1:
        printf("ANA\tC");
        break;
    case 0xA2:
        printf("ANA\tD");
        break;
    case 0xA3:
        printf("ANA\tE");
        break;
    case 0xA4:
        printf("ANA\tH");
        break;
    case 0xA5:
        printf("ANA\tL");
        break;
    case 0xA6:
        printf("ANA\tM");
        break;
    case 0xA7:
        printf("ANA\tA");
        break;
    case 0xA8:
        printf("XRA\tB");
        break;
    case 0xA9:
        printf("XRA\tC");
        break;
    case 0xAA:
        printf("XRA\tD");
        break;
    case 0xAB:
        printf("XRA\tE");
        break;
    case 0xAC:
        printf("XRA\tH");
        break;
    case 0xAD:
        printf("XRA\tL");
        break;
    case 0xAE:
        printf("XRA\tM");
        break;
    case 0xAF:
        printf("XRA\tA");
        break;
    // --------------------------------
    case 0xB0:
        printf("ORA\tB");
        break;
    case 0xB1:
        printf("ORA\tC");
        break;
    case 0xB2:
        printf("ORA\tD");
        break;
    case 0xB3:
        printf("ORA\tE");
        break;
    case 0xB4:
        printf("ORA\tH");
        break;
    case 0xB5:
        printf("ORA\tL");
        break;
    case 0xB6:
        printf("ORA\tM");
        break;
    case 0xB7:
        printf("ORA\tA");
        break;
    case 0xB8:
        printf("CMP\tB");
        break;
    case 0xB9:
        printf("CMP\tC");
        break;
    case 0xBA:
        printf("CMP\tD");
        break;
    case 0xBB:
        printf("CMP\tE");
        break;
    case 0xBC:
        printf("CMP\tH");
        break;
    case 0xBD:
        printf("CMP\tL");
        break;
    case 0xBE:
        printf("CMP\tM");
        break;
    case 0xBF:
        printf("CMP\tA");
        break;
    // --------------------------------
    case 0xC6:
        printf("ADI\t#$0x%02x", opcode[1]);
        opbytes = 2;
        break;
    case 0xCE:
        printf("ACI\t#$0x%02x", opcode[1]);
        opbytes = 2;
        break;
    case 0xD6:
        printf("SUI\t#$0x%02x", opcode[1]);
        opbytes = 2;
        break;
    case 0xDE:
        printf("SBI\t#$0x%02x", opcode[1]);
        opbytes = 2;
        break;
    case 0xE6:
        printf("ANI\t#$0x%02x", opcode[1]);
        opbytes = 2;
        break;
    case 0xEE:
        printf("XRI\t#$0x%02x", opcode[1]);
        opbytes = 2;
        break;
    case 0xF6:
        printf("ORI\t#$0x%02x", opcode[1]);
        opbytes = 2;
        break;
    case 0xFE:
        printf("CPI\t#$0x%02x", opcode[1]);
        opbytes = 2;
        break;
    // 16-bit arithmetic instructions
    case 0x03:
        printf("INX\tB");
        break;
    case 0x09:
        printf("DAD\tB");
        break;
    case 0x0B:
        printf("DCX\tB");
        break;
    case 0x13:
        printf("INX\tD");
        break;
    case 0x19:
        printf("DAD\tD");
        break;
    case 0x1B:
        printf("DCX\tD");
        break;
    case 0x23:
        printf("INX\tH");
        break;
    case 0x29:
        printf("DAD\tH");
        break;
    case 0x2B:
        printf("DCX\tH");
        break;
    case 0x33:
        printf("INX\tSP");
        break;
    case 0x39:
        printf("DAD\tSP");
        break;
    case 0x3B:
        printf("DCX\tSP");
        break;
    default:
        printf("Unknown instruction: 0x%02x", *opcode);
    }

    printf("\n");

    return opbytes;
}
