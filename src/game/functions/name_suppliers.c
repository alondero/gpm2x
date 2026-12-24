/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00537cf0.

#include "supplier.h"

int strcpy(char *, char *);

void name_suppliers()
{
    strcpy(tyre_suppliers[0].name, "Hudson GX");
    strcpy(tyre_suppliers[1].name, "Aston Renwick");
    strcpy(tyre_suppliers[2].name, "Pace");
    strcpy(tyre_suppliers[3].name, "Kawamura");
    strcpy(tyre_suppliers[4].name, "Fast Track");
    strcpy(tyre_suppliers[5].name, "None");
    strcpy(parts_suppliers[0].name, "Elite");
    strcpy(parts_suppliers[1].name, "SteelTech");
    strcpy(parts_suppliers[2].name, "MSW");
    strcpy(parts_suppliers[3].name, "Steiner");
    strcpy(parts_suppliers[4].name, "Auto Parts");
    strcpy(parts_suppliers[5].name, "None");
    strcpy(fuel_suppliers[0].name, "Mach");
    strcpy(fuel_suppliers[1].name, "Phoenix");
    strcpy(fuel_suppliers[2].name, "Aghini");
    strcpy(fuel_suppliers[3].name, "Five Star");
    strcpy(fuel_suppliers[4].name, "Gauntlet");
    strcpy(fuel_suppliers[5].name, "None");
    strcpy(security_firms[0].name, "A1 Security");
    strcpy(security_firms[1].name, "Data Force");
    strcpy(security_firms[2].name, "Silva");
    strcpy(security_firms[3].name, "Champion");
    strcpy(security_firms[4].name, "Sentry");
    strcpy(security_firms[5].name, "None");
}
