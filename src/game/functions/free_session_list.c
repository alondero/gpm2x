/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00538620.

__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
void free();

void free_session_list(int handle)
{
    int wparam;
    int session;
    int list_length;

    list_length = SendMessageA(handle, 0x18b, 0, 0);
    for (wparam = 0; wparam < list_length; wparam++) {
        session = SendMessageA(handle, 0x199, wparam, 0);
        if (session != 0) {
            free(session);
        }
    }
}
