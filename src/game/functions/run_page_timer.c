/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004079d0.

extern int page_timer_call;
extern int second_timer_call;
extern int timer_periods;
extern int timer_is_held;

void run_page_timer(int flags)
{
    int mode;

    if ((flags & 2) != 0) {
        mode = 2;
    }
    else {
        mode = 4;
    }
    flags &= ~2;
    if ((flags == 0) && (timer_periods != 0)) {
        ((void (*)(int))page_timer_call)(mode);
    }
    else if ((flags == 1) && (timer_is_held != 0)) {
        ((void (*)(int))second_timer_call)(mode);
    }
}
