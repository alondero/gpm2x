/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050b100.

#include "network_state.h"
#include "car.h"
#include "message_type.h"
#include "settings.h"

extern char no_key_action[];
extern char draw_start_lights_page[];
extern char light_next_start_light[];
extern char start_lights_page_action[];
extern short race_screen;
extern short race_page_was_shown;
extern int session_over_ticks;
extern short ticks_between_cars;
extern short ticks_to_next_car;
extern short qualifying_is_over;
extern int start_lights_lit;
extern char car_setup_kept;
extern short race_view_on;
extern unsigned char session_type;
extern unsigned short race_flags;
extern short kept_ticks_between_cars;
extern int control_pictures;
extern int page_button_pictures;
extern int main_window;
extern int graphics_buffer;
extern int control_count;
struct block_12 { char bytes[12]; };
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int load_file();
extern int start_page_timer();
extern int open_page();
extern int add_control();
extern int show_page();
extern int disable_control();
extern int prepare_session();
extern int take_grid_positions();
extern int play_music();
extern int store_window();
extern int send_packet();
extern int begin_session();
extern int set_session_started();
extern int show_race_order_page();
extern int show_after_session();
extern int fit_session_tyres();
extern int remove_system_menu();

void show_start_lights_page(void)
{
    int car_2;
    char other_name[12];
    char the_buffer[8];
    unsigned char session_type_2;
    struct {
        int page;
        int session_type;
    } page_packet;

    race_view_on = 1;
    session_over_ticks = 0;
    ticks_between_cars = kept_ticks_between_cars;
    ticks_to_next_car = ticks_between_cars;
    prepare_session();
    for (car_2 = 0; car_2 < 0x27; car_2++) {
        if (cars[car_2].status < STATUS_NOT_RUNNING) {
            cars[car_2].status = (char)session_type;
        }
    }
    if ((settings.stages_to_play >> session_type - 1 & 1) != 0) {
        *(struct block_12 *)other_name = *(struct block_12 *)"pgmfont.edy";
        memset(the_buffer, 0, 8);
        load_file((int)other_name, graphics_buffer, 0x2e40);
        load_file("stlites.edy", graphics_buffer + 0x4e20, 0x1a40);
        if (session_type == 5) {
            play_music(0x2f, 0);
        }
        if (network.mode != 0 && network.player == 0 && (race_flags & 8) == 0) {
            page_packet.page = PAGE_START_LIGHTS;
            page_packet.session_type = session_type;
            send_packet(MSG_SHOW_PAGE, 0, TO_OTHERS, 0, (int)&page_packet.page, 8);
        }
        control_pictures = page_button_pictures;
        race_page_was_shown = 0;
        race_screen = 1;
        if (network.mode != 0 && network.mode == 2) {
            remove_system_menu();
        }
        open_page((int)draw_start_lights_page, (int)start_lights_page_action, (int)no_key_action);
        add_control(0, "", 0x23a, 0x199, 0, 0x400d, 0, 7, 0);
        if (network.mode != 0 && network.player != 0) {
            disable_control(control_count - 1);
        }
        show_page(0);
        store_window(0, main_window);
        if (session_type == 5) {
            start_lights_lit = 0;
            start_page_timer((int)light_next_start_light, 2);
        }
    }
    else {
        fit_session_tyres();
        if (session_type == 2) {
        }
        else {
            if (qualifying_is_over != 0 && session_type >= 2) {
                qualifying_is_over = 0;
                session_type--;
            }
            set_session_started(0);
            session_type_2 = (char)session_type;
            session_type++;
            if (session_type_2 >= 5) {
                show_after_session();
            }
            else {
                if (session_type == 4) {
                    take_grid_positions();
                    if (((unsigned int)settings.stages_to_play >> 4 & 1) != 0 || ((unsigned int)settings.stages_to_play >> 3 & 1) != 0) {
                        show_race_order_page();
                        car_setup_kept = 1;
                    }
                    else {
                        begin_session(0);
                    }
                }
                else {
                    begin_session(0);
                }
            }
        }
    }
}
