/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411b80.

#include "message_type.h"

extern unsigned char sent_save_kind;
extern char game_folder[];
int save_or_load();
int send_file();
int wait_for_network();
int sprintf();

void send_saved_game(int kind)
{
    char name[200];

    sent_save_kind = kind;
    sprintf(name, "%s\\SaveGame.GPS", game_folder);
    save_or_load(1, name);
    wait_for_network(0x7d0);
    send_file(TO_OTHERS, name, kind);
}
