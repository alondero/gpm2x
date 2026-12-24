/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0046ec20.

extern int page_draw;
int draw_internals_page();
int draw_externals_page();
void load_internal_part_pictures();
void load_external_part_pictures();
void show_page_busy();

void reload_part_pictures()
{
    if (page_draw == (int)draw_internals_page) {
        load_internal_part_pictures();
    } else if (page_draw == (int)draw_externals_page) {
        load_external_part_pictures();
    }
    show_page_busy(0);
}
