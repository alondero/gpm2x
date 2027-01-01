/* Replaces src/game/functions/stop_movie.c.
 *
 * Changed: tells src/port/livery.c that the movie has stopped, before the callback runs, which may start another
 * movie at once; and clears the two columns at the right edge that only the 640-wide window of the port has (a page
 * is 638 wide, so a skipped film otherwise left its colours there on every later page).
 */
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "../../platform/view.h"
#include "../livery.h"

extern unsigned int movie_file;
extern int (*movie_finished_call)();
extern unsigned int main_window;
extern unsigned int movie;
extern unsigned int window_dc;
int close_movie_script(void);

void stop_movie(int run_callback)
{
    livery_movie_stop();
    if (movie != 0) {
        KillTimer(main_window, 0x1f);
        _lclose(movie_file);
        movie = 0;
        view_clear_beside_page((HDC)window_dc);
    }
    close_movie_script();
    if (run_callback != 0) {
        (*movie_finished_call)();
    }
}
