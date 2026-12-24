/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* Suppliers: tyres, spare parts, fuel and security, 0x24 bytes each.
 *
 * name_suppliers (0x00537cf0) writes the names. A save file holds five of each, and six for security,
 * whose last is "None". The original also writes "None" as a sixth name for the other three, just past
 * their tables. FUN_004bf350 changes prices and swaps qualities between seasons.
 */
#ifndef SUPPLIER_H
#define SUPPLIER_H

struct supplier {
    char name[30];                      /* +0x00 */
    short quality;                      /* +0x1e the contract pages list the highest first */
    int price;                          /* +0x20 */
};

extern struct supplier tyre_suppliers[5];
extern struct supplier parts_suppliers[5];
extern struct supplier fuel_suppliers[5];
extern struct supplier security_firms[6];

/* Unused. They round this header up to a whole number of the compiler's symbol blocks, so that
 * including it leaves operand order alone. `python tools/match_read.py padding` works out how many. */
extern int supplier_padding_0, supplier_padding_1, supplier_padding_2, supplier_padding_3, supplier_padding_4,
    supplier_padding_5, supplier_padding_6, supplier_padding_7, supplier_padding_8, supplier_padding_9,
    supplier_padding_10, supplier_padding_11;

#endif
