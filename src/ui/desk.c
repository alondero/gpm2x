#include <stdlib.h>
#include <string.h>

#include "desk.h"
#include "game.h"
#include "stage.h"

#define KEY_ENTER 0x0D
#define KEY_ESCAPE 0x1B

int desk_link(struct area corner, const char *label)
{
    struct area area = cut_right(&corner, text_wide(FONT_BODY_BOLD, 13, label) + 24);

    if (ui_press(area)) {
        return 1;
    }
    text_in(area, FONT_BODY_BOLD, 13, ui_is_hot() ? theme.text : theme.soft, ALIGN_LEFT, label);
    draw_icon_in(ICON_CHEVRON_RIGHT, cut_right(&area, 18), 14, ui_is_hot() ? theme.text : theme.soft);
    return 0;
}

void desk_open(int icon)
{
    icon_bar_choice(icon);
}

int desk_page_can(int control)
{
    return control > 0 && control < (int)control_count && (page_controls[control].flags & 1) == 0;
}

float desk_note_height(float width, const char *text)
{
    return text_wrapped(area_of(0, 0, width - 62, 0), FONT_BODY, 13.5f, 19, 0, text) + 22;
}

void desk_note(struct area area, enum ui_icon icon, colour of, const char *text)
{
    area.h = desk_note_height(area.w, text);
    fill_round(area, 8, blend(theme.panel, of, 0.10f));
    draw_icon(icon, area.x + 15, area.y + 12, 18, of);
    text_wrapped(area_of(area.x + 46, area.y + 11, area.w - 62, area.h), FONT_BODY, 13.5f, 19, theme.text, text);
}

void desk_head(const struct area *columns, const char *const *labels, int count, const char *sides)
{
    int i;

    for (i = 0; i < count; i++) {
        text_in(columns[i], FONT_BODY_MEDIUM, 12.5f, theme.soft, sides[i] == 'l' ? ALIGN_LEFT : sides[i] == 'r' ? ALIGN_RIGHT : ALIGN_CENTRE,
                labels[i]);
    }
}

/* The game takes no empty text, but a player who types empties the field first. */
static int empty_control = -1;
static char empty_beside[50];

static int is_empty(int control)
{
    if (empty_control == control && strcmp(empty_beside, stage_field(control)) != 0) {
        empty_control = -1; /* another page or panel since */
    }
    return empty_control == control;
}

int desk_number_field(struct area area, int control, int size)
{
    char text[50];
    int i, count = 0;

    strcpy(text, is_empty(control) ? "" : form("%.40s", stage_field(control)));
    if (ui_text_field(area, text, size)) {
        for (i = 0; text[i] != 0; i++) {
            if (text[i] >= '0' && text[i] <= '9') {
                text[count++] = text[i];
            }
        }
        text[count] = 0;
        if (count > 0) {
            empty_control = -1;
            stage_text(control, text);
        } else {
            empty_control = control;
            strcpy(empty_beside, form("%.40s", stage_field(control)));
        }
    }
    return text[0] != 0;
}

int desk_number(int control)
{
    return is_empty(control) ? 0 : atoi(form("%.40s", stage_field(control)));
}

void desk_set_number(int control, int number)
{
    empty_control = -1;
    stage_text(control, form("%d", number));
}

void desk_foot(struct area *area, int cancel, const char *cancel_label, int agree, enum ui_icon icon, const char *agree_label)
{
    struct area foot = cut_bottom(area, 44);

    if (agree_label != NULL) {
        if (ui_button_if(agree >= 0 && stage_can(agree), cut_right(&foot, 190), BUTTON_MAIN, icon, agree_label) ||
            (agree >= 0 && ui_key(KEY_ENTER))) {
            stage_press(agree);
        }
        cut_right(&foot, 12);
    }
    if (ui_button(cut_right(&foot, 130), agree_label == NULL ? BUTTON_MAIN : BUTTON_PLAIN, ICON_NONE, cancel_label) ||
        ui_key(KEY_ESCAPE) || (agree_label == NULL && ui_key(KEY_ENTER))) {
        empty_control = -1;
        stage_press(cancel);
    }
    cut_bottom(area, 18);
}
