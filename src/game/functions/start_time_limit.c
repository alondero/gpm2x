/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00448530.

extern char minutes_used;
extern int main_window;
extern char time_limit_minutes;
extern int draw_time_limit();
extern int stop_time_limit();
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void start_time_limit(void)
{
    return;
    minutes_used = 0;
    if (time_limit_minutes != 0) {
        SetTimer(main_window, 6, 0xea60, 0);
        draw_time_limit(1, 1);
    }
    else {
        stop_time_limit();
    }
}
