/* Replaces src/game/functions/write_news_story.c.
 *
 * Changed: the original reads the local variable not_set before it has a value. It and the_never_set start as 0
 * here; nothing reads the two fields they fill.
 */
#include "text.h"
#include "news.h"
#include "engine.h"
#include "driver.h"
#include "team.h"

extern unsigned char news_page_stories[];
extern unsigned char news_page_teams[];
extern int page_choice_1;
extern char team_names[];
extern unsigned char season_number;
extern char manufacturer_names[];
extern char text_buffer[];
extern int app_instance;
extern short current_year;
extern int manager_names[];
extern int component_names[];
extern int driver_name();
extern int trim_name();
extern int money_text();
extern int add_story();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int rand();
extern int sprintf();
extern int strcpy();

void write_news_story(int list, int story, int driver, int team)
{
    int this_trimmed;
    int the_trimmed;
    char trimmed[92];
    int other_team;
    int the_never_set = 0;
    int trimmed_8;
    int not_set = 0;
    char trimmed_7[72];
    struct news_story new_story_2;
    char trimmed_6[60];
    char trimmed_5[72];
    char picture_7[32];
    struct news_story *story_4;
    char this_text[92];
    char trimmed_4[72];
    int flags_9;
    int this_other_team;
    int amount;

    other_team = driver;
    this_other_team = team;
    flags_9 = 0;
    if (other_team < 0xd) {
        trim_name((int)(team_names + teams[other_team].name * 0x14), (int)trimmed_4);
        this_trimmed = (int)trimmed_4;
        trim_name(manager_names[teams[other_team].manager], (int)trimmed_6);
    }
    if (team < 0xd) {
        trim_name((int)(team_names + teams[team].name * 0x14), (int)trimmed_5);
        trimmed_8 = (int)trimmed_5;
    }
    trim_name(driver_name(other_team), (int)trimmed_7);
    the_trimmed = (int)trimmed_7;
    switch (story) {
    case 0x1a:
        sprintf((int)this_text, load_text(0x10cc));
        if (rand() * 2 / 0x7fff == 0) {
            strcpy((int)picture_7, "imgd355.pcx");
        }
        else {
            strcpy((int)picture_7, "imgd361.pcx");
        }
        break;
    case 0x36:
        sprintf((int)this_text, load_text(0x276d));
        strcpy((int)picture_7, "img28.pcx");
        break;
    case 1:
        sprintf((int)this_text, load_text(0x10cd), current_year);
        strcpy((int)picture_7, "img87.pcx");
        break;
    case 2:
        sprintf((int)this_text, load_text(0x10ce), the_trimmed);
        strcpy((int)picture_7, "img72.pcx");
        flags_9 = 3;
        break;
    case 3:
        sprintf((int)this_text, load_text(0x10cf), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img72.pcx");
        break;
    case 4:
        sprintf((int)this_text, load_text(0x10d0), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img24.pcx");
        break;
    case 5:
        sprintf((int)this_text, load_text(0x10d1), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img77.pcx");
        break;
    case 6:
        sprintf((int)this_text, load_text(0x10d2), the_trimmed, team);
        flags_9 = 3;
        strcpy((int)picture_7, "img72.pcx");
        break;
    case 0x30:
        sprintf((int)this_text, load_text(0x273e), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img72.pcx");
        break;
    case 0x31:
        sprintf((int)this_text, load_text(0x273f), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img72.pcx");
        break;
    case 0x32:
        sprintf((int)this_text, load_text(0x2740), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img72.pcx");
        break;
    case 0x33:
        sprintf((int)this_text, load_text(0x2741), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img72.pcx");
        break;
    case 7:
        sprintf((int)this_text, load_text(0x10d3), this_trimmed);
        strcpy((int)picture_7, "img63.pcx");
        break;
    case 8:
        sprintf((int)this_text, load_text(0x10d4), this_trimmed);
        strcpy((int)picture_7, "img63.pcx");
        break;
    case 9:
        sprintf((int)this_text, load_text(0x10d5), the_trimmed);
        strcpy((int)picture_7, "img77.pcx");
        flags_9 = 3;
        break;
    case 0x34:
        sprintf((int)this_text, load_text(0x2743), the_trimmed, (int)trimmed_5);
        strcpy((int)picture_7, "img25.pcx");
        flags_9 = 3;
        break;
    case 0x35:
        sprintf((int)this_text, load_text(0x2744), the_trimmed, (int)trimmed_5);
        strcpy((int)picture_7, "img25.pcx");
        flags_9 = 3;
        break;
    case 0xa:
        sprintf((int)this_text, load_text(0x10d6), the_trimmed);
        strcpy((int)picture_7, "img72.pcx");
        flags_9 = 3;
        break;
    case 0xb:
        sprintf((int)this_text, load_text(0x10d7), this_trimmed);
        flags_9 = 1;
        strcpy((int)picture_7, "img77.pcx");
        break;
    case 0xc:
        sprintf((int)this_text, load_text(0x10d8), this_trimmed);
        strcpy((int)picture_7, "img24.pcx");
        flags_9 = 1;
        break;
    case 0xd:
        trim_name((int)(manufacturer_names + engines[news_page_teams[page_choice_1 * 3]].name * 0x14), (int)trimmed);
        sprintf((int)this_text, load_text(0x10d9), (int)trimmed);
        strcpy((int)picture_7, "img28.pcx");
        break;
    case 0xe:
        sprintf((int)this_text, load_text(0x10da), this_trimmed);
        strcpy((int)picture_7, "img78.pcx");
        break;
    case 0xf:
        sprintf((int)this_text, load_text(0x10db), this_trimmed);
        strcpy((int)picture_7, "img74.pcx");
        break;
    case 0x10:
        switch (this_other_team & 3) {
        case 0:
            sprintf((int)this_text, load_text(0x10dc), this_trimmed);
            break;
        case 1:
            sprintf((int)this_text, load_text(0x10dd), this_trimmed);
            break;
        default:
            sprintf((int)this_text, load_text(0x10de), this_trimmed);
            break;
        }
        sprintf((int)picture_7, "13%c.pcx", teams[driver].livery + 0x41);
        break;
    case 0x11:
        sprintf((int)this_text, load_text(0x10df), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img28.pcx");
        break;
    case 0x12:
        sprintf((int)this_text, load_text(0x10e0), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img72.pcx");
        break;
    case 0x37:
        sprintf((int)this_text, load_text(0x2774));
        strcpy((int)picture_7, "img31.pcx");
        break;
    case 0x38:
        sprintf((int)this_text, load_text(0x2781), the_trimmed);
        flags_9 = 3;
        strcpy((int)picture_7, "img72.pcx");
        break;
    case 0x13:
        sprintf((int)this_text, load_text(0x10e1), this_trimmed);
        sprintf((int)picture_7, "13%c%c.pcx", teams[driver].livery + 0x41, teams[driver].livery + 0x61);
        break;
    case 0x14:
        sprintf((int)this_text, load_text(0x10e2), the_trimmed);
        strcpy((int)picture_7, "img72.pcx");
        flags_9 = 3;
        break;
    case 0x15:
        if (drivers[driver].absence_races <= 1 || drivers[driver].absence_races > 0xc8) {
            drivers[driver].absence_races = 2;
        }
        if (this_other_team == 0) {
            sprintf((int)this_text, load_text(0x23b4), the_trimmed, drivers[driver].absence_races);
        }
        else {
            if (this_other_team == 0x64) {
                sprintf((int)this_text, load_text(0xc84), the_trimmed);
            }
            else {
                sprintf((int)this_text, load_text(0x10e3), the_trimmed, drivers[driver].absence_races - 1);
            }
        }
        strcpy((int)picture_7, "img25.pcx");
        flags_9 = 3;
        break;
    case 0x16:
        sprintf((int)this_text, load_text(0x10f4), (int)trimmed_6, this_trimmed);
        strcpy((int)picture_7, "imgd317.pcx");
        break;
    case 0x17:
        sprintf((int)this_text, load_text(0x10f5), this_trimmed, (int)trimmed_6);
        strcpy((int)picture_7, "img16.pcx");
        break;
    case 0x18:
        sprintf((int)this_text, load_text(0x10f6), this_trimmed);
        strcpy((int)picture_7, "img87.pcx");
        break;
    case 0x19:
        sprintf((int)this_text, load_text(0x10f7), (int)trimmed_6);
        strcpy((int)picture_7, "img87.pcx");
        break;
    case 0x1f:
        sprintf((int)this_text, load_text(0x10f7), the_trimmed);
        strcpy((int)picture_7, "img72.pcx");
        flags_9 = 3;
        break;
    case 0x1b:
        sprintf((int)this_text, load_text(0x10f8), this_trimmed);
        strcpy((int)picture_7, "img74.pcx");
        break;
    case 0x1c:
        sprintf((int)this_text, load_text(0x10f9), this_trimmed);
        strcpy((int)picture_7, "img16.pcx");
        break;
    case 0x1d:
        sprintf((int)this_text, load_text(0x10fa), this_trimmed);
        strcpy((int)picture_7, "img28.pcx");
        break;
    case 0x20:
        sprintf((int)this_text, load_text(0x10fc));
        strcpy((int)picture_7, "img12519.pcx");
        break;
    case 0x2a:
        sprintf((int)this_text, load_text(0x271c));
        strcpy((int)picture_7, "img12519.pcx");
        break;
    case 0x2b:
        sprintf((int)this_text, load_text(0x271d));
        strcpy((int)picture_7, "img12519.pcx");
        break;
    case 0x2c:
        sprintf((int)this_text, load_text(0x271e), this_trimmed, component_names[team]);
        strcpy((int)picture_7, "img12519.pcx");
        break;
    case 0x21:
        sprintf((int)this_text, load_text(0x10fd), this_trimmed);
        strcpy((int)picture_7, "img12519.pcx");
        break;
    case 0x1e:
        sprintf((int)this_text, load_text(0x2393), this_trimmed);
        strcpy((int)picture_7, "imgd377.pcx");
        break;
    case 0x22:
        if (season_number == 0) {
            sprintf((int)this_text, load_text(0x1101), this_trimmed);
            strcpy((int)picture_7, "img12501.pcx");
        }
        else {
            if ((short)teams[other_team].history[season_number - 1].position > (short)teams[other_team].history[season_number].position) {
                sprintf((int)this_text, load_text(0x1100), this_trimmed);
                strcpy((int)picture_7, "img78.pcx");
            }
            else {
                if ((short)teams[other_team].history[season_number - 1].position == (short)teams[other_team].history[season_number].position) {
                    sprintf((int)this_text, load_text(0x2745), this_trimmed);
                    strcpy((int)picture_7, "img63.pcx");
                }
                else {
                    if ((short)teams[other_team].history[season_number - 1].position < (short)teams[other_team].history[season_number].position) {
                        sprintf((int)this_text, load_text(0x1102), this_trimmed);
                        strcpy((int)picture_7, "img88.pcx");
                    }
                }
            }
        }
        break;
    case 0x23:
        sprintf((int)this_text, load_text(0x2742), this_trimmed);
        sprintf((int)picture_7, "13%c.pcx", teams[driver].livery + 0x41);
        break;
    case 0x24:
        sprintf((int)this_text, load_text(0x10f6), this_trimmed);
        sprintf((int)picture_7, "leaves%c.pcx", teams[driver].livery + 0x41);
        break;
    case 0x25:
        sprintf((int)this_text, load_text(0x25f3), this_trimmed, trimmed_8);
        strcpy((int)picture_7, "img32.pcx");
        flags_9 = 1;
        break;
    case 0x26:
        sprintf((int)this_text, load_text(0x25f4), this_trimmed);
        strcpy((int)picture_7, "img12519.pcx");
        break;
    case 0x28:
        sprintf((int)this_text, load_text(0x25f5), this_trimmed, trimmed_8);
        strcpy((int)picture_7, "img12519.pcx");
        break;
    case 0x27:
        amount = team * 0x3e8;
        sprintf((int)this_text, load_text(0x25f6), this_trimmed, money_text(amount));
        strcpy((int)picture_7, "img12519.pcx");
        break;
    case 0x2d:
        sprintf((int)this_text, load_text(0x273b));
        strcpy((int)picture_7, "imgd367.pcx");
        break;
    case 0x2e:
        sprintf((int)this_text, load_text(0x273d), current_year + 1);
        strcpy((int)picture_7, "img80.pcx");
        flags_9 = 1;
        break;
    case 0x2f:
        sprintf((int)this_text, load_text(0x273c));
        strcpy((int)picture_7, "imgd316.pcx");
        break;
    default:
        sprintf((int)this_text, "Story %d not implemented!", news_page_stories[page_choice_1 * 3]);
    }
    story_4 = (struct news_story *)&new_story_2;
    strcpy((int)story_4->text, (int)this_text);
    strcpy((int)story_4->picture, (int)picture_7);
    story_4->unread_dc = not_set;
    story_4->unread_de = the_never_set;
    story_4->kind = story;
    story_4->subject = driver;
    story_4->other_subject = team;
    story_4->flags = flags_9;
    add_story(list, story_4);
}
