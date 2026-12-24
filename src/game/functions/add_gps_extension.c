/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b2640.

extern int strrchr();

void add_gps_extension(int text)
{
    int found_6;
    int j;
    char *found;

    found_6 = strrchr(text, 0x5c);
    j = 0;
    found = (char *)found_6;
    if (found == 0) {
    }
    else {
        found++;
        for (j = 0; j < 8; j++) {
            if (*found == 0) {
                break;
            }
            if (*found == 0x2e) {
                break;
            }
            found++;
        }
        *found = 0x2e;
        found++;
        *found = 0x47;
        found++;
        *found = 0x50;
        found++;
        *found = 0x53;
        found++;
        *found = 0;
    }
}
