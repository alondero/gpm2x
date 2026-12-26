/* Replaces src/game/functions/shut_down.c.
 *
 * Changed: closes the mixer of src/platform/audio.c.
 */
#include "../../platform/audio.h"
#include "settings.h"

extern int memory_dc;
extern int shutting_down;
int save_file();
int stop_page_timer();
int resume_page_timer();
int free_buffers();
int stop_time_limit();
int switch_system_colours();
int free_memory_dc();
int free_track_pictures();
int free_race_cars();
int stop_wave();
int unregister_window_class();
int end_link();

void shut_down(void)
{
    stop_wave();
    audio_shut_down();
    stop_page_timer();
    resume_page_timer();
    stop_time_limit();
    unregister_window_class();
    end_link();
    save_file("scr_cfg.scg", &settings, 0x76);
    free_track_pictures();
    free_race_cars();
    if (memory_dc != 0) {
        free_memory_dc(memory_dc);
    }
    if (shutting_down != 0) {
        switch_system_colours(0);
    }
    free_buffers();
}
