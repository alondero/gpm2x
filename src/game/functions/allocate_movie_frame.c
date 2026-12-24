/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ee700.

__declspec(dllimport) int __stdcall GlobalAlloc(int, int);
__declspec(dllimport) int __stdcall GlobalLock(int);

int allocate_movie_frame(int *out, int size)
{
    int handle;

    handle = GlobalAlloc(0, size);
    if (handle == 0) {
        return -5;
    }
    *out = GlobalLock(handle);
    out[1] = handle;
    return 0;
}
