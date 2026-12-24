/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* The people a team hires to run its departments: one table for each job, 33 records in each.
 *
 * Offsets come from the exact code; names from the labels on the personnel screen
 * FUN_0041b680. A member called field_XX or unknown_XX is one whose meaning is not
 * proven yet.
 */
#ifndef STAFF_H
#define STAFF_H

struct chief {
    char id;                            /* +0x00 index in the name table for the job */
    char team;                          /* +0x01 13 is out of work */
    unsigned char last_team;            /* +0x02 */
    int salary;                         /* +0x04 "Salary" */
    int contract_length;                /* +0x08 "Seasons Contracted" */
    unsigned char contract_left;        /* +0x0c */
    short age;                          /* +0x0e "Age" */
    char ability;                       /* +0x10 "Ability" */
    short morale;                       /* +0x12 "Department Morale" */
    int race_bonus;                     /* +0x14 "Winning a Race" */
    int championship_bonus;             /* +0x18 "Winning the Championship" */
    short assistants[5];                /* +0x1c "No. Employed", excellent to trainee */
    int assistant_salary[5];            /* +0x26 */
    unsigned char seasons_without_team; /* +0x3a */
    char unknown_3b[17];                /* +0x3b */
};

struct commercial_manager {
    char id;                            /* +0x00 index in the name table for the job */
    char team;                          /* +0x01 13 is out of work */
    unsigned char last_team;            /* +0x02 */
    int salary;                         /* +0x04 "Salary" */
    int contract_length;                /* +0x08 "Seasons Contracted" */
    unsigned char contract_left;        /* +0x0c */
    short age;                          /* +0x0e "Age" */
    char ability;                       /* +0x10 "Ability" */
    short morale;                       /* +0x12 "Department Morale" */
    unsigned char commission;           /* +0x14 share of the money they bring in (FUN_004b82a0) */
    int race_bonus;                     /* +0x16 "Winning a Race" */
    int championship_bonus;             /* +0x1a "Winning the Championship" */
    short assistants[5];                /* +0x1e "No. Employed", excellent to trainee */
    int assistant_salary[5];            /* +0x28 */
    unsigned char seasons_without_team; /* +0x3c */
    char unknown_3d[17];                /* +0x3d */
};

extern struct chief designers[33];
extern struct chief engineers[33];
extern struct chief mechanics[33];
extern struct commercial_manager commercial_managers[33];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int staff_padding_0, staff_padding_1, staff_padding_2, staff_padding_3, staff_padding_4,
    staff_padding_5, staff_padding_6, staff_padding_7, staff_padding_8, staff_padding_9,
    staff_padding_10;

#endif
