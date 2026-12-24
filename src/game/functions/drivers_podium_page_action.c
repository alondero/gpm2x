/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004ebcf0.

extern short page_context;
extern int active_control;
int start_session(int session);
int next_event(void);
int leave_results_pages(void);

void drivers_podium_page_action(void)
{
    int the_enabled;

    the_enabled = active_control;
    goto outer_test;
outer_body:
    do {
        switch ((int)page_context) {
        case 0:
            leave_results_pages();
            break;
        case 10:
            next_event();
            break;
        default:
            start_session(1);
            break;
        }
        goto function_done;
    outer_dead1:
        goto function_done;
    outer_dead2:
        goto function_done;
    outer_test: ;
    } while (the_enabled == 1);
    goto function_done;
function_done:
    ;
}
