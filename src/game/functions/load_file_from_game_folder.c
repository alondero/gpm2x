/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004032e0.

extern char game_path[];
int load_file();
int strcpy();
int strcat();

void load_file_from_game_folder(char *text, int buffer, int size)
{
    char local[260];

    strcpy(local, game_path);
    strcat(local, text);
    load_file(local, buffer, size);
    return;
}
