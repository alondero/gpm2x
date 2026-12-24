/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d5ef0.

extern int edit_dialog_proc;
extern int main_window;
extern int app_instance;
int cheating_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_cheating_dialog()
{
    goto done;
    edit_dialog_proc = (int)cheating_dialog;
    DialogBoxParamA(app_instance, "CHEATING", main_window, edit_dialog_proc, 0);
done:
    ;
}
