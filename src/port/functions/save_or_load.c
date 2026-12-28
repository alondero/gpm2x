/* Replaces src/game/functions/save_or_load.c.
 *
 * Changed: changes to a drive only if it is one from A to Z. The original never sets drive_before_save or
 * drive_before_load, and the C runtime of 1996 only failed _chdrive for such a number; the runtime of today ends the game
 * for an invalid parameter.
 * With the option modern_career, a game that is saved outside a network game is a modern save (src/port/career.c). Such a
 * save can be loaded unless the option original is on. In a network game the file goes to the other players, so it stays in
 * the format of 1996.
 * With the option livery_editor, the liveries of the player's own are kept in a file beside the saved game
 * (src/port/livery.c). A network game does not share them.
 */

#include "../../modern/save.h"
#include "../../platform/options.h"
#include "../career.h"
#include "../livery.h"
#include "network_state.h"
#include "text.h"
#include "message_type.h"

extern char last_custom_file_name[];
extern char app_title[];
extern char last_file_name[];
extern int file_dialog_name;
extern char chosen_short_name[];
extern int drive_before_save;
extern int drive_before_load;
extern short loaded_game_is_networked;
extern char session_type[];
extern short two_cars_view_on;
extern char text_buffer[];
extern char game_folder[];
extern char title_buffer[];
extern int game_drive;
extern char ui_mode;
extern int main_window;
extern int app_instance;
extern char wanted_file_name[];
extern int network_load_is_expected;
extern int close_panel();
extern int stop_game_timer();
extern int restart_timers();
extern int load_team_logo();
extern int show_message();
extern int stop_race_clock();
extern int choose_track();
extern int resume_saved_session();
extern int set_file_filters();
extern int ask_open_name();
extern int ask_save_name();
extern int read_save_file();
extern int write_save_file();
extern int add_gps_extension();
extern int compress_file();
extern int expand_file();
extern int close_windows();
extern int send_packet();
extern int set_cursor();
extern int send_save_choice();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int _chdir();
extern int _chdrive();
extern int sprintf();
extern int strcmp();
extern int strcpy();
extern int strrchr();

static void change_drive(int drive)
{
    if (drive >= 1 && drive <= 26) {
        _chdrive(drive);
    }
}

int save_or_load(int mode, char *name)
{
    char *found_l;
    char text[200];
    int the_result;
    char this_text[200];
    int show_errors;
    int session;
    int flag_a;
    int is_modern = 0;
    char why[WHY_SIZE] = ""; /* what the modern save says about a failure */

    the_result = 4;
    show_errors = 0;
    session = *(unsigned char *)session_type;
    flag_a = 1;
    stop_game_timer();
    if (*(unsigned char *)session_type != 0 && mode == 1) {
        mode = 0x80;
    }
    if (mode == 9 || mode == 0x400) {
        flag_a = 0;
        mode = 8;
    }
    add_gps_extension(last_file_name);
    if (strcmp(last_file_name, "none") == 0) {
        sprintf((int)text, "%s\\savegame", (int)game_folder);
    }
    else {
        strcpy((int)text, last_file_name);
        if (strrchr((int)text, 0x5c) != 0) {
            found_l = (char *)strrchr((int)text, 0x5c);
            *found_l = 0;
        }
    }
    _chdir((int)text);
    change_drive(drive_before_save);
    if (name == 0 || *name == 0) {
        show_errors = 1;
        switch (mode) {
        case 1:
        case 4:
        case 8:
        case 0x20:
        case 0x40:
        case 0x80:
            change_drive(drive_before_save);
            _chdir(last_file_name);
            if (strcmp(last_file_name, "none") == 0) {
                strcpy((int)wanted_file_name, "*.gps");
                _chdir("\\savegame");
            }
            else {
                strcpy((int)wanted_file_name, last_file_name);
            }
            break;
        case 2:
        case 0x10:
            change_drive(drive_before_load);
            _chdir(last_custom_file_name);
            strcpy((int)wanted_file_name, last_custom_file_name);
            break;
        case 0x100:
        case 0x200:
            strcpy((int)wanted_file_name, "*.csu");
            break;
        }
    }
    else {
        strcpy((int)wanted_file_name, name);
    }
    if (mode == 4) {
        if (strcmp(last_file_name, "none") != 0) {
            show_errors = 0;
        }
        else {
            show_errors = 1;
        }
    }
    set_file_filters(main_window, mode);
    if (show_errors == 1) {
        switch (mode) {
        case 1:
        case 2:
        case 4:
        case 0x40:
        case 0x80:
        case 0x100:
            if (ask_save_name(main_window, (int)wanted_file_name, (int)chosen_short_name) == 0) {
                mode = 0;
            }
            else {
                strcpy((int)wanted_file_name, file_dialog_name);
            }
            break;
        case 8:
        case 0x10:
        case 0x20:
        case 0x200:
            if (ask_open_name(main_window, (int)wanted_file_name, (int)chosen_short_name) == 0) {
                mode = 0;
            }
            else {
                strcpy((int)wanted_file_name, file_dialog_name);
            }
            break;
        }
    }
    switch (mode) {
    case 1:
    case 4:
    case 0x80:
        sprintf((int)this_text, "%s\\squash.sss", (int)game_folder);
        the_result = write_save_file((int)this_text, mode, show_errors);
        if (the_result == 0) {
            if (option(OPTION_MODERN_CAREER) && network.mode == 0) {
                the_result = !career_save(wanted_file_name, this_text, why);
            }
            else if (compress_file((int)this_text, (int)wanted_file_name) == 0) {
                the_result = 1;
            }
            else {
                the_result = 0;
            }
        }
        if (the_result == 0 && show_errors != 0) {
            strcpy(last_file_name, (int)wanted_file_name);
        }
        if (show_errors == 1 || mode == 4) {
            if (the_result == 0) {
                show_message(main_window, load_text(0x2409), load_title(0x1175), 0);
            }
            else {
                show_message(main_window, why[0] != 0 ? (int)why : load_text(0x240a), load_title(0x1175), 0);
            }
            if (mode == 4) {
                mode = 1;
            }
        }
        break;
    case 2:
    case 0x40:
    case 0x100:
        the_result = write_save_file((int)wanted_file_name, mode, show_errors);
        if (show_errors == 1 || mode == 4) {
            if (the_result == 0) {
                show_message(main_window, load_text(0x2409), load_title(0x1175), 0);
            }
            else {
                show_message(main_window, load_text(0x240a), load_title(0x1175), 0);
            }
            if (mode == 4) {
                mode = 1;
            }
        }
        break;
    case 8:
        sprintf((int)this_text, "%s\\squash.sss", (int)game_folder);
        is_modern = !option(OPTION_ORIGINAL) && is_modern_save(wanted_file_name);
        if (is_modern) {
            the_result = career_open(wanted_file_name, this_text, why);
            if (the_result == 0) {
                show_message(main_window, (int)why, app_title, 0);
                the_result = 2;
                break;
            }
        }
        else {
            the_result = expand_file((int)wanted_file_name, (int)this_text);
        }
        if (the_result != 0) {
            the_result = read_save_file((int)this_text, mode, show_errors);
            if (the_result == 0) {
                career_loaded(is_modern);
                if (ui_mode == 0xa) {
                    close_panel(4);
                }
                if (show_errors != 0) {
                    strcpy(last_file_name, (int)wanted_file_name);
                }
            }
            else {
                if ((loaded_game_is_networked == 0 && network.mode == 0) || (loaded_game_is_networked == 1 && network.mode != 0)) {
                    show_message(main_window, load_text(0x17b3), load_title(0x17b4), 0);
                }
            }
        }
        break;
    case 0x10:
    case 0x20:
    case 0x200:
        the_result = read_save_file((int)wanted_file_name, mode, show_errors);
        break;
    }
    if (the_result == 0 && network.mode == 0) {
        if (mode == 1 || mode == 4 || mode == 0x80) {
            livery_sidecar_save(wanted_file_name);
        }
        else if (mode == 8) {
            livery_sidecar_load(wanted_file_name);
        }
    }
    change_drive(game_drive);
    _chdir((int)game_folder);
    if (mode == 8) {
        load_team_logo();
    }
    if (the_result == 0 && mode == 8 && flag_a != 0) {
        close_windows();
        set_cursor(0x7f00);
        if (*(unsigned char *)session_type != 0) {
            choose_track();
        }
        if (network.mode != 0 && network.player == 0) {
            send_packet(MSG_LOAD_IS_COMING, 0, TO_OTHERS, 0, (int)session_type, 1);
        }
        resume_saved_session();
        if (network.mode != 0 && network.mode == 2 && *(unsigned char *)session_type != 0 && two_cars_view_on != 0) {
            stop_race_clock();
        }
        if (network.mode == 0) {
            show_message(main_window, load_text(0x3b86), app_title, 0);
        }
    }
    if (mode == 1 || mode == 4 || mode == 0x80 || mode == 0) {
        if (network.mode != 0 && network.player == 0 && network.mode == 2 && the_result == 0 && show_errors != 0) {
            send_save_choice(TO_OTHERS, 1, 0, 0);
        }
        restart_timers();
    }
    network_load_is_expected = 0;
    change_drive(drive_before_save);
    _chdir((int)game_folder);
    return the_result;
}
