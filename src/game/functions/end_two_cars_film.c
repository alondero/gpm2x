/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052f3b0.

int load_backdrop();
int fill_area();
int show_area();
int show_page();
int resume_race_clock();

void end_two_cars_film()
{
    fill_area(0x115, 0x25, 0x140, 0xc8, 0xa);
    show_area(0x115, 0x25, 0x140, 0xc8);
    load_backdrop("dumgame.pcx", 0x104);
    show_page(0);
    resume_race_clock();
}
