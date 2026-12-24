/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042cbc0.

extern int main_button_pictures;
int load_file();

void load_main_buttons()
{
    load_file("mainbutt.edy", main_button_pictures, 0xce40);
}
