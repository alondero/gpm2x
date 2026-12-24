/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00505a40.

__declspec(dllimport) int __stdcall BeginPaint(int, int *);
__declspec(dllimport) int __stdcall EndPaint(int, int *);
__declspec(dllimport) int __stdcall DefWindowProcA(int, int, int, int);

int __stdcall empty_window_proc(int handle, int message, int wparam, int lparam)
{
    int the_paint[16];
    int the_hdc;

    switch (message) {
    case 0xf:
        the_hdc = BeginPaint(handle, the_paint);
        EndPaint(handle, the_paint);
        break;
    case 1:
        break;
    }
    return DefWindowProcA(handle, message, wparam, lparam);
}
