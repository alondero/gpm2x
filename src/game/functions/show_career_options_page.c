/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0043b8a0.

#define WIN32_LEAN_AND_MEAN
#define DragAcceptFiles DragAcceptFiles_hidden
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef DragAcceptFiles
#undef strcat
#undef strcpy
#include "text.h"
#include "settings.h"

extern unsigned char new_game_is_open;
extern unsigned char unsaved_changes;
extern unsigned char text_buffer[];
extern unsigned int main_window;
extern unsigned int app_instance;
extern unsigned int open_message_box;
extern unsigned short game_difficulty;
int __stdcall DragAcceptFiles(int, int);
int load_command_line_save(void);
int reset_team_choices(void);
int load_backdrop(char *name, unsigned int flags);
int load_icon_bar(void);
int reset_game_data(void);
int FUN_0043bc70(void);
int draw_career_options_page(void);
int career_options_page_action(void);
int set_currency_symbols(void);
int stop_time_limit(void);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int show_page(unsigned int flags);
int free_track_pictures(void);
int free_race_cars(void);
int random_music(void);
int close_windows(void);
int store_window(int window, unsigned int handle);
unsigned int tell_players_leaving(void);
int close_notice(void);
HCURSOR set_cursor(LPCSTR cursor_id);
int release_input(void);
int clear_waiting_cursor(void);
int set_window_title(int mode);
int strcat();
int strcpy();

void show_career_options_page(void)
{
    char this_text[200];
    int c;
    int b;

    tell_players_leaving();
    close_notice();
    set_window_title(0);
    if (open_message_box != (HWND)0x0) {
        DestroyWindow(open_message_box);
    }
    new_game_is_open = 1;
    stop_time_limit();
    close_windows();
    clear_waiting_cursor();
    release_input();
    game_difficulty = 0;
    unsaved_changes = 0;
    reset_team_choices();
    reset_game_data();
    set_currency_symbols();
    load_icon_bar();
    free_race_cars();
    free_track_pictures();
    set_cursor(0x7f00);
    DragAcceptFiles(main_window, 1);
    load_backdrop("dumgame.pcx", 0x104);
    if (load_command_line_save() != 0) {
    }
    else {
        load_backdrop(settings.main_picture_file, 4);
        open_page(draw_career_options_page, career_options_page_action, FUN_0043bc70);
        b = 0x22;
        c = 0x46;
        c = c + 8;
        c = c + 0x23;
        add_control(1, load_text(0x1130), b, c, 6, 0x71, 1, 0, 0);
        c = c + 0xe;
        c = c + 0x23;
        add_control(2, load_text(0x113c), b, c, 6, 0x6c, 1, 0, 0);
        c = c + 0x23;
        add_control(3, load_text(0x113d), b, c, 6, 0x73, 1, 0, 0);
        c = c + 0x23;
        add_control(5, load_text(0x3a9f), b, c, 6, 0x6b, 4, 0, 0);
        c = c + 0xe;
        c = c + 0x23;
        add_control(2, load_text(0x1131), b, c, 6, 0x6c, 2, 0, 0);
        store_window(0, main_window);
        show_page(0);
        random_music();
        strcpy(this_text, "talk\\1.wav");
        strcat(this_text, "!talk\\2.wav");
        strcat(this_text, "!talk\\3.wav");
        strcat(this_text, "!talk\\4.wav!");
    }
}
