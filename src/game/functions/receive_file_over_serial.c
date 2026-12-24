/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509c50.

#include "packet.h"
#include "network_state.h"
#include "serial_link.h"

extern char file_send_is_stored;
extern int notice_kind;
extern int notice_answer;
extern int sent_file_kind;
extern int page_flags;
extern int page_event;
extern int file_transfer_is_open;
extern char serial_link_is_busy;
extern int transfer_progress_call;
extern int transfer_idle_call;
extern int transfer_dialog;
int clear_icon_bar();
int notice_dialog();
void clear_shown_transfer();
void __fastcall set_transfer_idle_call(int value);
int receive_by_zmodem();
__declspec(dllimport) int __stdcall CreateDialogParamA(int instance, int name, int owner, int proc, int param);
__declspec(dllimport) int __stdcall DestroyWindow(int handle);

void receive_file_over_serial(void)
{
    int this_rr;
    int the_owner;
    int cb_7;
    struct packet_header header;
    struct serial_link *link;

    the_owner = network.window;
    serial_link_is_busy = 1;
    file_transfer_is_open = 1;
    clear_shown_transfer();
    notice_kind = 1;
    notice_answer = 0;
    link = (struct serial_link *)network.app;
    set_transfer_idle_call(transfer_idle_call);
    cb_7 = (int)notice_dialog;
    transfer_dialog = CreateDialogParamA(0, 0x6d, the_owner, cb_7, 0);
    this_rr = receive_by_zmodem(link->port, 0, transfer_progress_call, 0);
    DestroyWindow(transfer_dialog);
    serial_link_is_busy = 0;
    file_send_is_stored = 0;
    file_transfer_is_open = 0;
    header.type = sent_file_kind;
    network.packet_handler(&header, 0);
    clear_icon_bar();
    page_flags = 0x10;
    page_event = 3;
}
