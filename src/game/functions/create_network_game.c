/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537f50.

extern int direct_play_interface_id;
extern int network_game;
int __stdcall DirectPlayCreate();

int create_network_game(int provider)
{
    int result_and_game[2] = {0x80004005, 0};

    result_and_game[0] = DirectPlayCreate(provider, &result_and_game[1], 0);
    if (result_and_game[0] == 0 && result_and_game[1] != 0) {
        result_and_game[0] = (*(int (__stdcall **)(int, int *, int *))(*(int *)result_and_game[1]))(result_and_game[1], &direct_play_interface_id, &network_game);
        (*(int (__stdcall **)(int))(*(int *)result_and_game[1] + 8))(result_and_game[1]);
    }
    return result_and_game[0];
}
