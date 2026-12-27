/* Replaces src/game/functions/show_race_announcement_page.c.
 *
 * Changed: with the option modern_career the career takes over what is new (src/port/career.c).
 * With the option autosave the game is saved at the start of a race weekend. The original did that for the host of
 * a network game only.
 */
#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#include <windows.h>
#undef memset
#include "network_state.h"
#include "text.h"
#include "message_type.h"
#include "settings.h"
#include "../autosave.h"
#include "../career.h"

extern unsigned char players_at_announcement;
extern unsigned char teams_received;
extern unsigned char lap_time_watchers[];
extern unsigned char car_incident;
extern unsigned char player_at_announcement;
extern unsigned short car_count;
extern unsigned short race_flags;
extern unsigned int page_choice_1;
extern short race_index;
extern unsigned int common_button_pictures;
extern unsigned char text_buffer[];
extern unsigned int control_pictures;
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned char developer_mode;
extern unsigned int control_count;
extern char app_title[];
int no_key_action(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int disable_control(int control);
int stop_go_to_race_timer(void);
int race_announcement_page_key(void);
int draw_race_announcement_page(void);
int race_announcement_page_action(void);
int allocate_race(void);
int save_or_load(int mode, char *name);
int play_music();
unsigned int send_packet();
int send_plain_race_text(unsigned int target, unsigned int handle, unsigned int first, unsigned int second, unsigned int flags);
int start_link_poll_timer(int fast);
int memset();

void show_race_announcement_page(void)
{
    int the_loop;

    the_loop = 0;
    if ((network.mode != 0) && (page_choice_1 == 0)) {
        race_flags = 0;
        memset(&player_at_announcement, 0, 4);
        allocate_race();
        stop_go_to_race_timer();
        start_link_poll_timer(1);
    }
    teams_received = 0;
    memset(&car_incident, 0, 0x27);
    car_count = 0;
    control_pictures = common_button_pictures;
    if (page_choice_1 == 0) {
        if ((race_index & 1) != 0) {
            play_music(5, 0);
        }
        else {
            play_music(6, 0);
        }
    }
    players_at_announcement = 1;
    if (developer_mode != 0) {
        open_page(draw_race_announcement_page, race_announcement_page_action, race_announcement_page_key);
    }
    else {
        open_page(draw_race_announcement_page, race_announcement_page_action, no_key_action);
    }
    if (((network.mode != 0) && (network.player != 0)) && (page_choice_1 == 0)) {
        show_page(0);
        send_packet(MSG_AT_ANNOUNCEMENT, 0, TO_HOST, 0, &page_choice_1, 1);
    }
    else {
        add_control(0, "", 0x23a, 0x199, 2, 0x400d, 1, 5, 0);
        if (page_choice_1 == 0) {
            add_control(0, "", 500, 0x199, 2, 0x401b, 1, 9, 0);
            if (network.mode != 0) {
                disable_control(control_count - 1);
                disable_control(control_count - 2);
            }
            for (the_loop = 0; the_loop < 5; the_loop = the_loop + 1) {
                add_control(0, "", ((the_loop < 3) - 1 & 0xb8) + 0x88, (the_loop >= 3 ? (the_loop - 3) * 0x30 + 0xdc : the_loop * 0x30 + 0xdc), 0x3c,
                    0, 0, ((((unsigned int)(((int)(unsigned int)settings.stages_to_play >> (char)the_loop) & 1U) < 1) ? -1 : 0) & 0xfffffffe) + 3, 0);
            }
        }
        show_page(0);
        if (((network.mode != 0) && (network.player == 0)) && (page_choice_1 == 0)) {
            save_or_load(1, "Backup.Gps");
            send_plain_race_text(0xfe, main_window, load_text(0x3b4d), app_title, 0);
            for (the_loop = 0; the_loop < 8; the_loop = the_loop + 1) {
                lap_time_watchers[the_loop] = 0;
            }
        }
        if (network.mode == 0 && page_choice_1 == 0) {
            career_refresh(); /* the calendar of this season, which the game replaces after the last race */
            autosave();
        }
    }
}
