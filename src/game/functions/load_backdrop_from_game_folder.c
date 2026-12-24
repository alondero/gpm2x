/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411d30.

extern char game_path[];
int load_backdrop();
int strcpy();
int strcat();

void load_backdrop_from_game_folder(int name, int flags)
{
    char text[260];

    strcpy(text, game_path);
    strcat(text, name);
    load_backdrop(name, flags);
    return;
}
