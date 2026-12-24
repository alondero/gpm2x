/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509b20.

#include "packet.h"
#include "network_state.h"
#include "serial_link.h"

extern char file_send_is_stored;
extern int notice_kind;
extern int notice_answer;
extern char file_send_failures;
extern int file_being_sent;
extern int sent_file_kind;
extern int sent_file_target;
extern int sent_file_data;
extern int sent_file_name;
extern int page_flags;
extern int page_event;
extern int serial_transfer_wanted;
extern int file_transfer_is_open;
extern char serial_link_is_busy;
extern char file_send_requested;
extern int transfer_idle_call;
extern int transfer_dialog;
int clear_icon_bar();
int notice_dialog();
int file_transfer_message();
int show_transfer_progress();
void close_waiting_notice();
void __fastcall set_transfer_idle_call(int value);
int send_by_zmodem();
__declspec(dllimport) int __stdcall CreateDialogParamA(int instance, int name, int owner, int proc, int param);
__declspec(dllimport) int __stdcall DestroyWindow(int handle);

void send_file_over_serial(void)
{
    int this_rr;
    int the_owner;
    int cb_7;
    struct serial_link *link;
    struct packet_header header;
    int ptr_2;

    the_owner = network.window;
    file_send_requested = 0;
    serial_link_is_busy = 1;
    file_transfer_is_open = 1;
    file_send_failures = 0;
    link = (struct serial_link *)network.app;
    ptr_2 = (int)&file_being_sent;
    sent_file_data = ptr_2;
    notice_kind = 1;
    notice_answer = 0;
    set_transfer_idle_call(transfer_idle_call);
    cb_7 = (int)notice_dialog;
    transfer_dialog = CreateDialogParamA(0, 0x6d, the_owner, cb_7, 1);
    this_rr = send_by_zmodem(link->port, (int)&sent_file_name, (int)file_transfer_message, (int)show_transfer_progress, 0);
    DestroyWindow(transfer_dialog);
    serial_link_is_busy = 0;
    file_transfer_is_open = 0;
    close_waiting_notice();
    file_send_is_stored = 0;
    serial_transfer_wanted = 0;
    if (sent_file_target == 0xfb) {
        header.type = sent_file_kind;
        network.packet_handler(&header, 0);
        clear_icon_bar();
        page_flags = 0x10;
        page_event = 3;
    }
}
