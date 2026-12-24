/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00414540.

extern int scratch_buffer;
int helmet_number();
int load_file_block();

void load_helmet(int driver)
{
    int helmet;

    helmet = helmet_number(driver);
    load_file_block("helm1.edy", scratch_buffer, 0x1000, helmet);
}
