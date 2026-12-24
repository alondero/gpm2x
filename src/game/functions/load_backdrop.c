/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00411d80.

extern char staff_kind;
extern char team_bar_shown;
int load_page_picture();
int strncmp();

void load_backdrop(char *name, int flags)
{
    if ((staff_kind == 0xb) && (strncmp(name, "dum", 3) != 0)) {
        team_bar_shown = 0;
    }
    load_page_picture(name, 0, 0, 0x280, 0x1cc, flags);
    return;
}
