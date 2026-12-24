/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00519530.

extern int page_choice_1;
void load_backdrop();
void draw_page_background();
void draw_race_flag();
void draw_race_order_list();
void draw_retirements_list();
void draw_qualifying_list();
void draw_lap_chart();
void draw_car_data_page();
void draw_fastest_pit_times_page();

void draw_race_list_page(void)
{
    switch (page_choice_1) {
    case 0:
        load_backdrop("lastpos.pcx", 4);
        draw_race_flag();
        draw_race_order_list();
        break;
    case 1:
        load_backdrop("lastrace.pcx", 4);
        draw_race_flag();
        draw_retirements_list();
        break;
    case 3:
        load_backdrop("lastlap.pcx", 4);
        draw_race_flag();
        draw_qualifying_list();
        break;
    case 5:
        load_backdrop("im0012_2.pcx", 4);
        draw_lap_chart();
        break;
    case 6:
        draw_car_data_page();
        break;
    case 9:
        draw_fastest_pit_times_page();
        break;
    default:
        load_backdrop("lastrace.pcx", 4);
        draw_page_background(0x22);
        draw_race_flag();
        break;
    }
}
