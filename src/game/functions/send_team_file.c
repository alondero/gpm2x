/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00504160.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#include <windows.h>
#undef sprintf
#include "staff.h"
#include "transport.h"
#include "chassis.h"
#include "team.h"

extern unsigned char game_folder;
int find_department_head(unsigned int kind, unsigned int team);
int send_file(unsigned int target, LPCSTR name, unsigned char kind);
int sprintf();

void send_team_file(unsigned int target, int team, unsigned int kind)
{
    struct {
        HFILE file;
        CHAR *next_byte;
        char path[100];
        int place;
    } data_file;
    int the_outer;
    int the_result;
    CHAR the_output[24];

    sprintf(data_file.path, "%s\\DataFile.tmp", &game_folder);
    data_file.file = _lcreat(data_file.path, 0);
    _lwrite(data_file.file, (LPCCH)&team, 4);
    _lwrite(data_file.file, &teams[team], 0xe78);
    _lwrite(data_file.file, team_transport[team].taken, 0x62);
    _lwrite(data_file.file, &chassis[team][0], sizeof(struct chassis));
    _lwrite(data_file.file, &chassis[team][1], sizeof(struct chassis));
    _lwrite(data_file.file, &chassis[team][2], sizeof(struct chassis));
    data_file.next_byte = the_output;
    for (the_outer = 0; the_outer < 4; the_outer = the_outer + 1) {
        the_result = find_department_head(the_outer + 4, team);
        *data_file.next_byte = (CHAR)the_result;
        data_file.next_byte = data_file.next_byte + 1;
        switch(the_outer) {
        case 0:
            for (data_file.place = 0; data_file.place < 5; data_file.place = data_file.place + 1) {
                *data_file.next_byte = designers[data_file.place * 0 + the_result].assistants[data_file.place];
                data_file.next_byte = data_file.next_byte + 1;
            }
            break;
        case 1:
            for (data_file.place = 0; data_file.place < 5; data_file.place = data_file.place + 1) {
                *data_file.next_byte = engineers[data_file.place * 0 + the_result].assistants[data_file.place];
                data_file.next_byte = data_file.next_byte + 1;
            }
            break;
        case 2:
            for (data_file.place = 0; data_file.place < 5; data_file.place = data_file.place + 1) {
                *data_file.next_byte = mechanics[data_file.place * 0 + the_result].assistants[data_file.place];
                data_file.next_byte = data_file.next_byte + 1;
            }
            break;
        case 3:
            for (data_file.place = 0; data_file.place < 5; data_file.place = data_file.place + 1) {
                *data_file.next_byte = commercial_managers[the_result].assistants[data_file.place];
                data_file.next_byte = data_file.next_byte + 1;
            }
        default:
            break;
        }
    }
    _lwrite(data_file.file, the_output, 0x18);
    _lclose(data_file.file);
    send_file(target, data_file.path, kind);
}
