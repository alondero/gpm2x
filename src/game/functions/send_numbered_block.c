/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509d50.

#define _CRTIMP
#include <windows.h>
#include "network_state.h"

extern char game_folder[];

int sprintf();
void send_file();
void send_packet();

void send_numbered_block(int target, int type, int buffer_2, void *buffer, int size)
{
    char *this_copy;
    char this_path[100];
    int the_fd;

    if (network.mode == 0x63 || network.mode == 1) {
        sprintf(this_path, "%s\\DataFile.tmp", game_folder);
        the_fd = _lcreat(this_path, 0);
        _lwrite(the_fd, (char *)&buffer_2, 4);
        _lwrite(the_fd, buffer, size);
        _lclose(the_fd);
        send_file(target, this_path, type);
    } else {
        this_copy = (char *)malloc(size + 4);
        if (this_copy != 0) {
            *(int *)this_copy = buffer_2;
            memcpy(this_copy + 4, buffer, size);
            size += 4;
            send_packet(type, 0, target, 0, this_copy, size);
            free(this_copy);
        }
    }
}
