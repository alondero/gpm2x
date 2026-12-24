/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0040bd30.

#include "rect.h"
#include "team.h"
#include "settings.h"

extern short page_context;
extern char flag_picture[];
extern int page_choice_1;
extern char team_names[];
extern char manufacturer_names[];
extern char team_logo[];
extern short player_team;
extern char text_colour;
extern int page_subject;
extern char page_background;
extern char team_bar_shown;
extern int load_file_block(int, int, int, char);
extern int draw_text();
extern int draw_next_race_bar();
extern int text_width();
extern int draw_picture();
extern int shade_page_area();
extern int draw_menu_titles();
extern int load_team_logo();
extern int office_picture_name();
extern int load_backdrop();
extern int save_screen();
extern int restore_screen();
extern int load_page_picture_area();
extern int draw_icon_bar();
extern int engine_for_page();
extern int draw_race_flag();
extern int memcpy();
extern int strcat();

void draw_page_background(char background)
{
    int old_colour_6;
    int text_layout_3;
    int m;
    unsigned short work_percent;
    struct rect shown_area;
    int x;
    int this_flag;
    int engine_7;
    char pictures_2[1024];
    int team_colour_5;
    int team_3;
    char this_name[260];
    unsigned char flag_3;
    int x_2;
    int b;
    int unread_i;
    int unread_9;
    int x_a;
    int this_y;

    flag_3 = 1;
    unread_9 = 0;
    x_a = 0x1e;
    b = 0x186;
    x = 0;
    this_y = 0;
    team_3 = player_team;
    unread_i = 0;
    team_colour_5 = 0xe0;
    this_flag = 0;
    engine_7 = -1;
    memcpy((int)pictures_2, (int)team_logo, 0x400);
    this_name[0] = 0;
    engine_7 = engine_for_page(player_team);
    switch (background) {
    case 0xc:
        strcat((int)this_name, "carint.pcx");
        b = 0x189;
        x_a = 9;
        team_3 = page_choice_1;
        if (page_context == 5 || page_context == 7) {
            flag_3 = 0;
        }
        break;
    case 0xb:
        strcat((int)this_name, "carext.pcx");
        b = 0x189;
        x_a = 9;
        team_3 = page_choice_1;
        if (page_context == 5 || page_context == 7) {
            flag_3 = 0;
        }
        break;
    case 0xa:
        b = 0x189;
        x_a = 0x13;
        strcat((int)this_name, "bench2.pcx");
        team_3 = page_choice_1;
        if (page_context == 5 || page_context == 7) {
            flag_3 = 0;
        }
        break;
    case 0x5c:
        strcat((int)this_name, "carsetup.pcx");
        b = 0x189;
        x_a = 9;
        team_3 = page_choice_1;
        if (page_context == 5 || page_context == 7) {
            flag_3 = 0;
        }
        break;
    case 0x5d:
        x_a = 0;
        strcat((int)this_name, "drsetup.pcx");
        break;
    case 0x41:
        this_flag = 1;
        strcat((int)this_name, "blankbk.pcx");
        break;
    case 0x45:
        strcat((int)this_name, "blankbk1.pcx");
        this_flag = 1;
        break;
    case 0x42:
        strcat((int)this_name, "site.pcx");
        this_flag = 0;
        break;
    case 0x35:
        strcat((int)this_name, "wind.pcx");
        break;
    case 0x5b:
        if (page_context != 0) {
            flag_3 = 0;
        }
        if (page_context != 7) {
            this_flag = 1;
        }
        else {
            x_a = 0x16;
        }
        strcat((int)this_name, "mechrep.pcx");
        break;
    case 0x51:
        this_flag = 1;
        strcat((int)this_name, "buyparts.pcx");
        this_flag = 1;
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        break;
    case 2:
        strcat((int)this_name, "cd2.pcx");
        this_flag = 1;
        b += 2;
        break;
    case 3:
        strcat((int)this_name, "ce2.pcx");
        this_flag = 1;
        b += 2;
        break;
    case 4:
        strcat((int)this_name, "cm2.pcx");
        this_flag = 1;
        b += 2;
        break;
    case 5:
        strcat((int)this_name, "cman2.pcx");
        this_flag = 1;
        b += 2;
        break;
    case 6:
        strcat((int)this_name, "perdr.pcx");
        x_a = -1;
        x = 5;
        this_y = 0x1ae;
        team_3 = page_subject;
        this_flag = 1;
        engine_7 = engine_for_page(team_3);
        break;
    case 0x2c:
        x_a = 0x1e;
        strcat((int)this_name, "injured.pcx");
        this_flag = 1;
        break;
    case 8:
        strcat((int)this_name, "approdrv.pcx");
        x_a = 0;
        break;
    case 9:
        strcat((int)this_name, "drrenew.pcx");
        x_a = 0;
        break;
    case 7:
        strcat((int)this_name, "approper.pcx");
        x_a = 0;
        break;
    case 0x20:
        x_a = 0x75;
        this_flag = 1;
        strcat((int)this_name, "peracc.pcx");
        flag_3 = 0;
        break;
    case 0x23:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "res_dr.pcx");
        break;
    case 0x24:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "res_tm.pcx");
        break;
    case 0x3c:
        if (page_context == 0xa) {
            flag_3 = 0;
            x_a = 0;
        }
        else {
            this_flag = 1;
        }
        strcat((int)this_name, "pastwins.pcx");
        break;
    case 0x21:
        flag_3 = 0;
    case 0x22:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "lastrace.pcx");
        break;
    case 0x66:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "lastpit.pcx");
        break;
    case 0x67:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "lastlap.pcx");
        break;
    case 0x68:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "lastpos.pcx");
        break;
    case 0x3b:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "dyearly.pcx");
        break;
    case 0x53:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "dyearly7.pcx");
        break;
    case 0x4b:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "res_dr2.pcx");
        break;
    case 0x4c:
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        x_a = 0;
        strcat((int)this_name, "res_tm2.pcx");
        break;
    case 0x29:
        flag_3 = 0;
        this_flag = 1;
        strcat((int)this_name, "lifetime.pcx");
        break;
    case 0x3e:
        this_flag = 1;
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        strcat((int)this_name, "achieve.pcx");
        break;
    case 0x14:
        this_flag = 1;
        x_a = 0x24;
        b += 2;
        strcat((int)this_name, "rad_des.pcx");
        break;
    case 0x62:
        strcat((int)this_name, "rad_proj.pcx");
        x_a = 0x24;
        b += 2;
        break;
    case 0x15:
        this_flag = 1;
        strcat((int)this_name, "rad_mech.pcx");
        break;
    case 0x27:
        this_flag = 1;
        strcat((int)this_name, "rad_spy.pcx");
        break;
    case 0x28:
        this_flag = 1;
        strcat((int)this_name, "rad_spya.pcx");
        break;
    case 0x43:
        this_flag = 1;
        strcat((int)this_name, "wind2.pcx");
        break;
    case 0xd:
        this_flag = 1;
        strcat((int)this_name, "spnsrs.pcx");
        break;
    case 0xf:
        b = 0x186;
        x_a = 5;
        strcat((int)this_name, "spondeal.pcx");
        break;
    case 0x33:
        strcat((int)this_name, "toyshop.pcx");
        x_a = 0;
        break;
    case 0x46:
        this_flag = 1;
        strcat((int)this_name, "sponcont.pcx");
        break;
    case 0x34:
        strcat((int)this_name, "phone.pcx");
        x_a = 0;
        break;
    case 0x36:
        flag_3 = 0;
        strcat((int)this_name, "news.pcx");
        x_a = 0;
        break;
    case 0x37:
        flag_3 = 0;
        strcat((int)this_name, "news2.pcx");
        x_a = 0;
        break;
    case 0x32:
        flag_3 = 0;
        strcat((int)this_name, "transpor.pcx");
        this_flag = 1;
        team_3 = page_choice_1;
        engine_7 = engine_for_page(team_3);
        load_team_logo();
        break;
    case 0x31:
        strcat((int)this_name, "announce.pcx");
        flag_3 = 0;
        x_a = 0;
        break;
    case 0x5e:
        strcat((int)this_name, "failure.pcx");
        flag_3 = 0;
        x = -1;
        x_a = x;
        break;
    case 0x48:
        strcat((int)this_name, "awinner2.pcx");
        x_a = -1;
        flag_3 = 0;
        break;
    case 0x49:
        strcat((int)this_name, "awinner.pcx");
        x_a = -1;
        flag_3 = 0;
        break;
    case 0x2e:
        flag_3 = 0;
        x_a = 0x32;
        strcat((int)this_name, "scrut.pcx");
        break;
    case 0x6a:
        strcat((int)this_name, "scrut.pcx");
        x_a = 0x32;
        this_flag = 1;
        break;
    case 0x2f:
        x_a = 0;
        flag_3 = 0;
        strcat((int)this_name, "scrut.pcx");
        break;
    case 0x60:
        flag_3 = 0;
        x_a = 0;
        strcat((int)this_name, "carlaps.pcx");
        break;
    case 0x61:
        flag_3 = 0;
        x_a = 0x32;
        b += 2;
        this_flag = 1;
        strcat((int)this_name, "cardata.pcx");
        break;
    case 0x11:
        strcat((int)this_name, "profloss.pcx");
        this_flag = 1;
        x_a = 0x32;
        break;
    case 0x18:
        strcat((int)this_name, "bank.pcx");
        this_flag = 1;
        break;
    case 0x19:
        strcat((int)this_name, "insu.pcx");
        this_flag = 1;
        break;
    case 0x13:
        flag_3 = 0;
        x_a = 0;
        strcat((int)this_name, "teamsite.pcx");
        break;
    case 0x1e:
        strcat((int)this_name, "desk.pcx");
        break;
    case 0x39:
        strcat((int)this_name, "stafflis.pcx");
        team_3 = page_choice_1;
        x = 0x2b;
        x_a = -1;
        this_flag = 1;
        engine_7 = engine_for_page(team_3);
        break;
    case 0x30:
        strcat((int)this_name, "rulebook.pcx");
        x_a = 0x32;
        this_flag = 1;
        break;
    case 0x2a:
        strcat((int)this_name, "diary.pcx");
        x_a = 0;
        break;
    case 0x52:
        strcat((int)this_name, "diary17.pcx");
        b += 0xa;
        x_a = 5;
        break;
    case 0x1c:
        strcat((int)this_name, "spare.pcx");
        this_flag = 1;
        break;
    case 0x26:
        strcat((int)this_name, "fuel.pcx");
        this_flag = 1;
        break;
    case 0x1a:
        strcat((int)this_name, "security.pcx");
        this_flag = 1;
        break;
    case 0x1b:
        strcat((int)this_name, "tyre.pcx");
        this_flag = 1;
        break;
    case 0x2b:
        this_flag = 1;
        strcat((int)this_name, "engine.pcx");
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        break;
    case 0x4f:
        strcat((int)this_name, "fialogo.pcx");
        x_a = -1;
        flag_3 = 0;
        break;
    case 0x4a:
        strcat((int)this_name, "fialogo.pcx");
        x_a = -1;
        flag_3 = 0;
        break;
    case 0x3d:
        strcat((int)this_name, "end.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x55:
        strcat((int)this_name, "im0012_2.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x47:
        strcat((int)this_name, "im0013_3.pcx");
        x_a = -1;
        flag_3 = 0;
        break;
    case 0x56:
        strcat((int)this_name, "im0013_3.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x57:
        strcat((int)this_name, "im0012_2.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x58:
        strcat((int)this_name, "im0012_2.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x4e:
        strcat((int)this_name, "im0019_2.pcx");
        x_a = -1;
        flag_3 = 0;
        break;
    case 0x59:
        strcat((int)this_name, "im0019_2.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x5a:
        office_picture_name((int)this_name);
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x50:
        strcat((int)this_name, "im0012_2.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x40:
        strcat((int)this_name, "customd.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x63:
        strcat((int)this_name, "custom.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x17:
    case 0x3f:
        strcat((int)this_name, "title.pcx");
        x_a = 0;
        flag_3 = 0;
        break;
    case 0x38:
        flag_3 = 0;
        x_a = 0;
        strcat((int)this_name, "hoticons.pcx");
        break;
    case 0x2d:
        flag_3 = 0;
    case 1:
        strcat((int)this_name, (int)settings.main_picture_file);
        team_colour_5 = 0xe0;
        this_flag = 1;
        x_a = 0xa;
        break;
    case 0x1d:
        strcat((int)this_name, "opt13.pcx");
        if (page_context == 0xa) {
            flag_3 = 0;
        }
        this_flag = 1;
        x_a = 0x50;
        break;
    case 0x54:
        strcat((int)this_name, "testint.pcx");
        flag_3 = 0;
        x_a = 0;
        break;
    case 0x64:
        strcat((int)this_name, "tvstudio.pcx");
        flag_3 = 0;
        x_a = 0;
        break;
    case 0x65:
        strcat((int)this_name, "tvcover.pcx");
        flag_3 = 0;
        x_a = 0;
        break;
    case 0x69:
        strcat((int)this_name, "hiscores.pcx");
        break;
    }
    if (page_background != background) {
        load_backdrop((int)this_name, 0x14);
        if (flag_3 != 0) {
            draw_menu_titles();
        }
        switch (background) {
        case 0x2d:
            load_backdrop("build.pcx", 0x34);
            draw_icon_bar();
            break;
        case 0x43:
            work_percent = teams[player_team].chassis_percent;
            shown_area.left = 0;
            shown_area.top = 0;
            shown_area.right = work_percent * 0x1fc / 0x64 + 0x28;
            shown_area.bottom = 0x1cc;
            shade_page_area(0xe, 0x30, 0xb4, 0x91, 0x700);
            load_page_picture_area("cars\\10.pcx", (int)&shown_area, 0x14);
            break;
        case 0x50:
        case 0x55:
            draw_picture(0, 0x222, 0x14, 0x40, 0x20, (int)flag_picture);
            break;
        case 0x21:
            draw_race_flag();
            break;
        }
        save_screen();
        page_background = background;
    }
    else {
        restore_screen();
    }
    if (x_a != 0) {
        text_layout_3 = 0;
        m = x_a;
        if (x == 0) {
            x = x_a;
        }
        if (this_y == 0) {
            this_y = b + 0x25;
        }
        if (background != 0xd && background != 0x46 && x_a > 0x140) {
            text_layout_3 = 2;
            x_a -= 0x20;
        }
        if (x != -1) {
            old_colour_6 = text_colour;
            text_colour = 0xa;
            if ((text_layout_3 & 2) != 0) {
                draw_text((int)(team_names + teams[team_3].name * 0x14), x + 2 - text_width((int)(team_names + teams[team_3].name * 0x14), 9), this_y + 2, 9);
            }
            else {
                x_2 = draw_text((int)(team_names + teams[team_3].name * 0x14), x + 2, this_y + 2, 9);
            }
            text_colour = (char)team_colour_5;
            if ((text_layout_3 & 2) != 0) {
                draw_text((int)(team_names + teams[team_3].name * 0x14), x - text_width((int)(team_names + teams[team_3].name * 0x14), 9), this_y, 9);
            }
            else {
                x_2 = draw_text((int)(team_names + teams[team_3].name * 0x14), x, this_y, 9);
            }
            if (this_flag != 0) {
                if (engine_7 == -1) {
                    engine_7 = teams[team_3].engine;
                }
                x_2 += 0xe;
                if (engine_7 < 0x10) {
                    text_colour = 0xa;
                    draw_text((int)(manufacturer_names + engine_7 * 0x14), x_2 + 2, this_y + 2, 9);
                    text_colour = 0xdc;
                    draw_text((int)(manufacturer_names + engine_7 * 0x14), x_2, this_y, 9);
                }
            }
            text_colour = (char)old_colour_6;
        }
        if (x_a > 0) {
            if (player_team != team_3) {
                load_file_block("compicon.edy", (int)pictures_2, 0x400, teams[team_3].logo);
            }
            draw_picture(0, x_a, b, 0x20, 0x20, (int)pictures_2);
        }
    }
    if (flag_3 == 1) {
        team_bar_shown = 1;
        draw_next_race_bar(player_team, 4);
    }
    else {
        team_bar_shown = 0;
    }
}
