/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00533fb0.

extern int connection_window;
extern int network_dde_library;
void close_dde();
__declspec(dllimport) int __stdcall FreeLibrary(int);

void stop_dde()
{
    close_dde(connection_window, 0x465, 0, 0);
    if (network_dde_library != 0) {
        FreeLibrary(network_dde_library);
    }
}
