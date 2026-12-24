/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004af1d0.

#include "text.h"
#include "driver.h"
#include "engine.h"
#include "staff.h"
#include "network_state.h"
#include "team.h"
#include "network.h"
#include "message_type.h"

extern char loaded_file_header[];
extern int loading_link_game;
extern char mechanic_names[];
extern char team_names[];
extern int main_window;
extern int app_instance;
extern short loaded_game_is_networked;
extern char designer_names[];
extern char driver_names[];
extern char text_buffer[];
extern char commercial_manager_names[];
extern char points_for_place[];
extern char manufacturer_names[];
extern char title_buffer[];
extern char engine_names[];
extern char currency_choice[];
extern char engineer_names[];
extern char manager_names[];
extern int set_engine_acceleration();
extern int log_players();
extern int show_message();
extern int read_names();
extern int swap_teams();
extern int send_packet();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int memcpy();
extern int sprintf();
extern int strcat();
extern int strcmp();
extern int strcpy();
extern int strncmp();

int read_link_game(int file)
{
    char text_9[252];
    int this_name_found[4];
    int new_places_2[4];
    char buffer[280];
    short data_p;
    short size_9;
    int p;
    short the_format;
    char player_name_6[52];
    short c;

    size_9 = 0xe;
    _lread(file, (int)text_9, size_9);
    if (strncmp((int)text_9, "GPM: v2.00-XX", 5) != 0) {
        show_message(main_window, load_text(0x17b3), load_title(0x17b4), 0);
        return 0;
    }
    else {
        strcpy((int)loaded_file_header, (int)text_9);
        _lread(file, (int)&c, 2);
        _lread(file, (int)&the_format, 2);
        _lread(file, (int)&c, 2);
        data_p = c;
        _lread(file, (int)&size_9, 2);
        if (c != 0) {
            loaded_game_is_networked = 1;
            sprintf((int)text_9, load_text(0x3b16), size_9, load_title(0x3b1b));
            if (network.mode == c && network.players == size_9) {
                strcat((int)text_9, load_text(0x3b1e));
            }
            else {
                strcat((int)text_9, load_text(0x3b1f));
                show_message(main_window, (int)text_9, load_title(0x3b17), 0);
                return 0;
            }
        }
        memcpy((int)buffer, (int)link_machines, 0x118);
        for (c = 0; c < 4; c++) {
            this_name_found[c] = 0;
        }
        for (c = 0; c < 4; c++) {
            _lread(file, (int)player_name_6, 0x14);
            new_places_2[c] = -1;
            for (p = 0; network.players > p; p++) {
                if (strcmp((int)player_name_6, (int)(link_machines[p].name)) == 0) {
                    new_places_2[c] = p;
                    this_name_found[p] = 1;
                }
            }
        }
        if (network.player == 0 && network.players >= 3) {
            if (the_format == 0) {
                for (c = 0; c < 4; c++) {
                    new_places_2[c] = -1;
                    this_name_found[c] = 0;
                }
            }
            for (c = 0; network.players > c; c++) {
                if (new_places_2[c] == -1) {
                    for (p = 0; network.players > p; p++) {
                        if (this_name_found[p] == 0) {
                            new_places_2[c] = p;
                            this_name_found[p] = 1;
                            break;
                        }
                    }
                }
            }
        }
        loaded_game_is_networked = 0;
        if (network.mode != 0 && data_p == 0) {
            if (show_message(main_window, load_text(0x3b1c), load_title(0x3b17), 4) == 7) {
                return 0;
            }
            send_packet(MSG_LOAD_FAILED, 0, TO_OTHERS, 0, (int)&data_p, 2);
        }
        _lread(file, (int)teams, 0xca90);
        _lread(file, (int)drivers, 0x3504);
        _lread(file, (int)currency_choice, 0xc);
        _lread(file, (int)points_for_place, 0x2c);
        _lread(file, (int)team_names, 0x118);
        _lread(file, (int)driver_names, 0x67b);
        _lread(file, (int)designer_names, 0x294);
        _lread(file, (int)engineer_names, 0x294);
        _lread(file, (int)mechanic_names, 0x294);
        _lread(file, (int)commercial_manager_names, 0x294);
        _lread(file, (int)engine_names, 0x140);
        _lread(file, (int)manufacturer_names, 0x140);
        read_names(file, (int)manager_names, 0x10);
        _lread(file, (int)designers, 0x980);
        _lread(file, (int)engineers, 0x980);
        _lread(file, (int)mechanics, 0x980);
        _lread(file, (int)commercial_managers, 0x9c0);
        _lread(file, (int)drivers, 0x3504);
        _lread(file, (int)engines, 0x200);
        if (strcmp((int)loaded_file_header, "GPM: v2.00-XX") != 0) {
            set_engine_acceleration();
        }
        if (network.mode == 2 && network.player == 0) {
            for (c = 0; network.players > c; c++) {
                if (new_places_2[c] != c) {
                    for (p = 0; network.players > p; p++) {
                        if (new_places_2[p] == c) {
                            swap_teams(p, c);
                            size_9 = new_places_2[c];
                            new_places_2[c] = new_places_2[p];
                            new_places_2[p] = size_9;
                            p = network.players;
                        }
                    }
                }
            }
            if (loading_link_game != 0) {
                log_players();
            }
        }
        return 1;
    }
}
