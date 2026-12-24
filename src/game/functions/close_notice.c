/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00507e90.

extern int notice_window;
extern int notice_was_cancelled;
extern int notice_shown;
extern int (*notice_answer)(int);
void set_cursor();
void stop_notice_timer();
int release_input();
__declspec(dllimport) int __stdcall DestroyWindow(int);

void close_notice()
{
    if (notice_window != 0) {
        DestroyWindow(notice_window);
        notice_window = 0;
        stop_notice_timer();
        set_cursor(0x7f00);
        if (notice_answer != 0) {
            notice_answer(notice_was_cancelled == 0);
        }
        if (notice_shown != 0) {
            release_input();
        }
    }
}
