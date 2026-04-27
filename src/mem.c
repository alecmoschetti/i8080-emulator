#include "mem.h"

#include <stdio.h>

// Returns -1 on error and file_size on success.
// This function assumes that cpu->memory is allocated already.
long mem_load(struct CPUState *cpu, const char *fp)
{
    // Open rom file
    FILE *f = fopen(fp, "rb"); // NOLINT(readability-identifier-length)

    if (f == NULL)
    {
        fprintf(stderr, "Error: Could not open %s\n", fp);
        return -ERR_ROM_LOAD;
    }

    // Get file size
    fseek(f, 0L, SEEK_END);
    long file_size = ftell(f);

    if (file_size < 0)
    {
        perror("ftell");
        fclose(f);
        return -ERR_ROM_LOAD;
    }

    fseek(f, 0L, SEEK_SET);

    if ((fread(cpu->memory, file_size, 1, f)) != 1)
    {
        perror("fread");
        fclose(f);
        return -ERR_ROM_LOAD;
    }

    // Always make sure to close open files
    fclose(f);

    return file_size;
}
