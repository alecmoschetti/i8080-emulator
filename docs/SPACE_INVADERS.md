# Space Invaders Implementation

## Memory Map

The i8080 has 64KiB of addressable memory.
* 16 address lines
* each address is a 16-bit number
* address range: 0x0000 to 0xFFFF -> 64KiB of addressable memory

In the Space Invaders hardware, A15 and A14 are effectively ignored.
* Any address that differs only in those two bits will map to the same location.
* The first 16KiB of memory represents the Space Invaders ROM and RAM.
* The rest of the addressable i8080 memory consists of "mirrors" of this memory.

![i8080 Memory Map showing Space Invaders Memory](../images/memory%20map.png)

The Space Invaders ROM consists of four files, totalling 8 KiB.

The remaining 8 KiB is reserved for RAM.
* 1 KiB is "regular" RAM
* The remainng 7 KiB is reserved for Video RAM.

![Space Invaders Memory Map](../images/memory%20map%20zoomin.png)

## Shift Register

The Shift Register hardware used by Space Invaders allowed the signature back-and-forth movement of the alien sprites.

While the existing 8080 instructions allow for single bit shifts of values (using the various Rotate instructions), the Shift Register allows for rotations of up to seven bits.

The Shift Register was enabled by a separate chip in the Space Invaders cabinet. This other memory storage contained the 16-bit Shift Register itself, along with another 3 bit value (or 8 bits with a mask applied), which represents the "offset" value into the Shift Register.

The Shift Register is accessed via specific IO ports.

Executing the OUT instruction to port 4 writes an 8 bit value from the Accumulator into the high byte of the Shift Register.

![Writing to Shift Register](../images/shift%20reg%201.png)

Executing the OUT instruction to port 2 writes an 8 bit value from the Accumulator, the lowest three bits of which become the offset amount. This allows shift values from 0 (no shift) to 7 (shifts by almost an entire byte).

![Writing to Offset Amount](../images/shift%20reg%202.png)

Executing the IN instruction from port 3 reads a shifted value from within the 16-bit shift register. The offset (0-7) indicates how many bits down from bit 15 should represent the highest bit "read"; reading continues for 8 bits total, and that value is returned and read into the Accumulator.

![Reading from Shift Register](../images/shift%20reg%203.png).

## References

1. Internet Archive. (2011-2020). Emulator 101. Wayback Machine. Retrieved April 5, 2026, from https://web.archive.org/web/20240718053956/http://emulator101.com/

2. Internet Archive. (2011-2020). Computer Archaeology. Wayback Machine. Retrieved April 13, 2026, from https://web.archive.org/web/20240119084038/https://www.computerarcheology.com/Arcade/SpaceInvaders/Code.html 

3. Intel Corporation. (1975, September). Intel 8080 microcomputer systems user’s manual. Intel Corporation.
