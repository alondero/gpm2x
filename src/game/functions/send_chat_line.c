/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00506540.

#include "network_state.h"
#include "network.h"
#include "message_type.h"

extern int chat_to_back_after_sending;
extern int chat_ping_after_sending;
extern unsigned char chat_targets;
int sprintf();
int strlen();
int strcat();
void send_packet();
void activate_window();
__declspec(dllimport) int __stdcall SendMessageA(int handle, int message, int wparam, int lparam);
__declspec(dllimport) int __stdcall MessageBeep(int type);

void send_chat_line(void)
{
    int target;
    char text[200];
    char the_temp[200];
    int len_3;

    sprintf(text, "%s: ", link_players[network.player].name);
    len_3 = strlen(text);
    *(short *)the_temp = 0xc7;
    len_3 += SendMessageA(network.chat_edit_box, 0xc4, 0, (int)the_temp);
    strcat(text, the_temp);
    text[len_3] = 0;
    for (target = 0; !(target >= network.players); target++) {
        if (target == network.player || ((1 << target) & chat_targets) != 0) {
            send_packet(MSG_CHAT_LINE, 1, target, 0, (int)text);
        }
    }
    if (chat_ping_after_sending != 0) {
        MessageBeep(0);
    }
    if (chat_to_back_after_sending != 0) {
        activate_window(0);
    }
}
