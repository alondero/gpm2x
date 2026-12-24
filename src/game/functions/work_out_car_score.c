/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004952d0.

#include "rules.h"
#include "car.h"
#include "driver.h"

extern char weather_now;
extern unsigned char session_type;

void work_out_car_score(int car)
{
    char condition;
    int compound_scores[6][5];
    int score_9;
    int the_total;
    int compound_9;
    int extra_weight_2;
    int wet_weather_3;

    condition = cars[car].tyres[cars[car].tyre_set].condition;
    score_9 = 0;
    compound_scores[0][0] = 0x32;
    compound_scores[0][1] = 0x19;
    compound_scores[0][2] = 1;
    compound_scores[0][3] = 5;
    compound_scores[0][4] = 8;
    compound_scores[1][0] = 0;
    compound_scores[1][1] = 0;
    compound_scores[1][2] = 6;
    compound_scores[1][3] = 8;
    compound_scores[1][4] = 0xc;
    compound_scores[2][0] = 1;
    compound_scores[2][1] = 1;
    compound_scores[2][2] = 7;
    compound_scores[2][3] = 0xa;
    compound_scores[2][4] = 0xf;
    compound_scores[3][0] = 2;
    compound_scores[3][1] = 2;
    compound_scores[3][2] = 8;
    compound_scores[3][3] = 0xc;
    compound_scores[3][4] = 0x12;
    compound_scores[4][0] = 3;
    compound_scores[4][1] = 3;
    compound_scores[4][2] = 9;
    compound_scores[4][3] = 0xf;
    compound_scores[4][4] = 0x15;
    compound_scores[5][0] = 4;
    compound_scores[5][1] = 4;
    compound_scores[5][2] = 0xa;
    compound_scores[5][3] = 0x12;
    compound_scores[5][4] = 0x19;
    the_total = 0;
    if (cars[car].driver == -1) {
    }
    else {
        wet_weather_3 = drivers[cars[car].driver].wet_weather;
        compound_9 = cars[car].tyres[cars[car].tyre_set].compound;
        if (weather_now >= 2) {
            the_total += weather_now * 0x7530 + 0xfa0;
            if (weather_now > wet_weather_3) {
                score_9 -= (weather_now - wet_weather_3) * 0x19;
                if (compound_9 != 6) {
                    score_9 -= (weather_now - wet_weather_3) * 0xc8;
                }
            }
            the_total += compound_scores[compound_9 - 6][weather_now] * 0x2710;
        }
        else {
            the_total += compound_scores[compound_9 - 6][weather_now] * 0x1f4;
        }
        extra_weight_2 = cars[car].weight - rules.minimum_weight;
        extra_weight_2 += cars[car].fuel_laps * 2;
        if (cars[car].fuel_laps > 7) {
            extra_weight_2 += (cars[car].fuel_laps - 7) * 0x64;
        }
        if (cars[car].laps_since_pit < 5 && session_type == 5) {
            the_total += (5 - cars[car].laps_since_pit) * 0x1770;
        }
        the_total += extra_weight_2 * 0x16;
        score_9 -= the_total / 0x64;
        if (weather_now >= 2) {
        }
        else {
            if (condition < 0xb) {
                score_9 -= 0x7d0;
            }
            else {
                if (condition < 0x1b) {
                    score_9 -= 0x3e8;
                }
                else {
                    if (condition < 0x25) {
                        score_9 -= 0x1f4;
                    }
                    else {
                        if (condition < 0x38) {
                            score_9 -= 0x12c;
                        }
                        else {
                            if (condition < 0x62) {
                            }
                            else {
                                score_9 -= 0x1f4;
                            }
                        }
                    }
                }
            }
        }
        cars[car].score = score_9;
    }
}
