/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044f4a0.

extern char page_text[];
int strcpy();
void draw_control();

void set_page_text(int control, int text)
{
    strcpy(&page_text[control * 50], text);
    draw_control(control, 0);
}
