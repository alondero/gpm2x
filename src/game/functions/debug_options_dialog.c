/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f94f0.

extern int debug_kinds;
extern int debug_filter;
extern int debug_list;
__declspec(dllimport) int __stdcall EndDialog(int, int);
__declspec(dllimport) int __stdcall GetDC(int);
__declspec(dllimport) int __stdcall GetDlgItem(int, int);
__declspec(dllimport) int __stdcall ReleaseDC(int, int);
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int memset();

int __stdcall debug_options_dialog(int handle, int message, int wparam, int the_lparam)
{
    char the_line[200];
    int item_handle;
    int the_dc;
    int n;

    switch (message & 0xffff) {
    case 0xf:
        the_dc = GetDC(handle);
        ReleaseDC(handle, the_dc);
        return 0;
    case 0x110:
        for (n = 0; n < 5; n++) {
            item_handle = GetDlgItem(handle, n + 0x3f1);
            if ((debug_filter & 1 << (char)n) != 0) {
                SendMessageA(item_handle, 0xf1, 1, 0);
            }
            else {
                SendMessageA(item_handle, 0xf1, 0, 0);
            }
        }
        for (n = 0; n < 0xa; n++) {
            item_handle = GetDlgItem(handle, n + 0x3f6);
            if ((debug_kinds & 1 << (char)n) != 0) {
                SendMessageA(item_handle, 0xf1, 1, 0);
            }
            else {
                SendMessageA(item_handle, 0xf1, 0, 0);
            }
        }
        return 1;
    case 0x111:
        switch (wparam & 0xffff) {
        case 0x400:
            for (n = 0; n < 5; n++) {
                item_handle = GetDlgItem(handle, n + 0x3f1);
                if (SendMessageA(item_handle, 0xf0, 0, 0) != 0) {
                    debug_filter |= 1 << (char)n;
                }
                else {
                    debug_filter &= ~(1 << (char)n);
                }
            }
            for (n = 0; n < 0xa; n++) {
                item_handle = GetDlgItem(handle, n + 0x3f6);
                if (SendMessageA(item_handle, 0xf0, 0, 0) != 0) {
                    debug_kinds |= 1 << (char)n;
                }
                else {
                    debug_kinds &= ~(1 << (char)n);
                }
            }
            memset((int)the_line, 0x2d, 0xc8);
            the_line[199] = 0;
            SendMessageA(debug_list, 0x181, -1, (int)the_line);
        case 0x401:
            EndDialog(handle, 0);
            return 1;
        }
        break;
    }
    return 0;
}
