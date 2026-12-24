/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Engines a team can race with: 16 records at virtual address 0x0069def0.
 *
 * Offsets come from the exact code; names from the labels on the engine screen
 * FUN_00451830, whose values FUN_00451a80 draws, and from the starting values in
 * FUN_00431410. A member called field_XX or unknown_XX is one whose meaning is not
 * proven yet.
 */
#ifndef ENGINE_H
#define ENGINE_H

struct engine {
    char name;                          /* +0x00 index in engine_names */
    short horsepower;                   /* +0x02 "Horsepower" */
    short weight;                       /* +0x04 "Weight" in kilograms */
    int price;                          /* +0x06 "Each engine will cost"; 0 is free of charge */
    short unread_0a;                    /* +0x0a reset_game_data sets 40 */
    char age;                           /* +0x0c "Age"; FUN_004bf630 clears it when the engine improves */
    char manufacturer;                  /* +0x0d "Manufacturer"; index in manufacturer_names */
    short country;                      /* +0x0e index in country_names */
    char team;                          /* +0x10 FUN_005032e0 swaps it when two teams change places */
    char quality;                       /* +0x11 0 to 9; FUN_00440850 shows it as a word such as Fair */
    char fuel_supplier;                 /* +0x12 FUN_004cbd90 gives it to teams the computer runs */
    short contract_type;                /* +0x14 2 asks the most of a team, 0 the least (FUN_004523e0) */
    short acceleration;                 /* +0x16 1000 to 1500; FUN_0045c0a0 starts cars[].acceleration from it */
    char unknown_18[8];                 /* +0x18 */
};

extern struct engine engines[16];

#endif
