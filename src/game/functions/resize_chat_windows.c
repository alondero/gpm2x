/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535250.

extern int chat_list_window;
extern int chat_type_window;
__declspec(dllimport) int __stdcall MoveWindow(int, int, int, int, int, int);

int resize_chat_windows(int window, int message, int wparam, int lparam)
{
    MoveWindow(chat_type_window, 0, 0, lparam & 0xffff, (int)(unsigned short)((unsigned int)lparam >> 0x10) >> 1, 1);
    MoveWindow(chat_list_window, 0, (int)(unsigned short)((unsigned int)lparam >> 0x10) >> 1, lparam & 0xffff, (int)(unsigned short)((unsigned int)lparam >> 0x10) >> 1, 1);
    return 0;
}
