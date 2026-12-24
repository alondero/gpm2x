/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f9090.

extern int debug_mouse_hook_handle;
extern int debug_mouse_hook_proc;
__declspec(dllimport) int __stdcall UnhookWindowsHook(int, int);

int unhook_debug_mouse()
{
    if (debug_mouse_hook_handle != 0) {
        UnhookWindowsHook(7, debug_mouse_hook_handle);
    }
    if (debug_mouse_hook_proc != 0) {
    }
    return 1;
}
