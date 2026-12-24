/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004a20c0.

void hide_windows();
int palette_is_black();
void fade_to_black();
void show_windows();

void fade_and_call(void (*param_1)(), int fade)
{
    hide_windows();
    if (palette_is_black() != 0) {
        fade_to_black(param_1);
    } else {
        (*param_1)();
    }
    if (fade != 0) {
        show_windows();
    }
}
