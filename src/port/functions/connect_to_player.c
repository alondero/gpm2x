/* Replaces src/game/functions/connect_to_player.c.
 *
 * Changed: the original reads the local variable unset_mode before it has a value. It starts as 0 here, which lets
 * the connection go on.
 */
#include "network_state.h"
#include "text.h"
#include "network.h"
#include "link_settings.h"

extern int page_choice_1;
extern char team_names[];
extern char text_buffer[];
extern int app_instance;
extern int use_game_link_handlers();
extern int create_chat_window();
extern int join_link_players();
extern int FUN_005072c0();
extern int connection_is_made();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall MessageBoxA(int, int, int, int);
extern int strcpy();

int connect_to_player(int as_host)
{
    struct link_settings settings = link_settings;
    int unset_mode = 0;
    struct link_player player = {1, 0, "", 19200, 2};

    settings.serial_port = link_settings.serial_port;
    settings.unread_01c = 5;
    settings.unread_01c = 0;
    settings.kind = page_choice_1;
    strcpy(player.name, team_names);
    if (as_host == 0) {
        player.is_host = 0;
        player.number = 1;
        strcpy(player.name, team_names + 0x14);
    }
    else {
        if (unset_mode == 2) {
            return 0;
        }
    }
    if (join_link_players(&player) == -1) {
        return 0;
    }
    if (connection_is_made(&settings) == 0) {
        MessageBoxA(network.window, load_text(0x3b5c), network.title, 0x30);
        return 0;
    }
    else {
        if (page_choice_1 != 0x63 && join_link_players(&player) == -1) {
            return 0;
        }
        link_settings.kind = settings.kind;
        FUN_005072c0();
        use_game_link_handlers();
        create_chat_window();
    }
    return 1;
}
