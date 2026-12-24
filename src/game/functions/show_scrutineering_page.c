/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a77e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "network_state.h"
#include "result.h"
#include "car.h"
#include "team.h"
#include "message_type.h"

typedef int code();

extern unsigned int dde_queue_place;
extern int packet_count;
extern unsigned char scrutineer_picture_shown;
extern int page_choice_1;
extern int control_pictures;
extern int page_button_pictures;
extern unsigned int main_window;
extern unsigned int scratch_buffer;
extern int active_control;
extern unsigned char dde_is_ready;
extern unsigned int dde_queue_length;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int no_key_action();
int call_after(int callback, int milliseconds);
int start_page_timer(int callback, int rate);
int open_page(int draw, int handler, int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page_busy(int flags);
int disable_control(int control);
int fade_to_black(code *callback);
int draw_scrutineering_page(void);
int draw_next_scrutineer(void);
int scrutineering_page_action(void);
int play_commentary(int kind, unsigned int flags, int phrase, int value_1, int value_2, int value_3, int value_4);
int close_windows(void);
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int wait_for_network(int timeout);
int send_packet_251();
int set_window_title(int mode);

void show_scrutineering_page(void)
{
    int loop_j;
    int the_packet[7];
    int the_third_car;
    int this_second_car;
    int first_car;
    int page_2[4];

    close_windows();
    set_window_title(0);
    page_choice_1 = 0;
    scrutineer_picture_shown = 0;
    load_file("scruit.edy", scratch_buffer, 0x6270);
    GetSystemMenu(main_window, 1);
    control_pictures = page_button_pictures;
    load_file("general.edy", control_pictures, 0x14a0);
    fade_to_black((void *)no_key_action);
    open_page((void *)draw_scrutineering_page, (void *)scrutineering_page_action, (void *)no_key_action);
    add_control(2, "", 0x23a, 0x199, 2, 0x400d, 1, 7, 0);
    if (network.mode != 0) {
        disable_control(1);
        packet_count = 0;
        dde_queue_place = 0;
        dde_queue_length = dde_queue_place;
        dde_is_ready = 1;
    }
    show_page_busy(0);
    first_car = (int)race_finishers.rows[0].car;
    this_second_car = (int)race_finishers.rows[1].car;
    the_third_car = (int)race_finishers.rows[2].car;
    if ((network.mode != 0) && (network.player == 0)) {
        the_packet[0] = 0x4e;
        the_packet[1] = 0;
        the_packet[2] = 2;
        the_packet[3] = 0;
        the_packet[4] = 0;
        the_packet[5] = 0;
        the_packet[6] = 0;
        for (loop_j = 0; loop_j < network.players; loop_j = loop_j + 1) {
            if (cars[first_car].team == loop_j) {
                the_packet[2] = 2;
            }
            else if ((cars[this_second_car].team == loop_j) ||
                (cars[the_third_car].team == loop_j)) {
                the_packet[2] = 3;
            }
            else {
                the_packet[2] = 5;
            }
        }
        send_packet(MSG_COMMENTARY, 0, loop_j, 0, the_packet, 0x1c);
    }
    else {
        if (teams[cars[first_car].team].control == 1) {
            play_commentary(0x4e, 0, 2, 0, 0, 0, 0);
        }
        else if ((teams[cars[this_second_car].team].control == 1)
            || (teams[cars[the_third_car].team].control ==
            1)) {
            play_commentary(0x4e, 0, 3, 0, 0, 0, 0);
        }
        else {
            play_commentary(0x4e, 1, 5, 0, 0, 0, 0);
        }
    }
    wait_for_network(2000);
    if ((network.mode != 0) && (network.player == 0)) {
        wait_for_network(5000);
    }
    start_page_timer((void *)draw_next_scrutineer, 5);
    if (network.mode != 0) {
        if (network.player == 0) {
            page_2[0] = PAGE_SCRUTINEERING;
            page_2[1] = (int)race_finishers.rows[0].car;
            page_2[2] = (int)race_finishers.rows[1].car;
            page_2[3] = (int)race_finishers.rows[2].car;
            send_packet(MSG_SHOW_PAGE, 0, TO_OTHERS, 0, page_2, 0x10);
            send_packet_251();
            active_control = 1;
            call_after((void *)scrutineering_page_action, 5000);
        }
        goto timer_done;
    }
    call_after((void *)scrutineering_page_action, 10000);
timer_done:
    ;
}
