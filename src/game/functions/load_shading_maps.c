/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408990.

extern char shading[];
extern int load_file();

void load_shading_maps(void)
{
    load_file("map0.dat", (int)shading, 0x100);
    load_file("map1.dat", (int)(shading + 0x100), 0x100);
    load_file("map2.dat", (int)(shading + 0x400), 0x100);
    load_file("map3.dat", (int)(shading + 0x500), 0x100);
    load_file("map4.dat", (int)(shading + 0x600), 0x100);
    load_file("map5.dat", (int)(shading + 0x700), 0x100);
    load_file("map6.dat", (int)(shading + 0x800), 0x100);
    load_file("map7.dat", (int)(shading + 0x900), 0x100);
    load_file("map8.dat", (int)(shading + 0xc00), 0x100);
    load_file("map9.dat", (int)(shading + 0xd00), 0x100);
    load_file("map10.dat", (int)(shading + 0xe00), 0x100);
    load_file("map11.dat", (int)(shading + 0xf00), 0x100);
}
