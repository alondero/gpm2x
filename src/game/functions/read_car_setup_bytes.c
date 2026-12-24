/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005315d0.

#include "car.h"

int memcpy();

unsigned char *read_car_setup_bytes(struct car *car, unsigned char *buffer)
{
    car->pit_lap[0] = *buffer; buffer++;
    car->pit_lap[1] = *buffer; buffer++;
    car->pit_lap[2] = *buffer; buffer++;
    car->pit_lap[3] = *buffer; buffer++;
    car->tyre_set = *buffer; buffer++;
    car->fuel_to_add = *buffer; buffer++;
    car->orders = *buffer; buffer++;
    car->pace = *(signed char *)buffer; buffer++;
    car->fuel_mix = *(signed char *)buffer; buffer++;
    car->tyre_use = *(signed char *)buffer; buffer++;
    car->stop_counter = *buffer; buffer++;
    car->stop_counter = (*buffer << 8) + car->stop_counter; buffer++;
    car->fuel_laps = *buffer; buffer++;
    car->lap_target = *buffer; buffer++;
    car->status = *buffer; buffer++;
    car->stability = *buffer; buffer++;
    memcpy(car->tyres, buffer, 0x18);
    buffer += 0x18;
    return buffer;
}
