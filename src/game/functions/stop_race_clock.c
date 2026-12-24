/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00487760.

extern unsigned int race_clock_stopped;
extern unsigned short race_flags;
extern unsigned int page_draw;
extern unsigned int race_clock_needs_start;
int stop_page_timer(void);
int draw_race_page(void);
int draw_race_buttons(unsigned int unused_button, int redraw);

void stop_race_clock(void)
{
    race_clock_needs_start = 0;
    if (race_clock_stopped == 0) {
        if ((race_flags & 0x100) != 0) {
            race_clock_stopped = 1;
        }
        else {
            race_clock_stopped = 0;
        }
    }
    race_flags = race_flags & 0xfeff;
    stop_page_timer();
    if (page_draw == draw_race_page) {
        draw_race_buttons(0, 1);
    }
}
