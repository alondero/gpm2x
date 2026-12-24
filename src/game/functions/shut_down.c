/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00401490.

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
