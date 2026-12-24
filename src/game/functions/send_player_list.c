/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044c1a0.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define strchr strchr_hidden
#define strcpy strcpy_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef memset
#undef strchr
#undef strcpy
#undef strlen
#include "network_state.h"
#include "text.h"
#include "message_type.h"

extern unsigned char text_buffer[];
extern int app_instance;
unsigned int send_packet(int type, int send_options, int target, unsigned int flags);
int log_link_text(LPARAM text);
int memset();
int strchr();
int strcpy();
int strlen();

void send_player_list(void)
{
    int i;

    char data_9[500];
    int this_length;
    char this_text[200];

    data_9[0] = 0;
    this_length = 0;
    log_link_text(load_text(0x3b93));
    for (i = 0; network.players > i; i = i + 1) {
        log_link_text(this_text);
        strcpy(strchr(data_9, 0) + 1, this_text);
        this_length = strlen(this_text) + 1;
    }
    memset(this_text, 0x2d, 0xc6);
    log_link_text(this_text);
    send_packet(MSG_PLAYER_NAMES, 0, TO_OTHERS, 0, data_9, this_length);
}
