/* Replaces src/game/functions/stop_movie.c.
 *
 * Changed: tells src/port/livery.c that the movie has stopped, before the callback runs, which may start another
 * movie at once.
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../livery.h"

extern unsigned int movie_file;
extern int (*movie_finished_call)();
extern unsigned int main_window;
extern unsigned int movie;
int close_movie_script(void);

void stop_movie(int run_callback)
{
    livery_movie_stop();
    if (movie != 0) {
        KillTimer(main_window, 0x1f);
        _lclose(movie_file);
        movie = 0;
    }
    close_movie_script();
    if (run_callback != 0) {
        (*movie_finished_call)();
    }
}