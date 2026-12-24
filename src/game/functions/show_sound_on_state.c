/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b8200.

extern int current_music;
extern int restart_sound;
extern int main_window;
int sprintf();
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);

void show_sound_on_state()
{
    char text[200];

    sprintf(text, "S-ON:restart_sound=%d    last_music_index=%d", restart_sound, current_music);
    SetWindowTextA(main_window, text);
}
