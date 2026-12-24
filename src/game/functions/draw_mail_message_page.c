/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004d7af0.

extern short player_team;
extern int page_choice_3;
void draw_page_background();
void draw_mail_message();

void draw_mail_message_page()
{
    draw_page_background(0x1d);
    draw_mail_message(player_team, page_choice_3);
}
