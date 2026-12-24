/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00449e00.

extern char test_movie_team;
extern char test_movie_palette;
int clear_screen();
int save_screen();
int play_next_test_movie();
int show_area();

void start_movie_test()
{
    clear_screen(0xa);
    save_screen();
    show_area(0, 0, 0x280, 0x1cc);
    test_movie_team = 0;
    test_movie_palette = 0;
    play_next_test_movie();
}
