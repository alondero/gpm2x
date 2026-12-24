/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004eeb00.

typedef int code();

int no_key_action(void);
int fade_to_black(code *callback);
int after_microprose_logo(void);

void leave_microprose_logo(void)
{
    int aa = 0x7f;
    int bb = 0x161;

    fade_to_black(no_key_action);
    after_microprose_logo();
}
