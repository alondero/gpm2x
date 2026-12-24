/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f9bd0.

extern char debug_kind_names[11][20];

int debug_kind_name(int kind)
{
    switch (kind) {
    case 1:
        return (int)(debug_kind_names[0]);
    case 2:
        return (int)(debug_kind_names[1]);
    case 4:
        return (int)(debug_kind_names[2]);
    case 8:
        return (int)(debug_kind_names[3]);
    case 0x10:
        return (int)(debug_kind_names[4]);
    case 0x20:
        return (int)(debug_kind_names[5]);
    case 0x40:
        return (int)(debug_kind_names[6]);
    case 0x80:
        return (int)(debug_kind_names[7]);
    case 0x100:
        return (int)(debug_kind_names[8]);
    case 0x200:
        return (int)(debug_kind_names[9]);
    default:
        if ((kind & 0x1c) != 0) {
            return (int)(debug_kind_names[10]);
        }
    }
}
