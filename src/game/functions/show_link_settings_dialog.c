/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00503700.

extern int main_window;
extern int app_instance;
int network_folder_dialog();
int serial_settings_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, int, int, int, int);

void show_link_settings_dialog(int mode)
{
    int callback;

    switch (mode) {
    case 1:
        callback = (int)serial_settings_dialog;
        DialogBoxParamA(app_instance, 0x70, main_window, callback, mode);
        break;
    case 0x63:
        callback = (int)serial_settings_dialog;
        DialogBoxParamA(app_instance, 0x87, main_window, callback, mode);
        break;
    case 2:
        callback = (int)network_folder_dialog;
        DialogBoxParamA(app_instance, 0x86, main_window, callback, mode);
        break;
    }
}
