/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504d70.

#include "network_state.h"
#include "link_settings.h"

int write_link_settings();
int tell_players_leaving();
int unregister_chat_class();
int free();

int end_link()
{
    write_link_settings(&link_settings);
    tell_players_leaving();
    unregister_chat_class();
    free(network.app);
    return 1;
}
