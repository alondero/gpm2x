/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004555a0.

int draw_department_bar();

void draw_mechanics_bar(int x, int y, int redraw)
{
    draw_department_bar(2, x, y, redraw, 1);
}
