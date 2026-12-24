/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408400.

#include "text.h"

extern char text_buffer[];
extern char game_folder;
extern char title_buffer[];
extern int main_window;
extern int app_instance;
extern char media_folder[];
extern int load_file();
extern int show_message();
__declspec(dllimport) int __stdcall GetPrivateProfileStringA(int, int, int, int, int, int);
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
__declspec(dllimport) int __stdcall _lread(int, int, int);
extern int sprintf();
extern int toupper();

int find_media_folder(void)
{
    unsigned char letter;
    char drive[20];
    char this_name[200];
    int file;
    char buffer_a[20];
    char buffer[4];
    char text_9[100];
    int is_found_2;
    int f;

    is_found_2 = 0;
    GetPrivateProfileStringA("GPM_PATHS", "CD", "d:\\", (int)drive, 0x14, "GPM2MICP.INI");
    letter = game_folder;
    *(char *)media_folder = drive[0];
    sprintf((int)(media_folder + 1), ":\\gpm2\\tunnel1.wtd");
    while (is_found_2 == 0) {
        if (toupper(*(char *)media_folder) == toupper(letter)) {
        }
        else {
            is_found_2 = load_file((int)media_folder, (int)buffer_a, 0x14);
        }
        if (load_file("clear.bat", (int)buffer_a, 2) != 0) {
            if (is_found_2 == 0) {
                *(char *)media_folder = 0;
            }
            is_found_2 = 1;
        }
        else {
            if (is_found_2 != 0) {
                for (f = 0; f < 4; f++) {
                    sprintf((int)this_name, "%c:\\gpm2\\wal\\ig%d_m.wav", *(char *)media_folder, f + 1);
                    file = _lopen((int)this_name, 0);
                    _llseek(file, 0x1ea45c, 0);
                    if (_lread(file, (int)buffer, 2) != 2) {
                        is_found_2 = 0;
                    }
                    _lclose(file);
                }
            }
        }
        if (is_found_2 == 0) {
            sprintf((int)text_9, load_text(0x21fc), *(char *)media_folder);
            if (show_message(main_window, (int)text_9, load_title(0x21fd), 5) == 2) {
                is_found_2 = 1;
                *(char *)media_folder = 0;
                return 0;
            }
        }
        else {
            sprintf((int)(media_folder + 1), ":\\gpm2\\");
        }
    }
}
