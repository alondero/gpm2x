/* Replaces src/game/functions/set_window_title.c.
 *
 * Changed: the title says when fast forward is on.
 */
#include "text.h"
#include "../race_pace.h"

extern char app_title[];
extern char text_buffer[];
extern int main_window;
extern unsigned char session_type;
extern int app_instance;
int strcpy();
int strcat();
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);
__declspec(dllimport) int __stdcall SetWindowTextA(int, char *);

void set_window_title(int mode)
{
    char the_buffer[200];

    strcpy(the_buffer, app_title);
    switch (mode) {
    case 1:
        strcat(the_buffer, " - ");
        strcat(the_buffer, load_text(0x3b24));
        break;
    }
    if (race_is_fast && session_type != 0 && mode != 1) {
        strcat(the_buffer, " - fast forward");
    }
    SetWindowTextA(main_window, the_buffer);
}
