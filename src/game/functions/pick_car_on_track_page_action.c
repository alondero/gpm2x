/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00485330.

#include "network_state.h"
#include "control.h"
#include "message_type.h"

extern int race_list_owner;
extern unsigned char picking_car_on_track;
extern int page_event;
extern unsigned char player_team;
extern char ui_mode;
extern unsigned char page_background;
extern int panel_control;
extern unsigned int panel_event;
extern int active_control;
extern unsigned int shown_car;
int restore_screen();
int show_area(int x, int y, int width, int height);
int show_race_page(void);
int draw_car_details_panel(void);
int resume_race_clock(void);
int redraw_window(int window);
int find_window(int kind);
int restore_window(int window);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int send_go_on();

void pick_car_on_track_page_action(void)
{
    int the_control_value;

    switch (active_control) {
    case 1:
        if ((network.mode != 0) && (network.player == race_list_owner)) {
            send_packet(MSG_BACK_TO_RACE, 0, TO_OTHERS, 0, &player_team, 1);
        }
        picking_car_on_track = 0;
        send_go_on();
        page_background = 0xff;
        show_race_page();
        restore_window(0);
        resume_race_clock();
        break;
    default:
        if (ui_mode == '\n') {
            the_control_value = panel_controls[panel_control].value;
        }
        else {
            the_control_value = page_controls[active_control].value;
        }
        if (event_is(1)) {
            shown_car = the_control_value;
            draw_car_details_panel();
        }
        else {
            if (event_is(3)) {
                restore_screen();
            }
        }
        show_area(0, 0, 0x280, 0x1cc);
        redraw_window(find_window(1));
        break;
    }
}
