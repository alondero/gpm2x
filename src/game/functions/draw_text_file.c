/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004e0fa0.

#define WIN32_LEAN_AND_MEAN
#define strcat strcat_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef strcat
#undef strcpy

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int unused_5;
extern int unused_6;
extern int unused_7;
extern int unused_8;
extern int unused_9;
extern int unused_10;
extern int unused_11;
extern int unused_12;
extern int unused_13;
extern unsigned char advice_number;
extern unsigned char text_file_buffer;
extern short player_team;
extern unsigned char media_folder;
extern unsigned int advice_seen[];
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int draw_panel_text(unsigned int text, int x, int y, unsigned int font, unsigned char colour);
int write_setup_advice(char *format);
int strcat();
int strcpy();

unsigned int
draw_text_file(LPCSTR name, unsigned int x, unsigned int y, unsigned int font,
    unsigned int colour)
{
    char the_name [100];
    char *letter;
    UINT bytes_read_6;
    int a;
    HFILE file_2;

    switch (advice_number) {
    case 0x25:
    case 0x26:
    case 0x27:
        text_file_buffer = 0;
        break;
    default:
        load_file(name, &text_file_buffer, 5000);
        file_2 = _lopen(name, 0);
        if (file_2 == -1) {
            strcpy(the_name, &media_folder);
            strcat(the_name, name);
            file_2 = _lopen(the_name, 0);
            if (file_2 == -1) {
                return 0;
            }
        }
        bytes_read_6 = _lread(file_2, &text_file_buffer, 5000);
        _lclose(file_2);
        letter = &text_file_buffer;
        for (a = 0; a < ((int)bytes_read_6); a = a + 1) {
            if (*letter == '\r') {
                *letter++ = ' ';
            }
            else if (*letter == '\n') {
                *letter++ = '~';
            }
            else if (*letter == 26) break;
            else letter++;
        }
        *letter = 0;
        break;
    }
    switch (advice_number) {
    case 0x25:
    case 0x26:
    case 0x27:
    case 0x28:
        break;
    default:
        advice_seen[player_team] |= 1 << (advice_number - 0x14);
    }
    write_setup_advice(&text_file_buffer);
    return draw_panel_text(&text_file_buffer, x, y, font, colour);
}
