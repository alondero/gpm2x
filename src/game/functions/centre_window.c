/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00503930.

struct rect16 {
    int left;
    int top;
    int right;
    int bottom;
};

__declspec(dllimport) int __stdcall GetClientRect(int, struct rect16 *);
__declspec(dllimport) int __stdcall GetSystemMetrics(int);
__declspec(dllimport) int __stdcall GetDesktopWindow();
__declspec(dllimport) int __stdcall SetWindowPos(int, int, int, int, int, int, int);

void centre_window(int handle, int other_handle)
{
    struct rect16 rect;
    struct rect16 the_rect;

    GetClientRect(other_handle, &rect);
    GetClientRect(handle, &the_rect);
    the_rect.bottom += GetSystemMetrics(8) * 2;
    the_rect.bottom += GetSystemMetrics(4);
    the_rect.right += GetSystemMetrics(7) * 2;
    GetClientRect(GetDesktopWindow(), &rect);
    SetWindowPos(handle, 0, (rect.right - the_rect.right) / 2, (rect.bottom - the_rect.bottom) / 3, 0, 0, 1);
}
