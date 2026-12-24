/* Replaces src/game/functions/create_chat_edit.c.
 *
 * Changed: the original returns nothing, yet callers use the result of its last call, which was still in the
 * register eax. This returns it.
 */
int windows_has_new_shell();
__declspec(dllimport) int __stdcall GetWindowLongA(int, int);
__declspec(dllimport) int __stdcall CreateWindowExA(int, char *, int, int, int, int, int, int, int, int, int, int);

int create_chat_edit(int handle)
{
    int has_new_shell;

    has_new_shell = windows_has_new_shell();
    if (has_new_shell != 0) {
        return CreateWindowExA(0, "myedit", 0, 0x50800084, 0, 0, 0x80000000, 0x80000000, handle, 0, GetWindowLongA(handle, -6), 0);
    } else {
        return CreateWindowExA(0, "EDIT", "", 0x50800080, 0, 0, 5, 5, handle, 0, GetWindowLongA(handle, -6), 0);
    }
}
