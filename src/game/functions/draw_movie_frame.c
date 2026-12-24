/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004edd70.

extern short movie_palette_shift;
extern int read_movie_palette();
extern int draw_movie_runs();
extern int draw_movie_line_changes();
extern int draw_movie_word_changes();
extern int clear_movie_picture();
extern int copy_movie_picture();

int draw_movie_frame(short *buffer, int chunk)
{
    int i;
    int *the_chunk;

    for (i = 0; buffer[3] > i; i++) {
        the_chunk = (int *)chunk;
        chunk += *the_chunk;
        switch ((unsigned short)the_chunk[1]) {
        case 0xc:
            draw_movie_line_changes((int)the_chunk + 6);
            break;
        case 0xf:
            draw_movie_runs((int)the_chunk + 6);
            break;
        case 4:
            movie_palette_shift = 0;
            read_movie_palette((int)the_chunk + 6);
            break;
        case 7:
            draw_movie_word_changes((int)the_chunk + 6);
            break;
        case 0xb:
            movie_palette_shift = 2;
            read_movie_palette((int)the_chunk + 6);
            break;
        case 0xd:
            clear_movie_picture((int)the_chunk + 6);
            break;
        case 0x10:
            copy_movie_picture((int)the_chunk + 6);
            break;
        default:
            break;
        }
    }
    return 0;
}
