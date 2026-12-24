/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0045d3f0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "text.h"
#include "track.h"
#include "staff.h"
#include "window.h"
#include "team.h"

extern char wind_tunnel_target_drop;
extern short player_team;
extern int wind_tunnel_corner_speed;
extern int app_instance;
extern char text_buffer[];
extern int main_window;
extern char tunnel_point_count;
extern int wind_tunnel_state;
extern short tunnel_point;
extern int wind_tunnel_straight_speed;
extern char wind_tunnel_was_used;
extern char tunnel_points;
extern int graphics_buffer;
extern int control_pictures;
extern int weather_now;
unsigned int load_file(LPCSTR name, LPVOID buffer, UINT size);
int ignore_key(void);
int find_designer(int team);
int find_engineer(int team);
int find_mechanic(int team);
unsigned int show_message(unsigned int handle, char *text, char *title, unsigned int flags);
int open_page(unsigned int draw, unsigned int handler, unsigned int key_handler);
int add_control(unsigned int value, unsigned int label, unsigned int x, int y, int tiles, unsigned int key, unsigned int key_position, unsigned int picture, unsigned int flags);
int add_press_hotspot(unsigned int value, unsigned int x, unsigned int y, unsigned int width, unsigned int height);
int show_page(unsigned int flags);
int add_icon_bar(void);
int work_out_performance(int for_race);
int draw_wind_tunnel_page(void);
int wind_tunnel_page_action(void);
unsigned char * money_text(unsigned int amount);
unsigned int take_mechanics_work(int team, int work);
int sprintf();

void show_wind_tunnel_page(void)
{
    HFILE hFile;
    char kept_wing_angle;
    char text_k[200];

    if (teams[player_team].facility_state[3] != 2) {
        sprintf(text_k, load_text(0x1d24), money_text(50000));
        if (show_message(main_window, text_k, load_text(0x1d25), 4) == 7) {
            return;
        }
    }
    take_mechanics_work((int)player_team, 0x32);
    kept_wing_angle = current_track.wing_angle;
    current_track.wing_angle = 1;
    weather_now = 0;
    work_out_performance(0);
    current_track.wing_angle = kept_wing_angle;
    hFile = _lopen("tunnel1.wtd", 0);
    _lread(hFile, &tunnel_point_count, 2);
    _lread(hFile, &tunnel_points, 0x960);
    _lclose(hFile);
    wind_tunnel_was_used = 0;
    tunnel_point = 0;
    wind_tunnel_state = 0;
    wind_tunnel_target_drop = 0x1e - (engineers[find_engineer((int)player_team)].ability +
        mechanics[find_mechanic((int)player_team)].ability +
        designers[find_designer((int)player_team)].ability);
    wind_tunnel_target_drop = 0;
    wind_tunnel_straight_speed = 0;
    wind_tunnel_corner_speed = wind_tunnel_straight_speed;
    control_pictures = graphics_buffer;
    load_file("continue.edy", graphics_buffer, 0x14a0);
    load_file("windbutt.edy", control_pictures + 0x14a0, 0x2940);
    open_page(draw_wind_tunnel_page, wind_tunnel_page_action, ignore_key);
    add_control(0, "", 0x23a, 0x199, 4, 0x400d, 0, 1, 0);
    add_control(0, "", 0x1ae, 0x199, 4, 0x20, 0, 3, 0);
    add_control(0, "", 500, 0x199, 4, 0x401b, 0, 5, 0);
    add_press_hotspot(0, 0x1e7, 0x14, 0x41, 0x49);
    add_press_hotspot(0, 0x22d, 0x14, 0x41, 0x49);
    add_icon_bar();
    show_page(0);
}
