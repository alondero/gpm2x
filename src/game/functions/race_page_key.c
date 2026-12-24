/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00480d60.

#include "window.h"
#include "car.h"
#include "message_type.h"
#include "race_action.h"

extern char draw_race_page[];
extern short focus_car;
extern unsigned short view_follows_focus;
extern short view_car;
extern unsigned char race_speed;
extern unsigned char session_type;
extern int page_draw;
extern int pressed_key;
extern int current_window;
extern int update_race_panel();
extern int refresh_helicopter_title();
extern int draw_helicopter_view();
extern int send_packet();
extern int car_is_running();

void race_page_key(void)
{
    int car_2;
    int other_car_7;
    struct {
        int car;
        int action;
        int race_speed;
    } speed_packet;
    struct {
        int car;
        int action;
        int race_speed;
    } slower_packet;

    if (page_draw == (int)draw_race_page && current_window == 0) {
        switch (pressed_key) {
        case 0x25:
            race_speed = race_speed - 8 > 8 ? race_speed - 8 : 8;
            update_race_panel(0x20, 1);
            slower_packet.car = 0;
            slower_packet.action = ACTION_RACE_SPEED;
            slower_packet.race_speed = race_speed;
            send_packet(MSG_CAR_ACTION, 0, TO_OTHERS, 0, (int)&slower_packet.car, 0xc);
            break;
        case 0x27:
            race_speed = race_speed + 8 < 0x38 ? race_speed + 8 : 0x38;
            update_race_panel(0x20, 1);
            speed_packet.car = 0;
            speed_packet.action = ACTION_RACE_SPEED;
            speed_packet.race_speed = race_speed;
            send_packet(MSG_CAR_ACTION, 0, TO_OTHERS, 0, (int)&speed_packet.car, 0xc);
            break;
        }
    }
    else {
        if (windows[current_window].kind == 1) {
            switch (pressed_key) {
            case 0x27:
                if (view_follows_focus != 0) {
                    view_car = focus_car;
                }
                view_follows_focus = 0;
                other_car_7 = view_car;
                car_2 = other_car_7;
                do {
                    other_car_7++;
                    if (other_car_7 >= 0x27) {
                        other_car_7 = 0;
                    }
                    if (cars[other_car_7].status == session_type && car_is_running(other_car_7) != 0) {
                        goto LAB_00480f46;
                    }
                } while (other_car_7 != car_2);
            LAB_00480f46:
                ;
                view_car = other_car_7;
                refresh_helicopter_title();
                draw_helicopter_view();
                break;
            case 0x25:
                if (view_follows_focus != 0) {
                    view_car = focus_car;
                }
                view_follows_focus = 0;
                other_car_7 = view_car;
                car_2 = other_car_7;
                do {
                    if (other_car_7-- <= 0) {
                        other_car_7 = 0x26;
                    }
                    if (cars[other_car_7].status == session_type && car_is_running(other_car_7) != 0) {
                        goto LAB_00481003;
                    }
                } while (other_car_7 != car_2);
            LAB_00481003:
                ;
                view_car = other_car_7;
                refresh_helicopter_title();
                draw_helicopter_view();
                break;
            }
            pressed_key = 0;
        }
    }
}
