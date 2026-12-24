/* Replaces src/game/functions/write_game.c.
 *
 * Changed: the original has no return here and gave back what was left in the register eax: a number of bytes,
 * when everything was written. Callers only ask whether it is 0.
 */
#include "rules.h"
#include "engine.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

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

int write_game(int file)
{
    short the_buffer;
    short the_flag;
    int the_count;

    the_count = 0;
    if (_lwrite(file, "GPM: v2.00-XX", 0xe) == -1) {
        return 0;
    }
    the_flag = 1;
    _lwrite(file, (int)&the_flag, 2);
    the_buffer = 3;
    _lwrite(file, (int)&the_buffer, 2);
    the_count = 0x12;
    if (_lwrite(file, (int)&rules, 0x60) == -1) {
        return 0;
    }
    the_count += 0x60;
    if (_lwrite(file, (int)currency_choice, 0xc) == -1) {
        return 0;
    }
    the_count += 0xc;
    if (_lwrite(file, (int)points_for_place, 0x2c) == -1) {
        return 0;
    }
    the_count += 0x2c;
    if (_lwrite(file, (int)team_names, 0x118) == -1) {
        return 0;
    }
    the_count += 0x118;
    if (_lwrite(file, (int)driver_names, 0x67b) == -1) {
        return 0;
    }
    the_count += 0x67b;
    if (_lwrite(file, (int)designer_names, 0x294) == -1) {
        return 0;
    }
    the_count += 0x294;
    if (_lwrite(file, (int)engineer_names, 0x294) == -1) {
        return 0;
    }
    the_count += 0x294;
    if (_lwrite(file, (int)mechanic_names, 0x294) == -1) {
        return 0;
    }
    the_count += 0x294;
    if (_lwrite(file, (int)commercial_manager_names, 0x294) == -1) {
        return 0;
    }
    the_count += 0x294;
    if (_lwrite(file, (int)engine_names, 0x140) == -1) {
        return 0;
    }
    the_count += 0x140;
    if (_lwrite(file, (int)manufacturer_names, 0x140) == -1) {
        return 0;
    }
    the_count += 0x140;
    write_names(file, (int)manager_names, 0x10);
    for (the_flag = 0; the_flag < 0xe; the_flag++) {
        if (_lwrite(file, (int)(&teams[the_flag]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[the_flag].manager), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[the_flag].engine), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[the_flag].logo), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[the_flag].livery), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[the_flag].own_number), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[the_flag].home_circuit), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[the_flag].home_country), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&teams[the_flag].control), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(teams[the_flag].car_number), 3) == -1) {
            return 0;
        }
        the_count += 3;
    }
    for (the_flag = 0; the_flag < 0x4e; the_flag++) {
        if (_lwrite(file, (int)(&drivers[the_flag].character), 0xc) == -1) {
            return 0;
        }
        the_count += 0xc;
        if (_lwrite(file, (int)(&drivers[the_flag]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[the_flag].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[the_flag].seat), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[the_flag].age), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[the_flag].pays_to_drive), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&drivers[the_flag].asking_price), 4) == -1) {
            return 0;
        }
        the_count += 4;
        if (_lwrite(file, (int)(&drivers[the_flag].salary), 4) == -1) {
            return 0;
        }
        the_count += 4;
        if (_lwrite(file, (int)(&drivers[the_flag].race_bonus), 4) == -1) {
            return 0;
        }
        the_count += 4;
        if (_lwrite(file, (int)(&drivers[the_flag].championship_bonus), 4) == -1) {
            return 0;
        }
        the_count += 4;
        if (_lwrite(file, (int)(&drivers[the_flag].races), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[the_flag].wins), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[the_flag].points), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[the_flag].poles), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[the_flag].fastest_laps), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[the_flag].points_finishes), 2) == -1) {
            return 0;
        }
        the_count += 2;
        if (_lwrite(file, (int)(&drivers[the_flag].championships), 1) == -1) {
            return 0;
        }
        the_count++;
    }
    for (the_flag = 0; the_flag < 0x10; the_flag++) {
        if (_lwrite(file, (int)(&engines[the_flag].quality), 1) == -1) {
            return 0;
        }
        the_count++;
    }
    for (the_flag = 0; the_flag < 0x20; the_flag++) {
        if (_lwrite(file, (int)(&designers[the_flag].ability), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&designers[the_flag].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&designers[the_flag]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&engineers[the_flag].ability), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&engineers[the_flag].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&engineers[the_flag]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&mechanics[the_flag].ability), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&mechanics[the_flag].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&mechanics[the_flag]), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&commercial_managers[the_flag].ability), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&commercial_managers[the_flag].team), 1) == -1) {
            return 0;
        }
        the_count++;
        if (_lwrite(file, (int)(&commercial_managers[the_flag]), 1) == -1) {
            return 0;
        }
        the_count++;
    }
    return 1;
}
