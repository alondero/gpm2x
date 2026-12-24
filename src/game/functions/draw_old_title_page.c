/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ef310.

int load_backdrop();
int draw_copyright_text();

void draw_old_title_page()
{
    load_backdrop("gpmtitle.pcx", 4);
    draw_copyright_text();
}
