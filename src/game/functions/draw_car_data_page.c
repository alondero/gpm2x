/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00528d40.

#include "text.h"
#include "engine.h"
#include "car.h"
#include "chassis.h"
#include "team.h"

extern short focus_car;
extern char weather_now;
extern char car_incident[];
extern unsigned char session_type;
extern char text_buffer[];
extern char text_colour;
extern char title_buffer[];
extern int app_instance;
extern int component_names[];
extern int tyre_names[];
extern int draw_number();
extern int draw_text();
extern int draw_centred_text();
extern int driver_name();
extern int draw_page_background();
extern int load_backdrop();
extern int tyre_pressure_step();
extern int tyre_pressure_string();
extern int draw_range_bar();
extern int gearbox_is_strong_enough();
extern int cooling_is_good_enough();
extern int part_can_be_changed();
extern int component_has_choice();
extern int next_pit_lap();
extern int tyre_temperature_level();
__declspec(dllimport) int __stdcall LoadStringA(int, int, int, int);
extern int sprintf();
extern int strcpy();

void draw_car_data_page(void)
{
    int x;
    int number;
    int component;
    char this_text[200];
    int x_5;
    int i;
    struct tyre_set *this_fitted_tyres;
    int the_count;
    int x_6;
    int x_2;
    int x_4;
    struct chassis *built_chassis_2;
    int y;

    x = 0x32;
    y = 0x3c;
    x_2 = 0xc8;
    x_4 = 0x154;
    built_chassis_2 = &chassis[cars[focus_car].team][cars[focus_car].seat];
    load_backdrop("dumgame.pcx", 0x104);
    draw_page_background(0x61);
    text_colour = 0xb;
    sprintf((int)this_text, load_text(0x274a), driver_name(cars[focus_car].driver));
    draw_text((int)this_text, x, y, 4);
    y += 0xa;
    y += 0x10;
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x274b), x, y, 0);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + STATUS_DROPPED_OUT) != 0) {
        x_5 = draw_number(cars[focus_car].lap, x_5 + 3, y, 0);
    }
    else {
        x_5 = draw_text(load_text(0x3b28), x_5 + 3, y, 0);
    }
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x2784), x_5 + 3, y, 0);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + STATUS_DROPPED_OUT) != 0) {
        x_5 = draw_number(cars[focus_car].lap_target, x_5 + 3, y, 0);
    }
    else {
        x_5 = draw_text(load_text(0x3b28), x_5 + 3, y, 0);
    }
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x274c), x_2, y, 0);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + STATUS_DROPPED_OUT) != 0) {
        sprintf((int)this_text, load_text(0x2783), cars[focus_car].fuel_laps);
    }
    else {
        strcpy((int)this_text, load_text(0x3b28));
    }
    draw_text((int)this_text, x_5 + 3, y, 0);
    text_colour = 0xdc;
    number = next_pit_lap(focus_car);
    if (number == -1) {
        x_5 = draw_text(load_text(0x274e), x_4, y, 0);
    }
    else {
        x_5 = draw_text(load_text(0x274d), x_4, y, 0);
    }
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + STATUS_DROPPED_OUT) != 0) {
        if (number != -1) {
            draw_number(number, x_5 + 3, y, 0);
        }
    }
    else {
        draw_text(load_text(0x3b28), x_5 + 3, y, 0);
    }
    y += 0x10;
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x274f), x, y, 0);
    sprintf((int)this_text, load_text(0x2785), cars[focus_car].race_hours, cars[focus_car].race_minutes, cars[focus_car].race_seconds, cars[focus_car].race_fraction);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + STATUS_DROPPED_OUT) == 0) {
        strcpy((int)this_text, load_text(0x3b28));
    }
    draw_text((int)this_text, x_5 + 3, y, 0);
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x2750), x_2, y, 0);
    text_colour = 0xb;
    if ((cars[focus_car].status == session_type || cars[focus_car].status == session_type + STATUS_DROPPED_OUT) != 0 && session_type == 5) {
        draw_number(cars[focus_car].position + 1, x_5 + 3, y, 0);
    }
    else {
        draw_text(load_text(0x3b28), x_5 + 3, y, 0);
    }
    y += 0x20;
    text_colour = 0xdc;
    draw_text(load_text(0x2751), x, y, 0);
    this_fitted_tyres = &cars[focus_car].tyres[cars[focus_car].tyre_set];
    y += 0x10;
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x2752), x, y, 0);
    text_colour = 0xb;
    x_5 = draw_text(tyre_names[this_fitted_tyres->compound], x_5 + 3, y, 0);
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x2755), x_2, y, 0);
    text_colour = 0xb;
    sprintf((int)this_text, "%d %%", this_fitted_tyres->condition);
    x_5 = draw_text((int)this_text, x_5 + 3, y, 0);
    text_colour = 0xdc;
    if (this_fitted_tyres->condition < 0x14) {
        sprintf((int)this_text, load_text(0x2753), this_fitted_tyres->condition);
    }
    else {
        if (this_fitted_tyres->condition < 0x28) {
            sprintf((int)this_text, load_text(0x2754), this_fitted_tyres->condition);
        }
        else {
            this_text[0] = 0;
        }
    }
    text_colour = 0xb;
    draw_text((int)this_text, x_5 + 3, y, 0);
    y += 0x10;
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x2756), x, y, 0);
    text_colour = 0xb;
    draw_text(load_title(tyre_temperature_level(focus_car) + 0x2761), x_5 + 3, y, 0);
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x2757), x_2, y, 0);
    text_colour = 0xb;
    x_6 = tyre_pressure_string(tyre_pressure_step(chassis[cars[focus_car].team][cars[focus_car].seat].tyre_pressure));
    draw_text(load_title(x_6), x_5 + 3, y, 0);
    y += 0x20;
    text_colour = 0xdc;
    draw_text(load_text(0x2758), x, y, 0);
    this_fitted_tyres = &cars[focus_car].tyres[cars[focus_car].tyre_set];
    y += 0x10;
    x_5 = draw_text(load_text(0x2759), x, y, 0);
    text_colour = 0xb;
    if (*(char *)(car_incident + focus_car) == 0x47) {
        draw_text(load_text(0x3b6d), x_5 + 3, y, 0);
    }
    else {
        if (cooling_is_good_enough(cars[focus_car].team, cars[focus_car].seat) != 0) {
            draw_text(load_text(0x275a), x_5 + 3, y, 0);
        }
        else {
            draw_text(load_text(0x275b), x_5 + 3, y, 0);
        }
    }
    text_colour = 0xdc;
    x_5 = draw_text(load_text(0x275c), x_2, y, 0);
    text_colour = 0xb;
    if (gearbox_is_strong_enough(cars[focus_car].team, cars[focus_car].seat, engines[teams[cars[focus_car].team].engine].horsepower) != 0) {
        draw_text(load_text(0x275a), x_5 + 3, y, 0);
    }
    else {
        draw_text(load_text(0x275b), x_5 + 3, y, 0);
    }
    y += 0x10;
    the_count = 0;
    i = the_count;
    for (component = 0; component <= 7; component++) {
        if (component_has_choice(component) != 0) {
            x_6 = draw_text(component_names[component], x, (the_count << 4) + y, 0);
            if (x_6 > i) {
                i = x_6;
            }
            the_count++;
        }
    }
    text_colour = 0xa;
    i += 0xa;
    for (component = 0; component <= 7; component++) {
        if (component_has_choice(component) != 0) {
            if (part_can_be_changed(cars[focus_car].team, cars[focus_car].seat, component) != 0) {
                sprintf((int)this_text, "%d%%", built_chassis_2->condition[component]);
                draw_range_bar(i, y, 0x64, 0xe, 0x1e, 0xdc, 0, built_chassis_2->condition[component], 0x64, 1);
            }
            else {
                sprintf((int)this_text, load_text(0x275d));
            }
            draw_centred_text((int)this_text, i + 0x32, y, 0);
            y += 0x10;
        }
    }
    y -= 0xc0;
    y += 0x20;
    text_colour = 0xdc;
    draw_text(load_text(0x275e), 0x154, y, 0);
    text_colour = 0xb;
    y += 0x10;
    the_count = 0;
    i = the_count;
    for (component = 0xb; component < 0x13; component++) {
        if (component_has_choice(component) != 0) {
            x_6 = draw_text(component_names[component], 0x154, (the_count << 4) + y, 0);
            if (x_6 > i) {
                i = x_6;
            }
            the_count++;
        }
    }
    text_colour = 0xa;
    i += 0xa;
    for (component = 0xb; component < 0x13; component++) {
        if (component_has_choice(component) != 0) {
            if (part_can_be_changed(cars[focus_car].team, cars[focus_car].seat, component) != 0) {
                sprintf((int)this_text, "%d%%", built_chassis_2->condition[component]);
                draw_range_bar(i, y, 0x64, 0xe, 0x1e, 0xdc, 0, built_chassis_2->condition[component], 0x64, 1);
            }
            else {
                sprintf((int)this_text, load_text(0x275d));
                draw_range_bar(i, y, 0x64, 0xe, 0x1e, 0xdc, 0, 0x64, 0x64, 1);
            }
            draw_centred_text((int)this_text, i + 0x32, y, 0);
            y += 0x10;
        }
    }
    text_colour = 0xdc;
    y = 0x168;
    x = draw_text(load_text(0x2777), 0x32, y + 0x10, 0) + 4;
    text_colour = 0xb;
    if (cars[focus_car].fuel_laps <= 2) {
        y += 0x10;
        draw_text(load_text(0x2778), x, y, 0);
    }
    if ((built_chassis_2->set_up_faults & 2) != 0) {
        y += 0x10;
        draw_text(load_text(0x2779), x, y, 0);
    }
    if ((built_chassis_2->set_up_faults & 0x10) != 0) {
        y += 0x10;
        draw_text(load_text(0x277a), x, y, 0);
    }
    if (y == 0x168) {
        y += 0x10;
        draw_text(load_text(weather_now + 0x21ca), x, y, 0);
    }
}
