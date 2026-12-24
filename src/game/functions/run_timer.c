/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00402ac0.

extern char menu_mode;
extern char ui_mode;
extern unsigned char timer_call_is_running;
void run_delayed_call();
void run_page_timer();
void count_minute();
void speed_up_control_repeat();
void repeat_control();
void show_icon_label();
void count_down_to_music();
void movie_step();
void FUN_00504870();
void poll_link_messages();

void run_timer(int timer)
{
    if (timer_call_is_running != 0) {
        return;
    } else {
        timer_call_is_running = 1;
    }
    if (timer == 0xb) {
        repeat_control();
    } else if (timer == 10) {
        speed_up_control_repeat();
    } else if (timer == 3) {
        run_delayed_call();
    } else if (timer == 0x47) {
        count_down_to_music();
    } else if (timer == 1) {
        switch (ui_mode) {
        case 0xb:
        case 100:
            run_page_timer(2);
            break;
        case 10:
            run_page_timer(3);
            break;
        case 0xc:
            if (menu_mode == 10) {
                run_page_timer(3);
            } else {
                run_page_timer(2);
            }
            break;
        }
    } else if (timer == 6) {
        count_minute();
    } else if (timer == 0x1f) {
        movie_step();
    } else if (timer == 0xc) {
        show_icon_label();
    } else if (timer == 0x1e) {
        FUN_00504870();
    } else if (timer == 0x11) {
        poll_link_messages();
    }
    timer_call_is_running = 0;
}
