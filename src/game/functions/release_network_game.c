/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005384a0.

extern int session_details;
extern int network_game;
void free();

int release_network_game()
{
    int result;

    result = 0x80004005;
    if (network_game != 0) {
        if (session_details != 0) {
            free(session_details);
            session_details = 0;
        }
        result = (*(int (__stdcall **)(int))(*(int *)network_game + 8))(network_game);
        network_game = 0;
    }
    return result;
}
