/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00459eb0.

#include "engine.h"
#include "part.h"
#include "chassis.h"
#include "team.h"

int chassis_parts_score(int team, int seat)
{
    struct chassis *car_chassis;
    int score_8;
    int aids;

    car_chassis = &chassis[team][seat];
    score_8 = parts[car_chassis->part[0]].score;
    score_8 += parts[car_chassis->part[1] + 16].score;
    score_8 += parts[car_chassis->part[2] + 32].score;
    score_8 += parts[car_chassis->part[3] + 48].score;
    score_8 += parts[car_chassis->part[4] + 64].score;
    score_8 += parts[car_chassis->part[5] + 80].score;
    score_8 += parts[car_chassis->part[6] + 96].score;
    score_8 += parts[car_chassis->part[10] + 160].score;
    score_8 += parts[car_chassis->part[7] + 128].score;
    score_8 += parts[car_chassis->part[8] + 112].score;
    score_8 += parts[car_chassis->part[9] + 144].score;
    score_8 += parts[car_chassis->part[12] + 192].score;
    score_8 += parts[car_chassis->part[11] + 176].score;
    score_8 += parts[car_chassis->part[13] + 208].score;
    score_8 += parts[car_chassis->part[14] + 224].score;
    score_8 += parts[car_chassis->part[15] + 240].score;
    score_8 += parts[car_chassis->part[16] + 256].score;
    score_8 += parts[car_chassis->part[17] + 272].score;
    score_8 += parts[car_chassis->part[18] + 288].score;
    score_8 += car_chassis->ballast;
    score_8 += engines[teams[team].engine].weight;
    aids = car_chassis->driver_aids;
    if ((aids & 1) != 0) {
        score_8 += 8;
    }
    if ((aids & 2) != 0) {
        score_8 += 3;
    }
    if ((aids & 4) != 0) {
        score_8 += 5;
    }
    if ((aids & 8) != 0) {
        score_8 += 2;
    }
    if ((aids & 0x10) != 0) {
        score_8 += 2;
    }
    if ((aids & 0x20) != 0) {
        score_8 += 5;
    }
    if ((aids & 0x40) != 0) {
        score_8 += 7;
    }
    if ((aids & 0x80) != 0) {
        score_8 += 3;
    }
    if ((aids & 0x100) != 0) {
        score_8 += 8;
    }
    score_8 += 0xe8;
    return score_8;
}
