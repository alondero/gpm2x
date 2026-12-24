/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00519640.

extern int flag_picture;
int draw_picture();

void draw_race_flag()
{
    draw_picture(0, 6, 0x37, 0x40, 0x20, &flag_picture);
}
