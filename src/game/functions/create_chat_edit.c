/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050a790.

int windows_has_new_shell();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, char *, int, int, int, int, int, int, int, int, int, int);

void create_chat_edit(int handle)
{
    int has_new_shell;

    has_new_shell = windows_has_new_shell();
    if (has_new_shell != 0) {
        CreateWindowExA(0, "myedit", 0, 0x50800084, 0, 0, 0x80000000, 0x80000000, handle, 0, GetWindowLongA(handle, -6), 0);
        return;
    } else {
        CreateWindowExA(0, "EDIT", "", 0x50800080, 0, 0, 5, 5, handle, 0, GetWindowLongA(handle, -6), 0);
        return;
    }
}
