/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004f9850.

extern int unused_0;
extern int debug_kinds;
extern int debug_filter;
extern int debug_list;
extern int debug_window;
extern int debug_kind_name();
__declspec(dllimport) int __stdcall SendMessageA(int, int, int, int);
extern int sprintf();
extern int strcat();
extern int strchr();
extern int strncpy();
extern int tolower();

void write_debug_line(int kind, int file, int text, int line, int format, int first_value)
{
    char *text_4;
    char the_letter;
    char *copied_3;
    char copied_format_3[200];
    char *text_8;
    char *the_format_mark;
    char the_lparam[200];
    char *found;
    int the_wparam;
    int *next_argument_3;

    text_4 = copied_format_3;
    text_8 = the_lparam;
    if ((kind & debug_kinds) != 0 && debug_window != 0) {
        *text_8 = 0;
        if ((debug_filter & 1) != 0) {
            strcat(text_8, debug_kind_name(kind));
        }
        if ((debug_filter & 4) != 0) {
            strcat(text_8, text);
        }
        if ((debug_filter & 8) != 0) {
            sprintf(strchr(text_8, 0), "(%d)", line);
        }
        strcat(text_8, " : ");
        if ((debug_filter & 2) != 0) {
            sprintf(strchr(text_8, 0), "(%s)     ", file);
        }
        if ((debug_filter & 0x10) != 0) {
            strncpy(text_4, (int)the_lparam, 0xc7);
            strncpy(text_4, format, 0xc7);
            next_argument_3 = (int *)&first_value;
            while ((the_format_mark = (char *)strchr(text_4, 0x25)) != 0) {
                *the_format_mark = 0;
                strcat(text_8, text_4);
                the_format_mark++;
                text_4 = the_format_mark;
                the_letter = tolower(*text_4);
                text_4++;
                if (the_letter == 0x63) {
                    next_argument_3++;
                    sprintf(strchr(text_8, 0), "%c", (char)next_argument_3[-1]);
                }
                else {
                    if (the_letter == 0x64) {
                        next_argument_3++;
                        sprintf(strchr(text_8, 0), "%d", next_argument_3[-1]);
                    }
                    else {
                        if (the_letter == 0x6c && *text_4 == 0x64) {
                            next_argument_3++;
                            sprintf(strchr(text_8, 0), "%ld", next_argument_3[-1]);
                            text_4++;
                        }
                        else {
                            if (the_letter == 0x73) {
                                next_argument_3++;
                                copied_3 = (char *)next_argument_3[-1];
                                while (*copied_3 != 0) {
                                    found = (char *)strchr(text_8, 0);
                                    *found = *copied_3;
                                    found++;
                                    *found = 0;
                                    copied_3++;
                                }
                            }
                        }
                    }
                }
            }
            strcat(text_8, text_4);
        }
        SendMessageA(debug_list, 0x181, -1, (int)the_lparam);
        the_wparam = SendMessageA(debug_list, 0x18b, 0, 0);
        the_wparam--;
        SendMessageA(debug_list, 0x186, the_wparam, 0);
        if (the_wparam > 0xc8) {
            SendMessageA(debug_list, 0x182, 0, 0);
        }
    }
}
