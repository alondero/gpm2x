/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00508460.

extern int closing_dialog;
__declspec(dllimport) int __stdcall EndDialog(int, int);

void end_closing_dialog()
{
    if (closing_dialog != 0) {
        EndDialog(closing_dialog, 0);
    }
}
