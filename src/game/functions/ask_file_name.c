/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004130c0.

extern int input_dialog_proc;
extern int main_window;
extern int app_instance;
int ask_file_name_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void ask_file_name()
{
    input_dialog_proc = (int)ask_file_name_dialog;
    DialogBoxParamA(app_instance, "EditText", main_window, input_dialog_proc, 0);
}
