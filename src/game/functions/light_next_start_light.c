/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050b920.

#include "network_state.h"

extern int start_lights_lit;
extern int graphics_buffer;
void draw_picture(int, int, int, int, int, int);
void show_area(int, int, int, int);
int control_is_disabled(int);
void stop_page_timer();
void call_after(int, int);
int show_race_session();

void light_next_start_light()
{
    int index;
    int positions[6] = {0, 0x1b4, 0x170, 0x130, 0xf0, 0xb0};

    start_lights_lit++;
    if (start_lights_lit <= 5) {
        draw_picture(5 - start_lights_lit, positions[start_lights_lit], 0x7c, 0x18, 0x1c,
            graphics_buffer + 0x4e20);
        show_area(positions[start_lights_lit], 0x7c, 0x18, 0x1c);
    } else if (start_lights_lit > 5) {
        if (control_is_disabled(1) != 0) {
            if (start_lights_lit > 5) {
                if (network.mode != 0 && network.player != 0) {
                } else {
                    stop_page_timer();
                    for (index = 0; index < 5; index++) {
                        draw_picture(index + 5, positions[5 - index], 0x7c, 0x18, 0x1c,
                            graphics_buffer + 0x4e20);
                    }
                    show_area(positions[5], 0x7c, positions[1] + 0x18, 0x1c);
                }
                if (network.mode != 0 && network.player != 0) {
                } else {
                    call_after((int)show_race_session, 0x2bc);
                }
            }
        } else {
            stop_page_timer();
        }
    }
}
