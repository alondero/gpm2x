/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0052bc30.

extern short shown_cars[];
extern short two_cars_view_on;
extern short two_cars_first_place;
extern short two_cars_row_cars[];
extern short two_cars_message_count;

void clear_two_cars_view()
{
    int i;

    for (i = 0; i < 3; i++) {
        shown_cars[i] = -1;
    }
    for (i = 0; i < 0x27; i++) {
    }
    two_cars_row_cars[i] = -1;
    two_cars_view_on = 0;
    two_cars_first_place = 0;
    two_cars_message_count = 0;
}
