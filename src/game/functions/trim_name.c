/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00477ad0.

int strcpy();
int strlen();

char * trim_name(char *name, char *trimmed)
{
    int last;

    last = strlen(name) - 1;
    strcpy(trimmed, name);
    while (last >= 0) {
        if (trimmed[last] == ' ') {
            trimmed[last] = 0;
            last = last - 1;
        }
        else {
            last = -1;
        }
    }
    return trimmed;
}
