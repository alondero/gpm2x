/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041b640.

void draw_assistant_salary();

void draw_term_values()
{
    int i;

    for (i = 1; i < 6; i++) {
        draw_assistant_salary(i, 0);
    }
}
