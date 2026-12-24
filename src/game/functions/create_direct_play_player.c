/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537fc0.

extern int network_game;
int memset();

int create_direct_play_player(int player, int name, int event, int data, int size)
{
    int result_2;
    int buffer[4];

    result_2 = 0x80004005;
    memset(buffer, 0, 0x10);
    buffer[0] = 0x10;
    buffer[2] = name;
    if (network_game != 0) {
        result_2 = (*(int (__stdcall **)(int, int, int *, int, int, int, int))(*(int *)network_game + 0x18))(network_game, player, buffer, event, data, size, 0);
    }
    return result_2;
}
