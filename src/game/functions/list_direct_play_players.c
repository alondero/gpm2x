/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538120.

extern int network_game;

int list_direct_play_players(int session, int callback, int context, int flags)
{
    int result;

    result = 0x80004005;
    if (network_game != 0) {
        result = (*(int (__stdcall **)(int, int, int, int, int))(*(int *)network_game + 0x30))(network_game, session, callback, context, flags);
    }
    return result;
}
