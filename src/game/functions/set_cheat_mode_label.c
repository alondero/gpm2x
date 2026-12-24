/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040fbc0.

extern unsigned char cheats_on;
extern char panel_text;
int strcpy();

void set_cheat_mode_label(void)
{
    if (cheats_on != 0) {
        strcpy(&panel_text + 0x1f4, "Cheat Mode: On");
    }
    else {
        strcpy(&panel_text + 0x1f4, "Cheat Mode: Off");
    }
}
