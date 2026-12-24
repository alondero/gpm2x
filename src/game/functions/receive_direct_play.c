/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538440.

extern int network_game;

int receive_direct_play(int sender, int receiver, int flags, int message, int size)
{
    int result;

    result = 0x80004005;
    if (network_game != 0) {
        result = (*(int (__stdcall **)(int, int, int, int, int, int))(*(int *)network_game + 0x64))(network_game, sender, receiver, flags, message, size);
    }
    return result;
}
