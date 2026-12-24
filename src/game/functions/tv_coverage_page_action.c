/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00526520.

#include "network_state.h"
#include "control.h"
#include "car.h"
#include "message_type.h"

extern short view_follows_focus;
extern unsigned char coverage_flags[];
extern short two_cars_view_on;
extern char session_started;
extern char ui_mode;
extern int panel_control;
extern int active_control;
extern int draw_control();
extern int dim_control();
extern int set_controls_on();
extern int open_race_page();
extern int resume_race_clock();
extern int send_packet();
extern int set_cursor();
extern int draw_view_car();
extern int show_pick_focus_car_panel();
extern int open_two_cars_page();
extern int send_go_on();

void tv_coverage_page_action(void)
{
    int the_car;
    int other_team;
    int i;
    int the_picture;
    int the_control_value;
    int player;

    switch (active_control) {
        return;
    case 1:
        send_go_on();
        if (network.mode != 0) {
            send_packet(MSG_COVERAGE, 0, TO_HOST, 0, (int)coverage_flags, 0x27);
            dim_control(1, 1);
            set_cursor(0x7f02);
        }
        if (two_cars_view_on != 0) {
            open_two_cars_page();
        }
        else {
            open_race_page();
            if (session_started == 1) {
                resume_race_clock();
            }
        }
        return;
    default:
        if (ui_mode == 0xa) {
            the_control_value = panel_controls[panel_control].value;
        }
        else {
            the_control_value = page_controls[active_control].value;
        }
        switch (the_control_value) {
        case -2:
            view_follows_focus = 1;
            set_controls_on(active_control, active_control, 1, 1);
            set_controls_on(active_control + 1, active_control + 1, 0, 1);
            draw_control(active_control, 0);
            draw_control(active_control + 1, 0);
            draw_view_car(1);
            break;
        case -3:
            view_follows_focus = 0;
            set_controls_on(active_control - 1, active_control - 1, 0, 1);
            set_controls_on(active_control, active_control, 1, 1);
            draw_control(active_control, 0);
            draw_control(active_control - 1, 0);
            draw_view_car(1);
            break;
        case -4:
            show_pick_focus_car_panel();
            break;
        default:
            the_car = the_control_value / 0xff;
            other_team = cars[the_car].team;
            player = the_control_value & 0xff;
            if (player == 3) {
                if (page_controls[active_control].picture == 0x63) {
                    the_picture = 0xb;
                    coverage_flags[the_car] = 0;
                }
                else {
                    the_picture = 0xd;
                    coverage_flags[the_car] = 0xff;
                }
                for (i = 1; i <= 3; i++) {
                    page_controls[active_control - i].pressed_picture = the_picture - 1;
                    page_controls[active_control - i].picture = the_picture;
                    draw_control(active_control - i, 0);
                }
            }
            else {
                coverage_flags[the_car] = coverage_flags[the_car] ^ 1 << (char)player;
            }
            if ((the_control_value & 0xff) == 3) {
                the_picture += 0x56;
            }
            else {
                the_picture = page_controls[active_control].picture;
                if (the_picture == 0xb) {
                    the_picture = 0xd;
                }
                else {
                    the_picture = 0xb;
                }
            }
            page_controls[active_control].pressed_picture = the_picture - 1;
            page_controls[active_control].picture = the_picture;
            draw_control(active_control, 0);
            break;
        }
    case 0:
        ;
    }
}
