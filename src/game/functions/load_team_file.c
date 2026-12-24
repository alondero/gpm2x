/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005022e0.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "transport.h"
#include "staff.h"
#include "chassis.h"
#include "team.h"

void load_team_file(LPCSTR name)
{
    unsigned char buffer_6[24];
    unsigned char *this_buffer;
    int other_assistant;
    int e;
    unsigned int team;
    HFILE file_2;

    file_2 = _lopen(name, 0);
    if (file_2 != -1) {
        _lread(file_2, &team, 4);
        _lread(file_2, &teams[team], 0xe78);
        _lread(file_2, team_transport[team].taken, 0x62);
        _lread(file_2, &chassis[team][0], sizeof(struct chassis));
        _lread(file_2, &chassis[team][1], sizeof(struct chassis));
        _lread(file_2, &chassis[team][2], sizeof(struct chassis));
        _lread(file_2, buffer_6, 0x18);
        this_buffer = buffer_6;
        for (e = 0; e < 4; e = e + 1) {
            team = (unsigned int)*this_buffer;
            this_buffer = this_buffer + 1;
            switch(e) {
            case 0:
                for (other_assistant = 0; other_assistant < 5; other_assistant = other_assistant + 1) {
                    designers[team].assistants[other_assistant] = (unsigned short)*this_buffer;
                    this_buffer = this_buffer + 1;
                }
                break;
            case 1:
                for (other_assistant = 0; other_assistant < 5; other_assistant = other_assistant + 1) {
                    engineers[team].assistants[other_assistant] = (unsigned short)*this_buffer;
                    this_buffer = this_buffer + 1;
                }
                break;
            case 2:
                for (other_assistant = 0; other_assistant < 5; other_assistant = other_assistant + 1) {
                    mechanics[team].assistants[other_assistant] = (unsigned short)*this_buffer;
                    this_buffer = this_buffer + 1;
                }
                break;
            case 3:
                for (other_assistant = 0; other_assistant < 5; other_assistant = other_assistant + 1) {
                    commercial_managers[team].assistants[other_assistant] = (unsigned short)*this_buffer;
                    this_buffer = this_buffer + 1;
                }
                break;
            }
        }
        _lclose(file_2);
    }
}
