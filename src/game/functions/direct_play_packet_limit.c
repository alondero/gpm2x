/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538320.

extern int network_game;

int direct_play_packet_limit()
{
    int unread_8;
    int limits[11];

    limits[0] = 0x28;
    unread_8 = (*(int (__stdcall **)(int, int *, int))(*(int *)network_game + 0x38))(network_game, limits, 1);
    return limits[2];
}
