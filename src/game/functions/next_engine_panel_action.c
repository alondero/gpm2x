/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00453250.

extern int kept_choice;
extern int page_choice_3;
extern short player_team;
extern int page_subject;
extern int panel_control;
int close_panel(unsigned char flags);
unsigned int engine_refusal(int team, unsigned int engine);
int draw_engine_row(unsigned int engine, int redraw);
int show_engine_reply_panel(void);
int show_engine_terms_panel(void);

void next_engine_panel_action(void)
{
    int engine;

    switch (panel_control) {
    case 1:
        close_panel(4);
        page_choice_3 = engine_refusal((int)player_team, page_subject);
        if (page_choice_3 < 0) {
            show_engine_terms_panel();
        }
        else {
            show_engine_reply_panel();
        }
        break;
    case 0:
        close_panel(0);
        page_subject = kept_choice;
        break;
    default:
        engine = page_subject;
        page_subject = panel_control - 2;
        draw_engine_row(engine, 1);
        draw_engine_row(page_subject, 1);
        break;
    }
}
