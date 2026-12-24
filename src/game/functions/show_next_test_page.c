/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0042a200.

extern int test_letter;
int show_test_page();

void show_next_test_page()
{
    show_test_page();
    test_letter++;
}
