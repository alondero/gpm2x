/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005353e0.

extern int dde_queue_length;
extern char dde_is_ready;
int sprintf();
void log_network_text();

void __stdcall dde_timer_step(int window, int message, int timer, int time)
{
    char text[100];

    sprintf(text, "q_dde_ptr = %d", dde_queue_length);
    log_network_text(text);
    dde_is_ready = 1;
}
