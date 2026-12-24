/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee750.

__declspec(dllimport) int __stdcall GlobalUnlock(int);
__declspec(dllimport) int __stdcall GlobalFree(int);

void free_movie_frame(int *frame)
{
    if (frame[1] != 0) {
        GlobalUnlock(frame[1]);
        GlobalFree(frame[1]);
    }
}
