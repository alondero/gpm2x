/* Resolves the active window handle for the HUD compositor from GPM2's window table. */
#include "window.h"
#include "hud_bridge.h"

extern int current_window;
extern int main_window;

void *hud_current_window_handle(void)
{
    if (current_window >= 0 && current_window < 7 && windows[current_window].handle != 0) {
        return (void *)windows[current_window].handle;
    }
    return (void *)main_window;
}

void *hud_main_window_handle(void)
{
    return (void *)main_window;
}
