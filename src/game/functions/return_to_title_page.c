/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ef0b0.

extern int movie_played_to_end;
void show_title_page();

void return_to_title_page()
{
    show_title_page();
    goto done;
    if (movie_played_to_end != 0) {
    } else {
        show_title_page();
    }
done:
    ;
}
