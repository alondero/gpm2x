/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00450650.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>

extern char ui_mode;
extern int main_window;
extern int message_box_state;
int release_control(void);

void speed_up_control_repeat(void)
{
    KillTimer(main_window, 10);
    if (message_box_state == 1) {
        release_control();
    }
    else {
        switch ((int)ui_mode) {
        case 11:
            SetTimer(main_window, 0xb, 0x19, (TIMERPROC)0x0);
            break;
        case 10:
            SetTimer(main_window, 0xb, 0x19, (TIMERPROC)0x0);
            break;
        }
    }
}
