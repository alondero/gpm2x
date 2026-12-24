/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* What the screen, menus and controls start with.
 *
 * Starting values of the original program; see README.md in this folder for what the licence covers.
 */

unsigned int open_message_box = 0;
unsigned char game_is_starting = 1;

/* Folder that load_file puts before a file name. */
char media_folder[40] = "c:\\gpm\\";

char app_title[] = "Grand Prix Manager 2";
char help_file_name[] = "gpmhelp.hlp";
int shutting_down = 1;
int test_palette_kind = 2;
unsigned char developer_mode = 0;
int timer_is_running = 0;

/* Milliseconds; only one timer is used. */
int timer_periods[1] = {0};

int timer_is_held = 0;
char mouse_readout_is_on = 0;
char open_menu_number = 0;
int pressed_key = 0;
char page_background = 0;
char timer_call_is_running = 0;
int panel_control_count = 0;
int panel_flags = 0;

/* 9999 is no control or line, here and below. */
int panel_control = 9999;
int panel_event = 0;
int drawn_panel_control_state = 0;
unsigned char saved_area_count = 0;
int link_timer_procedure = 0;
int link_timer = 0;
char team_bar_shown = 0;
int menu_needs_redraw = 1;
int menu_line_shown = 9999;
int highlighted_line = 9999;
unsigned char toolbar_old_style_choice = 1;
unsigned char exit_was_asked = 0;
int test_letter = 0;
char window_title_prefix[] = "GPM2 - ";

/* Drop-down lists by menu: how many lines, and the string number of the first; 0 where code writes the lines itself. */
unsigned short drop_down_menu_lines[22] = {5, 3, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 10, 5, 5, 5, 5, 6, 2};

int drop_down_menu_strings[22] = {
    7355, 7360, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7620, 9843, 15031, 15031, 15031, 15031, 7571, 15166
};

/* The same for the menus of the toolbar. */
unsigned char toolbar_menu_lines[11] = {7, 6, 6, 3, 4, 1, 1, 3, 1, 4, 5};

int toolbar_menu_strings[11] = {9560, 9515, 9521, 9535, 9570, 0, 0, 9528, 0, 9550, 9542};

int message_box_state = 0;
int message_box_is_active = 0;

/* Colours that the game changes in Windows while it runs: the COLOR_ numbers for SetSysColors, then the values. */
int system_colour_numbers[19] = {10, 2, 12, 1, 15, 16, 18, 9, 17, 13, 14, 11, 3, 4, 7, 0, 5, 6, 8};

unsigned int game_system_colours[19] = {
    0x000000, 0xffffff, 0xffffff, 0xffffff, 0xffffff, 0x000000, 0x000000, 0x000000, 0x000000, 0x000000,
    0xffffff, 0xffffff, 0xffffff, 0xffffff, 0x000000, 0xffffff, 0xffffff, 0x000000, 0x000000
};

unsigned int old_bitmap = 0;
int page_is_opening = 0;
int control_count = 0;
int active_control = 9999;
unsigned int icon_label_is_shown = 0;
unsigned int drawn_control_state = 0;
unsigned char last_icon_button = 1;
char icon_button = 2;
int last_text_field = 0;
char insurance_page_seen = 0;
unsigned char new_parts_shown = 0;
int test_picture_handle = 0;
int test_picture = 0;
char test_picture_number = 0;
int developer_button_is_held = 0;
unsigned int tag_beat = 0;
int movie = 0;
int title_picture_number = 0;
char windows_are_shown = 1;
unsigned int window_before_hiding = 0;
int windows_shown_count = 0;
char child_class_name[] = "ChildClass";
int current_window = 0;
unsigned char window_stack_depth = 0;
char debug_class_name[] = "DebugWin";

/* What each kind of message in the debug window is called (debug_kind_name). */
char debug_kind_names[11][20] = {"String ", "Assert ", "Char   ", "Int    ", "Dword  ", "*Mouse ", "Load   ", "Save   ", "Sprite ", "Font   ", "Var    "};
