/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d38a0.

extern unsigned int page_choice_1;
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);

void show_developer_row(int team, int redraw)
{
    int val;

    switch (page_choice_1) {
    case 3:
        if (team == 10) {
            val = 0x12;
        }
        else {
            val = 9;
        }
        break;
    case 4:
        val = 0x14;
        break;
    case 2:
        val = 0;
        break;
    }
    if (redraw != 0) {
        show_area(0x172, team * 0x14 + 0x50, 100, 0x10);
    }
}
