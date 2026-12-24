/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005380d0.

extern int network_game;

int destroy_direct_play_player(int player)
{
    int result;

    result = 0x80004005;
    if (network_game != 0) {
        result = (*(int (__stdcall **)(int, int))(*(int *)network_game + 0x24))(network_game, player);
    }
    return result;
}
