/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538360.

extern int network_game;

int network_game_is_open()
{
    return network_game != 0 ? 1 : 0;
}
