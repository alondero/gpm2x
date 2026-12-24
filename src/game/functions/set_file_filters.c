/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ad080.

#define WIN32_LEAN_AND_MEAN
#define memset memset_hidden
#define strcpy strcpy_hidden
#include <windows.h>
#undef memset
#undef strcpy
#include "text.h"

extern int file_dialog_extension;
extern char file_filter_text[];
extern char text_buffer[];
extern int app_instance;
extern int file_dialog;
extern int file_dialog_owner;
extern int file_dialog_instance;
extern int file_dialog_filter;
extern int file_dialog_custom_filter;
extern int file_dialog_custom_filter_size;
extern int file_dialog_filter_index;
extern int file_dialog_name_size;
extern int file_dialog_short_name;
extern int file_dialog_short_name_size;
extern int file_dialog_folder;
extern int file_dialog_title;
extern int file_dialog_flags;
extern short file_dialog_name_offset;
extern short file_dialog_extension_offset;
extern int file_dialog_custom_data;
extern int file_dialog_hook;
extern int file_dialog_template;
int memset();
int strcpy();

void set_file_filters(unsigned int handle, int mode)
{
    int this_inner;
    int outer_2;

    outer_2 = 0;
    memset(file_filter_text, 0x20, 0x73);
    strcpy(&file_filter_text[0x2e], load_text(0x17ac));
    strcpy(&file_filter_text[0x45], "*.*");
    strcpy(&file_filter_text[0x5c], "");
    if ((((mode == 1) || (mode == 0x80)) || (mode == 8)) || (mode == 4)) {
        strcpy(file_filter_text, load_text(0x17ad));
        strcpy(&file_filter_text[0x17], "*.gps");
        file_dialog_extension = "gps";
    }
    else if ((mode == 0x20) || (mode == 0x40)) {
        strcpy(file_filter_text, load_text(0x17ae));
        strcpy(&file_filter_text[0x17], "*.tel                 ");
        file_dialog_extension = "tel";
    }
    else if ((mode == 0x200) || (mode == 0x100)) {
        strcpy(file_filter_text, load_text(0x17af));
        strcpy(&file_filter_text[0x17], "*.csu");
        file_dialog_extension = "csu";
    }
    else {
        strcpy(file_filter_text, load_text(0x17b0));
        strcpy(&file_filter_text[0x17], "*.gcf");
        file_dialog_extension = "gcf";
    }
    file_dialog_extension = &file_filter_text[0x17];
    for (outer_2 = 0; outer_2 < 5; outer_2 = outer_2 + 1) {
        for (this_inner = 0; this_inner < 0x16; this_inner = this_inner + 1) {
            if (file_filter_text[this_inner + outer_2 * 0x17] == 0) {
                file_filter_text[this_inner + outer_2 * 0x17] = 0x20;
            }
        }
        file_filter_text[this_inner + outer_2 * 0x17] = 0;
    }
    file_filter_text[92] = 0;
    file_filter_text[93] = 0;
    file_dialog = 0x4c;
    file_dialog_owner = handle;
    file_dialog_instance = 0;
    file_dialog_filter = file_filter_text;
    file_dialog_custom_filter = 0;
    file_dialog_custom_filter_size = 0;
    file_dialog_filter_index = 1;
    file_dialog_name_size = 0x104;
    file_dialog_short_name = 0;
    file_dialog_short_name_size = 0x200;
    file_dialog_folder = 0;
    file_dialog_title = 0;
    file_dialog_flags = 0;
    file_dialog_name_offset = 0;
    file_dialog_extension_offset = 0;
    file_dialog_custom_data = 0;
    file_dialog_hook = 0;
    file_dialog_template = 0;
}
