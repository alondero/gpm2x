/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537890.

__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall SetWindowLongA(int, int, int);
__declspec(dllimport) int __stdcall RedrawWindow(int, int, int, int);

void remove_window_menu(int handle)
{
    if ((GetWindowLongA(handle, -0x10) & 0x80000) == 0) {
    } else {
        SetWindowLongA(handle, -0x10, GetWindowLongA(handle, -0x10) - 0x80000);
        RedrawWindow(handle, 0, 0, 0x401);
    }
}
