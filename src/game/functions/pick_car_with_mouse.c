/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00485500.

#include "network_state.h"
#include "car.h"
#include "message_type.h"

extern short car_count;
extern char picking_car_on_track;
extern int active_control;
extern char track_clicks;
char mouse_is_inside(int left, int top, int right, int bottom);
int show_race_page(void);
void show_page(int flags);
int draw_pick_car_on_track_page(void);
int show_car_details_panel(unsigned int car);
unsigned int car_is_drawn(int car);
int resume_race_clock(void);
int restore_window(int window);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);

void pick_car_with_mouse(void)
{
    int the_index;
    struct {
        int page;
        int value;
    } page_packet;

    switch (active_control) {
    case 1:
        for (the_index = (int)car_count - 1; the_index >= 0; the_index = the_index - 1) {
            if (car_is_drawn(the_index) != 0) {
                if (mouse_is_inside(cars[the_index].x - 1,
                    cars[the_index].y - 1,
                    cars[the_index].x + 0x11,
                    cars[the_index].y + 0xc) != 0) {
                    show_car_details_panel(the_index);
                    break;
                }
            }
        }
        break;
        track_clicks++;
        if ((int)(char)track_clicks >= 2) {
            track_clicks = 0;
        }
        draw_pick_car_on_track_page();
        show_page(0);
        break;
    default:
        picking_car_on_track = 0;
        if (network.mode != 0) {
            page_packet.page = PAGE_GO_ON;
            page_packet.value = 0;
            send_packet(MSG_SHOW_PAGE, 0, TO_OTHERS, 0, &page_packet.page, 8);
        }
        show_race_page();
        restore_window(0);
        resume_race_clock();
        break;
    }
}
