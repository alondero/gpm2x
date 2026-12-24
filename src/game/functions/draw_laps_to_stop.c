/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005144a0.

extern char text_colour;
extern int page_choice_3;
void restore_area();
int laps_to_next_stop();
int sprintf();
void draw_text();
void show_area();

void draw_laps_to_stop(int redraw)
{
    int the_value;
    char the_text[100];

    if (redraw != 0) {
        restore_area(0xfb, 0x72, 0x16, 0x10);
    }
    text_colour = 0xb;
    the_value = laps_to_next_stop(page_choice_3);
    sprintf(the_text, "%d", the_value);
    draw_text(the_text, 0xfb, 0x72, 0);
    if (redraw != 0) {
        show_area(0xfb, 0x72, 0x16, 0x10);
    }
}
