/* Replaces src/game/functions/ask_open_name.c.
 *
 * Changed: the path is kept in a room of its own, as long as file_dialog_name_size says (src/port/setup_names.c). The original let
 * the dialog write it behind the 23 letters of a filter, over the variables that follow.
 */
#include "../setup_names.h"

extern int file_dialog;
extern int file_dialog_owner;
extern int file_dialog_name;
extern int file_dialog_short_name;
extern int file_dialog_flags;
extern int file_dialog_extension;
int __stdcall GetOpenFileNameA();

int ask_open_name(int handle, int unused_name, int short_name)
{
    file_dialog_owner = handle;
    file_dialog_name = own_dialog_name((const char *)file_dialog_extension);
    file_dialog_short_name = short_name;
    file_dialog_flags = 0x1004;
    return GetOpenFileNameA(&file_dialog);
}
