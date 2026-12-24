/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0050beb0.

extern unsigned char session_type;
void close_windows();
void end_race_session();
void begin_session();

void next_session()
{

    close_windows();
    if (session_type++ >= 5) {
        end_race_session();
    } else {
        begin_session(0);
    }
}
