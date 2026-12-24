/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004428c0.

int draw_chosen_circuit();
int draw_circuit_details();

void redraw_circuit(int redraw)
{
    draw_chosen_circuit(redraw);
    draw_circuit_details(redraw);
}
