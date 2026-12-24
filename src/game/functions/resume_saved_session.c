/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004accc0.

typedef int code();

extern short race_screen;
extern short race_team;
extern unsigned int race_buttons_held;
extern short race_view_on;
extern unsigned char session_type;
extern short two_cars_view_on;
extern short race_seat;
extern int control_pictures;
extern int page_button_pictures;
extern char team_bar_shown;
extern unsigned int sending_all_pit_stops;
extern int session_was_resumed;
int no_key_action();
int show_main_page(void);
int palette_is_black(void);
int load_backdrop(char *name, int flags);
int load_icon_bar();
int load_large_buttons();
int open_race_page(void);
int load_track_picture(int show);
int load_race_track(void);
int fade_to_black(code *callback);
int free_track_pictures(void);
int free_race_cars(void);
int show_qualifying_times_page(int busy);
int show_failed_to_qualify_page();
int finish_qualifying(void);
int close_windows(void);
int show_race_order_page();
int show_start_lights_page(void);
int focus_on_players();
int show_pit_stops(int team, int seat, int b);
int load_race_pictures();
int remove_system_menu();
int add_system_menu(void);
int open_two_cars_page();

void resume_saved_session(void)
{
    if (session_type != 0) {
        fade_to_black((void *)no_key_action);
        control_pictures = page_button_pictures;
        load_race_pictures();
        load_race_track();
        load_track_picture(1);
        race_buttons_held = 0;
        focus_on_players();
        switch(race_screen) {
        case 1:
            show_start_lights_page();
            break;
        case 3:
            race_view_on = 1;
            sending_all_pit_stops = 1;
            session_was_resumed = 1;
            show_pit_stops((int)race_team, (int)race_seat, 1);
            load_backdrop("dumgame.pcx", 0x104);
            break;
        case 5:
            show_qualifying_times_page(0);
            finish_qualifying();
            load_backdrop("dumgame.pcx", 0x104);
            break;
        case 6:
            show_failed_to_qualify_page();
            load_backdrop("dumgame.pcx", 0x104);
            break;
        case 4:
            show_race_order_page();
            load_backdrop("dumgame.pcx", 0x104);
            break;
        case 2:
            if (two_cars_view_on != 0) {
                open_two_cars_page();
                load_backdrop("dumrace.pcx", 0x104);
            }
            else {
                open_race_page();
                load_backdrop("dumrace.pcx", 0x104);
            }
            break;
        case 7:
            open_two_cars_page();
            load_backdrop("dumgame.pcx", 0x104);
            break;
        }
        (*(unsigned char *)((char *)&team_bar_shown)) = 0;
        add_system_menu();
    }
    else {
        close_windows();
        free_race_cars();
        free_track_pictures();
        remove_system_menu();
        if (palette_is_black() != 0) {
            fade_to_black((void *)no_key_action);
        }
        load_large_buttons();
        load_icon_bar();
        show_main_page();
        load_backdrop("dumgame.pcx", 0x104);
    }
}
