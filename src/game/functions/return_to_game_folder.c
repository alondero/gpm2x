/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ac130.

extern int game_folder;
int _chdir();

void return_to_game_folder()
{
    _chdir(&game_folder);
}
