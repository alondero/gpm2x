/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00408860.

extern char driver_names[];
extern char invented_names[];

int driver_name_from_byte(char driver)
{
    char the_driver;

    the_driver = driver;
    if (the_driver < 0) {
        the_driver = -the_driver;
        the_driver--;
        return (int)(invented_names + the_driver * 0x14);
    }
    else {
        if (the_driver > 0x4e) {
            the_driver = 0xff - the_driver;
            return (int)(invented_names + the_driver * 0x14);
        }
        else {
            return (int)(driver_names + the_driver * 0x15);
        }
    }
}
