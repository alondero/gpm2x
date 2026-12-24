/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fa1c0.

extern int pressed_key;
extern int active_control;
extern int page_handler;
int control_is_disabled();

void testing_page_key()
{
    if (pressed_key == 0x20) {
        if (control_is_disabled(8) == 0) {
            active_control = 8;
            (*(void (*)())page_handler)();
            pressed_key = 0;
        }
    }
}
