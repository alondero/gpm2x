/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005352d0.

#include "network_state.h"

extern char app_title[];
extern int game_is_hosted;
extern int packet_topic;
extern int dde_instance;
extern int dde_conversation;
int __stdcall DdeClientTransaction(int, int, int, int, int, int, int, int);
int __stdcall DdeDisconnect(int);
void free_dde_strings();
int __stdcall DdeCreateStringHandleA(int, char *, int);
int __stdcall DdeNameService(int, int, int, int);
int __stdcall DdeFreeStringHandle(int, int);
void clear_machines();

int close_dde()
{
    int service_name;

    if (network.player != 0) {
        DdeClientTransaction(0, 0, dde_conversation, packet_topic, 1, 0x8040, -1, 0);
    }
    DdeDisconnect(dde_conversation);
    free_dde_strings(dde_instance);
    service_name = DdeCreateStringHandleA(dde_instance, app_title, 0);
    DdeNameService(dde_instance, service_name, 0, 2);
    DdeFreeStringHandle(dde_instance, service_name);
    clear_machines();
    game_is_hosted = 0;
    return 0;
}
