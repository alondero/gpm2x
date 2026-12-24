/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d3a40.

#include "speed.h"
#include "staff.h"
#include "driver.h"
#include "team.h"

extern unsigned int page_choice_2;
extern unsigned int page_choice_3;
extern unsigned char mechanic_names;
extern unsigned char team_names;
extern unsigned char engine_names;
extern unsigned char engineer_names;
extern unsigned char designer_names;
extern unsigned char driver_names;
extern unsigned char commercial_manager_names;
extern unsigned char text_colour;
int draw_number(int number, unsigned int x, unsigned int y, unsigned int font);
int draw_text(unsigned char *text, int x, int y, int font);
int fill_area(int x, int y, int width, int height, int colour);
int show_area(unsigned int x, unsigned int y, unsigned int width, unsigned int height);
char * trim_name(char *name, char *trimmed);
int sprintf();

void draw_developer_values(void)
{
    unsigned char this_trimmed [100];
    unsigned char the_trimmed [100];
    unsigned char trimmed [100];
    int y;
    char text [100];

    y = 0x2d;
    fill_area(0x140, 0x37, 0x104, 0x104, 10);
    text_colour = 0xb;
    switch(page_choice_2) {
    case 0:
        y = y + 0xf;
        draw_text(&team_names + (unsigned int)teams[page_choice_3].name * 0x14, 0x145,
            y, 0);
        sprintf(text, "Times Cheated=%d", (unsigned int)teams[page_choice_3].times_cheated);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        trim_name(&engine_names + (unsigned int)teams[page_choice_3].engine * 0x14, trimmed);
        trim_name(&engine_names + (unsigned int)teams[page_choice_3].previous_engine * 0x14, the_trimmed)
            ;
        trim_name(&engine_names + (unsigned int)teams[page_choice_3].older_engine * 0x14, this_trimmed)
            ;
        y = y + 0xf;
        draw_text("Engine:", 0x145, y, 0);
        sprintf(text, "curr=%d(%s)", (unsigned int)teams[page_choice_3].engine,
            trimmed);
        y = y + 0xf;
        draw_text(text, 0x163, y, 0);
        sprintf(text, "#-1 =%d(%s)", (unsigned int)teams[page_choice_3].previous_engine,
            the_trimmed);
        y = y + 0xf;
        draw_text(text, 0x163, y, 0);
        sprintf(text, "#-2 =%d(%s)", (unsigned int)teams[page_choice_3].older_engine,
            this_trimmed);
        y = y + 0xf;
        draw_text(text, 0x163, y, 0);
        sprintf(text, "Team morale=%d", (unsigned int)teams[page_choice_3].morale);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Cash in bank=%ld",
            teams[page_choice_3].cash);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Loan amount=%ld",
            teams[page_choice_3].loan);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Borrow=%ld", teams[page_choice_3].loan_borrow);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Repay=%ld", teams[page_choice_3].loan_repay);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Successive wins=%d", (unsigned int)teams[page_choice_3].successive_wins
            );
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        y = y + 0xf;
        draw_text("Car speeds:", 0x145, y, 0);
        draw_number((int)straight_speeds[page_choice_3][0].speed[0], 400, y, 0);
        draw_number((int)corner_speeds[page_choice_3][0].speed[0], 0x1ae, y, 0);
        y = y + 0xf;
        draw_number((int)straight_speeds[page_choice_3][1].speed[0], 400, y, 0);
        draw_number((int)corner_speeds[page_choice_3][1].speed[0], 0x1ae, y, 0);
        y = y + 0xf;
        draw_number((int)straight_speeds[page_choice_3][2].speed[0], 400, y, 0);
        draw_number((int)corner_speeds[page_choice_3][2].speed[0], 0x1ae, y, 0);
        sprintf(text, "MU points: Race = %ld   R&D = %ld",
            teams[page_choice_3].mechanics.available,
            teams[page_choice_3].mechanics.output);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        break;
    case 1:
        y = y + 0xf;
        draw_text(&designer_names + page_choice_3 * 0x14, 0x145, y, 0);
        draw_text(&team_names + designers[page_choice_3].team * 0x14, 500, y, 0);
        sprintf(text, "Salary %ld for %ld races.",
            designers[page_choice_3].salary,
            designers[page_choice_3].contract_length);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Bonus (race) %ld, Bonus(champ) %ld.",
            designers[page_choice_3].race_bonus,
            designers[page_choice_3].championship_bonus);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Dept. morale = %d.",
            (int)designers[page_choice_3].morale);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Assistant numbers = %d -> %d -> %d -> %d -> %d",
            (int)designers[page_choice_3].assistants[4],
            (int)designers[page_choice_3].assistants[3],
            (int)designers[page_choice_3].assistants[2],
            (int)designers[page_choice_3].assistants[1],
            (int)designers[page_choice_3].assistants[0]);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Assistant salarys = %ld -> %ld ->~    %ld -> %ld -> %ld",
            designers[page_choice_3].assistant_salary[4],
            designers[page_choice_3].assistant_salary[3],
            designers[page_choice_3].assistant_salary[2],
            designers[page_choice_3].assistant_salary[1],
            designers[page_choice_3].assistant_salary[0]);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        break;
    case 2:
        y = y + 0xf;
        draw_text(&engineer_names + page_choice_3 * 0x14, 0x145, y, 0);
        draw_text(&team_names + engineers[page_choice_3].team * 0x14, 500, y, 0);
        sprintf(text, "Salary %ld for %ld races.",
            engineers[page_choice_3].salary,
            engineers[page_choice_3].contract_length);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Bonus (race) %ld, Bonus(champ) %ld.",
            engineers[page_choice_3].race_bonus,
            engineers[page_choice_3].championship_bonus);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Dept. morale = %d.",
            (int)engineers[page_choice_3].morale);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Assistant numbers = %d -> %d -> %d -> %d -> %d",
            (int)engineers[page_choice_3].assistants[4],
            (int)engineers[page_choice_3].assistants[3],
            (int)engineers[page_choice_3].assistants[2],
            (int)engineers[page_choice_3].assistants[1],
            (int)engineers[page_choice_3].assistants[0]);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Assistant salarys = %ld -> %ld -> %ld~   -> %ld -> %ld",
            engineers[page_choice_3].assistant_salary[4],
            engineers[page_choice_3].assistant_salary[3],
            engineers[page_choice_3].assistant_salary[2],
            engineers[page_choice_3].assistant_salary[1],
            engineers[page_choice_3].assistant_salary[0]);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        break;
    case 3:
        y = y + 0xf;
        draw_text(&commercial_manager_names + page_choice_3 * 0x14, 0x145, y, 0);
        draw_text(&team_names + commercial_managers[page_choice_3].team * 0x14, 500, y, 0);
        sprintf(text, "Salary %ld for %ld races.",
            commercial_managers[page_choice_3].salary,
            commercial_managers[page_choice_3].contract_length);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Bonus (race) %ld, Bonus(champ) %ld.",
            commercial_managers[page_choice_3].race_bonus,
            commercial_managers[page_choice_3].championship_bonus);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Dept. morale = %d.",
            (int)commercial_managers[page_choice_3].morale);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Assistant numbers = %d -> %d -> %d -> %d -> %d",
            (int)commercial_managers[page_choice_3].assistants[4],
            (int)commercial_managers[page_choice_3].assistants[3],
            (int)commercial_managers[page_choice_3].assistants[2],
            (int)commercial_managers[page_choice_3].assistants[1],
            (int)commercial_managers[page_choice_3].assistants[0]);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Assistant salarys = %ld -> %ld -> %ld~    -> %ld -> %ld",
            commercial_managers[page_choice_3].assistant_salary[4],
            commercial_managers[page_choice_3].assistant_salary[3],
            commercial_managers[page_choice_3].assistant_salary[2],
            commercial_managers[page_choice_3].assistant_salary[1],
            commercial_managers[page_choice_3].assistant_salary[0]);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        break;
    case 4:
        y = y + 0xf;
        draw_text(&mechanic_names + page_choice_3 * 0x14, 0x145, y, 0);
        draw_text(&team_names + mechanics[page_choice_3].team * 0x14, 500, y, 0);
        sprintf(text, "Salary %ld for %ld races.",
            mechanics[page_choice_3].salary,
            mechanics[page_choice_3].contract_length);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Bonus (race) %ld, Bonus(champ) %ld.",
            mechanics[page_choice_3].race_bonus,
            mechanics[page_choice_3].championship_bonus);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Dept. morale = %d.",
            (int)mechanics[page_choice_3].morale);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Assistant numbers = %d -> %d -> %d -> %d -> %d",
            (int)mechanics[page_choice_3].assistants[4],
            (int)mechanics[page_choice_3].assistants[3],
            (int)mechanics[page_choice_3].assistants[2],
            (int)mechanics[page_choice_3].assistants[1],
            (int)mechanics[page_choice_3].assistants[0]);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Assistant salarys = %ld -> %ld -> %ld~    -> %ld -> %ld",
            mechanics[page_choice_3].assistant_salary[4],
            mechanics[page_choice_3].assistant_salary[3],
            mechanics[page_choice_3].assistant_salary[2],
            mechanics[page_choice_3].assistant_salary[1],
            mechanics[page_choice_3].assistant_salary[0]);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        break;
    case 5:
        y = y + 0xf;
        draw_text(&driver_names + page_choice_3 * 0x15, 0x145, y, 0);
        draw_text(&team_names + (unsigned int)drivers[page_choice_3].team * 0x14, 500,
            y, 0);
        sprintf(text, "Salary %ld for %d races.",
            drivers[page_choice_3].salary,
            (unsigned int)drivers[page_choice_3].contract_races);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Bonus (race) %ld, Bonus(champ) %ld.",
            drivers[page_choice_3].race_bonus,
            drivers[page_choice_3].championship_bonus);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Morale = %d.", (int)drivers[page_choice_3].morale);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        break;
    case 6:
        y = y + 0xf;
        draw_text(&driver_names + (page_choice_3 + 0x10) * 0x15, 0x145, y, 0);
        draw_text(&team_names + (unsigned int)drivers[page_choice_3 + 16].team * 0x14,
            500, y, 0);
        sprintf(text, "Salary %ld for %d races.",
            drivers[page_choice_3 + 16].salary,
            (unsigned int)drivers[page_choice_3 + 16].contract_races);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Bonus (race) %ld, Bonus(champ) %ld.",
            drivers[page_choice_3 + 16].race_bonus,
            drivers[page_choice_3 + 16].championship_bonus);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Morale = %d.",
            (int)drivers[page_choice_3 + 16].morale);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        break;
    case 7:
        y = y + 0xf;
        draw_text(&driver_names + (page_choice_3 + 0x20) * 0x15, 0x145, y, 0);
        draw_text(&team_names + (unsigned int)drivers[page_choice_3 + 32].team * 0x14,
            500, y, 0);
        sprintf(text, "Salary %ld for %d races.",
            drivers[page_choice_3 + 32].salary,
            (unsigned int)drivers[page_choice_3 + 32].contract_races);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Bonus (race) %ld, Bonus(champ) %ld.",
            drivers[page_choice_3 + 32].race_bonus,
            drivers[page_choice_3 + 32].championship_bonus);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        sprintf(text, "Morale = %d.",
            (int)drivers[page_choice_3 + 32].morale);
        y = y + 0xf;
        draw_text(text, 0x145, y, 0);
        break;
    }
    show_area(0x140, 0x37, 0x244, 0x104);
}
