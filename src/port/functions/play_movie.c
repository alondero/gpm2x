/* Replaces src/game/functions/play_movie.c.
 *
 * Changed: tells src/port/livery.c which movie is about to play, so that a movie of a race message is shown in the
 * colours the player chose for the liveries of its cars. With the option off, or for a movie that shows no livery of
 * the player, livery.c does nothing.
 */
#include "movie.h"
#include "../livery.h"
extern unsigned int movie_picture;
extern short movie_frame_time;
extern unsigned int movie_loops;
extern struct movie_header movie_header;
extern unsigned int movie_finished_call;
extern unsigned int movie_pixels;
extern unsigned int movie_frame;
extern unsigned int movie_x;
extern unsigned int movie_screen_x;
extern int movie_screen_y;
extern unsigned char movie_palette;
extern unsigned int movie_width;
extern unsigned int movie_y;
extern unsigned int movie_last_frame;
extern unsigned int movie_height;
extern unsigned int window_dc;
extern struct movie_header *movie;
extern unsigned short unread_movie_number_1;
extern unsigned short unread_movie_number_2;
extern unsigned int movie_played_to_end;
extern unsigned int movie_flags;
int start_movie_timer(void);
int open_movie(struct movie_header *header, char *text);
int stop_movie(int run_callback);
int next_movie_frame(void);
int open_movie_script(char *name);
unsigned int create_movie_picture(unsigned int colours);
int __stdcall WinGSetDIBColorTable(int, int, int, int);
int _stricmp();

unsigned int
play_movie(char *name, unsigned int script, int rate, unsigned int x, unsigned int y,
    unsigned int flags, unsigned int callback)
{
    int result;

    stop_movie(0);
    movie_finished_call = callback;
    movie_played_to_end = 0;
    movie_loops = 0;
    movie_flags = flags;
    result = open_movie(&movie_header, name);
    if ((result >= 0) && (0 < open_movie_script(script))) {
        livery_movie_start(name);
        if (create_movie_picture(&movie_palette) == 0) {
            stop_movie(1);
            return 0;
        }
        WinGSetDIBColorTable(window_dc, 0, 0x100, &movie_palette);
        if ((flags & 0x200) != 0) {
            unread_movie_number_1 = 0;
            unread_movie_number_2 = 0;
            movie_screen_x = 0xa0;
            movie_screen_y = 0x82;
        }
        else {
            movie_screen_x = x;
            movie_screen_y = y;
            unread_movie_number_1 = 0;
            unread_movie_number_2 = 0;
        }
        movie_x = 0;
        movie_y = 0;
        movie_picture = movie_pixels;
        movie_width = (unsigned int)movie_header.width;
        movie_height = (unsigned int)movie_header.height;
        movie = &movie_header;
        movie_last_frame = (unsigned int)movie->frames;
        if (_stricmp(name, "flis\\6b.fli") == 0) {
            movie_last_frame = 0x27;
        }
        movie_frame = 1;
        next_movie_frame();
        movie_frame_time = (unsigned short)(1000 / (int)rate);
        if (start_movie_timer() == 1) {
            return 1;
        }
    }
    return 0;
}