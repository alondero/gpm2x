/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The links between computers.
 *
 * Starting values of the original program; see README.md in this folder for what the licence covers.
 */

int network_load_is_expected = 0;
unsigned int race_page_is_opened_by_packet = 0;

char settings_file_name[24] = "GPM2MICP.INI";

unsigned char unanswered_packets = 0;
int link_is_blocked = 0;
int notice_timer_proc = 0;
int notice_timer_id = 0;

/* VK_F7. */
int chat_key = 0x76;
int chat_key_is_on = 1;
int chat_to_top_on_message = 0;
int chat_ping_on_message = 0;
int chat_centre_on_message = 0;
int chat_to_back_after_sending = 0;
int chat_ping_after_sending = 0;
int chat_is_centred = 0;

/* One bit for each player. */
unsigned char chat_targets = 15;
int serial_transfer_wanted = 0;
int file_transfer_is_open = 0;

unsigned char *baton_text = "BATON";

signed char packet_is_being_sent = 0;
char serial_link_is_busy = 0;
char file_send_requested = 0;
int batons_received = 0;
int connecting_ticks = 0;
int connection_check_ticks = 0;

extern int show_transfer_progress();
extern int transfer_idle();

int (*transfer_progress_call)() = show_transfer_progress;
int (*transfer_idle_call)() = transfer_idle;

int transfer_dialog = 0;
char chat_class_name[] = "ChatClass";
char message_class_name[] = "CMBClass";
int message_font_height = 8;
int send_packet_is_running = 0;
unsigned char serial_send_is_running = 0;
unsigned char serial_poll_is_running = 0;
int waiting_notice = 0;
int waiting_cursor_proc = 0;
int waiting_cursor_timer = 0;
int waiting_cursor_shown = 0;

unsigned char *message_font_name = "MS Sans Serif";

int poked_packet = 0;
int allocation_count = 0;
unsigned char dde_is_ready = 1;
int dde_timer_proc = 0;
int dde_timer_id = 0;

/* Team names for the DDE link (Dynamic Data Exchange, between programs on a network). */
char short_team_names[13][10] = {"Benetton", "Williams", "Ferrari", "McLaren", "Ligier", "Jordan", "Sauber", "Tyrrell", "Footwork", "Minardi", "Forti", "Cassini", "Tsunami"};

int link_machine_size = 70;
unsigned int dde_game_started = 0;
unsigned char computer_name_size = 128;
int dde_connections = 0;
int dde_role = 0;
int dde_instance = 0;
int dde_conversation = 0;
char dde_share_password_1 = 0;
char dde_share_password_2 = 0;
char dde_share_item = 0;
int network_game = 0;
int link_poll_thread = 0;
