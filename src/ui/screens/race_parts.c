/* See race_parts.h. */
#include "car.h"
#include "game.h"
#include "lap.h"
#include "race_parts.h"

#define COMPONENTS 19

extern unsigned char *component_names[];
int component_has_choice(int component), part_can_be_changed(int team, int seat, int component);
int cooling_is_good_enough(int team, int seat), gearbox_is_strong_enough(int team, int seat, int horsepower);
int tyre_temperature_level(int car), tyre_pressure_step(int value), tyre_pressure_string(int step), tyre_name_string(int compound);

static int thousandths(const struct lap_time *lap)
{
    return (lap->minutes * 60 + lap->seconds) * 1000 + lap->fraction;
}

void lap_times_of(struct area area, int car)
{
    int laps = cars[car].lap - 1, best = 0, lap, rows, columns = (int)(area.w / 170), first, i;

    laps = laps > 89 ? 89 : laps;
    if (laps < 1) {
        ui_empty(area, ICON_TIMER, "No laps yet", form("The lap times of %s.", driver_text(cars[car].driver)));
        return;
    }
    for (lap = 1; lap <= laps; lap++) {
        if (lap_times[car][lap].is_clean == 1 && (best == 0 || thousandths(&lap_times[car][lap]) < thousandths(&lap_times[car][best]))) {
            best = lap;
        }
    }
    columns = columns < 1 ? 1 : columns;
    rows = (int)(area.h / 24) < 1 ? 1 : (int)(area.h / 24);
    first = laps > rows * columns ? laps - rows * columns + 1 : 1;
    for (i = 0; first + i <= laps; i++) {
        const struct lap_time *time = &lap_times[car][first + i];
        struct area line = area_of(area.x + i / rows * (area.w / columns), area.y + i % rows * 24, area.w / columns - 26, 23);
        int is_best = first + i == best;

        if (is_best) {
            fill_round(line, 5, fade(theme.best, 0.22f));
        }
        line = inset(line, 6, 0);
        number_in(cut_left(&line, 24), FONT_BODY, 13, theme.faint, ALIGN_RIGHT, form("%d", first + i));
        cut_left(&line, 10);
        number_in(cut_left(&line, 70), FONT_BODY_MEDIUM, 14, is_best ? theme.best : theme.text, ALIGN_LEFT,
                  form("%d:%02d.%03d", time->minutes, time->seconds, time->fraction));
        if (!time->is_clean) {
            text_in(line, FONT_BODY, 12, theme.warn, ALIGN_RIGHT, "Pits");
        }
    }
}

static void fact(struct area area, const char *label, const char *value, colour of)
{
    text_in(cut_left(&area, area.w * 0.48f), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, label);
    text_in(area, FONT_BODY_MEDIUM, 13.5f, of, ALIGN_LEFT, value);
}

void condition_of(struct area area, int car)
{
    const struct car *is = &cars[car];
    const struct tyre_set *tyres = &is->tyres[is->tyre_set & 7];
    const struct chassis *on = &chassis[is->team][is->seat];
    int is_cool = cooling_is_good_enough(is->team, is->seat);
    int is_strong = gearbox_is_strong_enough(is->team, is->seat, engines[teams[is->team].engine].horsepower);
    struct area facts = cut_left(&area, area.w * 0.33f);
    int component, count = 0, i = 0, rows;
    float high = facts.h / 6 < 30 ? facts.h / 6 : 30;

    fact(cut_top(&facts, high), "Tyres", txt(tyre_name_string(tyres->compound)), theme.text);
    fact(cut_top(&facts, high), "Tyre wear", form("%d%% left", tyres->condition), tyres->condition < 20 ? theme.bad : tyres->condition < 40 ? theme.warn : theme.text);
    fact(cut_top(&facts, high), "Tyre temperature", txt(tyre_temperature_level(car) + 0x2761), theme.text);
    fact(cut_top(&facts, high), "Tyre pressure", txt(tyre_pressure_string(tyre_pressure_step(on->tyre_pressure))), theme.text);
    fact(cut_top(&facts, high), "Cooling", is_cool ? "Enough" : "Too little", is_cool ? theme.good : theme.bad);
    fact(cut_top(&facts, high), "Gearbox", is_strong ? "Strong enough" : "Too weak", is_strong ? theme.good : theme.bad);
    cut_left(&area, 24);
    for (component = 0; component < COMPONENTS; component++) {
        count += (component < 8 || component >= 11) && component_has_choice(component);
    }
    rows = (count + 1) / 2 > 0 ? (count + 1) / 2 : 1;
    high = area.h / rows < 30 ? area.h / rows : 30;
    for (component = 0; component < COMPONENTS; component++) {
        struct area line;
        int left;

        if ((component >= 8 && component < 11) || !component_has_choice(component)) {
            continue;
        }
        line = area_of(area.x + i / rows * (area.w / 2), area.y + i % rows * high, area.w / 2 - 20, high);
        i++;
        text_in(cut_left(&line, line.w * 0.56f), FONT_BODY, 13.5f, theme.soft, ALIGN_LEFT, trimmed((const char *)component_names[component]));
        if (!part_can_be_changed(is->team, is->seat, component)) {
            text_in(line, FONT_BODY, 13, theme.faint, ALIGN_LEFT, "Not fitted");
            continue;
        }
        left = on->condition[component];
        number_in(cut_right(&line, 42), FONT_BODY_MEDIUM, 13, left < 30 ? theme.bad : theme.text, ALIGN_RIGHT, form("%d%%", left));
        cut_right(&line, 8);
        ui_bar(centred(line, line.w, 5), left / 100.0f, left < 30 ? theme.bad : left < 55 ? theme.warn : theme.good);
    }
}
