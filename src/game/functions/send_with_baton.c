/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005092d0.

extern unsigned char has_baton;
extern int ticks_without_baton;
extern unsigned char baton_idle_steps;
char try_to_send(char);
void log_network_text();

char send_with_baton(char kind)
{
    char result;
    result = 0;
    result = try_to_send(kind);
    switch (kind) {
    case 1:
    case 7:
        if (result == 1) {
            log_network_text("Baton = NO");
            has_baton = 0;
            baton_idle_steps = 0;
            ticks_without_baton = 0;
        } else {
            log_network_text("Baton Failed");
        }
        break;
    }
    return result;
}
