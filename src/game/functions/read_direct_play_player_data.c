/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538210.

extern int network_game;

int read_direct_play_player_data(int player, int data, int size, int flags)
{
    int result;

    result = 0x80004005;
    if (network_game != 0) {
        result = (*(int (__stdcall **)(int, int, int, int, int))(*(int *)network_game + 0x50))(network_game, player, data, size, flags);
    }
    return result;
}
