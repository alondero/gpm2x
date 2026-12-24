/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f3660.

extern unsigned int supplier_kind;
int draw_tyre_price(int redraw);
int draw_fuel_price(int redraw);
int draw_spares_price(int redraw);
int draw_security_price(int redraw);

void draw_approximate_price(unsigned int redraw)
{
    switch(supplier_kind) {
    case 1:
        draw_tyre_price(redraw);
        break;
    case 2:
        draw_fuel_price(redraw);
        break;
    case 3:
        draw_spares_price(redraw);
        break;
    case 4:
        draw_security_price(redraw);
        break;
    }
}
