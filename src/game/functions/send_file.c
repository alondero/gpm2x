/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005068a0.

#include "network_state.h"
#include "link_settings.h"
#include "message_type.h"

extern char packet_buffer[];
extern char sent_file_name[];
extern char file_send_is_stored;
extern char file_being_sent[];
extern int sent_file_kind;
extern int sent_file_target;
extern int serial_transfer_wanted;
extern int send_packet();
extern int wait_for_network();
extern int write_link_packet();
extern int copy_file();
__declspec(dllimport) int __stdcall Sleep(int);
__declspec(dllimport) int __stdcall _hread(int, int, int);
__declspec(dllimport) int __stdcall _lclose(int);
__declspec(dllimport) int __stdcall _llseek(int, int, int);
__declspec(dllimport) int __stdcall _lopen(int, int);
extern int free();
extern int malloc();
extern int sprintf();
extern int strcpy();
extern int strrchr();

void send_file(int target, int name, int kind)
{
    int unread_8;
    int bytes_read;
    char *this_data;
    int file_block_size_6;
    int last_slash;
    int the_file;
    int the_block;
    char this_text[200];

    goto LAB_00506937;
    strcpy((int)sent_file_name, name);
    last_slash = strrchr(name, 0x5c);
    if (last_slash != 0) {
        strcpy((int)file_being_sent, last_slash + 1);
    }
    else {
        strcpy((int)file_being_sent, name);
    }
    sent_file_kind = kind;
    sent_file_target = target;
    serial_transfer_wanted = 0;
    file_send_is_stored = 0;
    write_link_packet(4, 0);
    return;
LAB_00506937:
    ;
    goto LAB_005069e7;
    last_slash = strrchr(name, 0x5c);
    if (last_slash != 0) {
        last_slash++;
    }
    else {
        last_slash = name;
    }
    sprintf((int)this_text, "%sTempFile.Pl%d", (int)link_settings.folder, network.player);
    copy_file(name, (int)this_text);
    *(char *)packet_buffer = 2;
    packet_buffer[1] = (char)kind;
    sprintf((int)(packet_buffer + 2), "TempFile.Pl%d", network.player);
    send_packet(SM_MSG_LOAD_NET_FILE, 0, target, 0, (int)packet_buffer, 0x80);
    return;
LAB_005069e7:
    ;
    the_file = _lopen(name, 0x10);
    unread_8 = _llseek(the_file, 0, 2);
    file_block_size_6 = link_settings.file_block_size;
    this_data = (char *)malloc(link_settings.file_block_size + 3);
    if (this_data != 0) {
        send_packet(SM_MSG_LOAD_FILE_PROMPT, 0, target, 0, (int)&the_block, 1);
        wait_for_network(0x7d0);
        the_block = 0;
        *this_data = 3;
        this_data[1] = (char)kind;
        _llseek(the_file, 0, 0);
        do {
            this_data[2] = (char)the_block;
            bytes_read = _hread(the_file, this_data + 3, file_block_size_6);
            if (file_block_size_6 != bytes_read) {
                this_data[2] = (unsigned char)this_data[2] | 0x80;
            }
            send_packet(SM_MSG_LOAD_NET_FILE, 0, target, 0, this_data, bytes_read + 3);
            the_block++;
            if (link_settings.service_kind == 2) {
                Sleep(0x14);
            }
        } while (file_block_size_6 == bytes_read);
    }
    free(this_data);
    _lclose(the_file);
}
