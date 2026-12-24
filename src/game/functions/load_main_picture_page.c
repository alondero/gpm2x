/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00444d80.

int load_page_picture();

void load_main_picture_page()
{
    load_page_picture("cfgmain.pcx", 0, 0, 0x280, 0x1cc, 0x14);
}
