/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005351e0.

extern int network_dde_window;
__declspec(dllimport) int __stdcall FindWindowA(char *, int);
__declspec(dllimport) unsigned int __stdcall WinExec(char *, unsigned int);

int start_net_dde()
{
    unsigned int result;

    network_dde_window = FindWindowA("NetDDEMainWdw", 0);
    if (network_dde_window == 0) {
        result = WinExec("NETDDE.EXE", 8);
        if (result <= 0x1f) {
            return 0;
        }
        network_dde_window = FindWindowA("NetDDEMainWdw", 0);
    }
    return 1;
}
