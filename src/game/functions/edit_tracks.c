/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d5750.

extern char edited_track;
extern int edit_dialog_proc;
extern int main_window;
extern int app_instance;
int edit_tracks_dialog();
__declspec(dllimport) int __stdcall DialogBoxParamA(int, char *, int, int, int);

void edit_tracks()
{
    edited_track = 0;
    edit_dialog_proc = (int)edit_tracks_dialog;
    DialogBoxParamA(app_instance, "TRACK_EDIT", main_window, edit_dialog_proc, 0);
}
