/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00449e50.

extern unsigned char test_movie_team;
extern unsigned char test_movie_palette;
extern unsigned char text_colour;
int draw_text(unsigned char *text, int x, int y, int font);
int fill_area(int x, int y, int width, int height, int colour);
int show_career_options_page(void);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
unsigned int play_movie(char *name, unsigned int script, int rate, unsigned int x, unsigned int y, unsigned int flags, unsigned int callback);
int sprintf();
int strcpy();

void play_next_test_movie(void)
{
    unsigned char *movie_names[7];
    char the_text[20];
    char text_2[8];
    int the_flag;

    movie_names[0] = "spin";
    movie_names[1] = "pits";
    movie_names[2] = "tens";
    movie_names[3] = "tyre";
    movie_names[4] = "cheq";
    movie_names[5] = "eng";
    movie_names[6] = "crsh";
    the_flag = 0;
    if (test_movie_team >= 7) {
        text_2[0] = test_movie_team + 0x3a;
        text_2[1] = 0;
    }
    else {
        strcpy(text_2, movie_names[test_movie_team]);
    }
    sprintf(the_text, "f:\\gpm2\\flis\\%s%cpal.fli", text_2, test_movie_palette + 0x41);
    fill_area(0, 0, 100, 0x14, 0xb);
    text_colour = 10;
    draw_text(the_text, 2, 2, 0);
    show_area(0, 0, 100, 0x14);
    if (play_movie(the_text, "NULL", 10, 0x9b, 0x7e, 0, (void *)play_next_test_movie) == 0) {
        if (0x13 < test_movie_team) {
            show_career_options_page();
        }
        else {
            the_flag = 1;
        }
    }
    if (test_movie_palette < 0xc) {
        test_movie_palette++;
    }
    else {
        test_movie_team++;
        test_movie_palette = 0;
    }
    if (the_flag != 0) {
        play_next_test_movie();
    }
}
