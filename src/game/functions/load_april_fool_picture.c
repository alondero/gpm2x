/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0047e2f0.

extern int scratch_buffer;
int load_file();
int time();
int gmtime();

void load_april_fool_picture(void)
{
    int t;
    int *tm;

    time(&t);
    tm = (int *)gmtime(&t);
    if ((tm[4] == 3) && (tm[3] == 1)) {
        load_file("jackbox2.edy", scratch_buffer, 0x6900);
    }
}
