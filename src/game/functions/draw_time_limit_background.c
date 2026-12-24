/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004488f0.

void load_file();
void draw_picture();

void draw_time_limit_background()
{
    char pictures[1680];

    load_file("timearea.edy", pictures, 0x690);
    draw_picture(0, 0xf5, 0, 0x50, 0x15, pictures);
}
