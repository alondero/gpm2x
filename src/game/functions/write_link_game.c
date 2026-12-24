/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004afd40.

#include "network_state.h"
#include "driver.h"
#include "engine.h"
#include "staff.h"
#include "team.h"
#include "network.h"

extern char mechanic_names[];
extern char team_names[];
extern char engine_names[];
extern char engineer_names[];
extern char designer_names[];
extern char driver_names[];
extern char commercial_manager_names[];
extern char points_for_place[];
extern char manufacturer_names[];
extern char currency_choice[];
extern char manager_names[];
extern int write_names();
__declspec(dllimport) int __stdcall _lwrite(int, int, int);

int write_link_game(int file)
{
    short i;

    if (_lwrite(file, "GPM: v2.00-XX", 0xe) == -1) {
        return 0;
    }
    i = 1;
    _lwrite(file, (int)&i, 2);
    i = 3;
    _lwrite(file, (int)&i, 2);
    if (network.mode != 0) {
        i = network.mode;
    }
    else {
        i = 0;
    }
    _lwrite(file, (int)&i, 2);
    i = network.players;
    _lwrite(file, (int)&i, 2);
    for (i = 0; i < 4; i++) {
        _lwrite(file, (int)(link_machines[i].name), 0x14);
    }
    if (_lwrite(file, (int)teams, 0xca90) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)drivers, 0x3504) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)currency_choice, 0xc) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)points_for_place, 0x2c) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)team_names, 0x118) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)driver_names, 0x67b) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)designer_names, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)engineer_names, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)mechanic_names, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)commercial_manager_names, 0x294) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)engine_names, 0x140) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)manufacturer_names, 0x140) == -1) {
        return 0;
    }
    write_names(file, (int)manager_names, 0x10);
    if (_lwrite(file, (int)designers, 0x980) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)engineers, 0x980) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)mechanics, 0x980) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)commercial_managers, 0x9c0) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)drivers, 0x3504) == -1) {
        return 0;
    }
    if (_lwrite(file, (int)engines, 0x200) == -1) {
        return 0;
    }
    return 1;
}
