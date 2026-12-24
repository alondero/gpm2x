/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00522d30.

int memcpy();

int append_result(short *times, int buffer)
{
    if (times[390] < 0x1e) {
        memcpy((char *)(int)times + times[390] * 0x1a, buffer, 0x1a);
        ++times[390];
        return 1;
    } else {
        return 0;
    }
}
