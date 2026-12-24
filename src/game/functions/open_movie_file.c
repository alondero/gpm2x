/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee790.

extern int movie_file;
__declspec(dllimport) int __stdcall _lopen(int, int);

int open_movie_file(int name)
{
    movie_file = _lopen(name, 0);
    if (movie_file == -1) {
        return -4;
    }
    return 0;
}
