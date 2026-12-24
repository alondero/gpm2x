/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00523130.

extern int main_window;
__declspec(dllimport) int __stdcall GetSystemMenu(int, int);

void remove_system_menu()
{
    GetSystemMenu(main_window, 1);
}
