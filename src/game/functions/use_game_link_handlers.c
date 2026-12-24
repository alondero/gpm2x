/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004fce80.

int receive_game_packet();
int answer_player_question();
int keep_question_data();
int set_link_handlers();

void use_game_link_handlers()
{
    set_link_handlers(answer_player_question, receive_game_packet, keep_question_data);
}
