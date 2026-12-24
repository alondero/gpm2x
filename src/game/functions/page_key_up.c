/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044fa20.

extern int page_handler;
extern int pressed_key;
extern int active_control;
int draw_control();

void page_key_up(void)
{
    if (pressed_key != 0) {
        if (active_control != 0x270f) {
            draw_control(active_control, 0);
            ((void (*)(void))page_handler)();
            active_control = 0x270f;
        }
    }
    pressed_key = 0;
}
