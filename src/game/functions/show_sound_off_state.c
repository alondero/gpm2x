/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004b8250.

extern int current_music;
extern int restart_sound;
extern int main_window;
int sprintf();
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);

void show_sound_off_state(int index)
{
    char text[200];

    sprintf(text, "S-OFF:restart_sound=%d    last_music_index=%d  index=%d", restart_sound, current_music, index);
    SetWindowTextA(main_window, text);
}
