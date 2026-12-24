/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535e20.

extern int joiner_string;
extern int team_name_string;
extern int team_names_used_string;
extern int teams_topic;
extern int packet_topic;
extern int dde_topic;
extern int player_ready_string;
extern int test_connection_string;
extern int here_we_go_topic;
extern int can_send_string;
extern int slave_leaving_string;
extern int difficulty_string;
int __stdcall DdeFreeStringHandle(int, int);

void free_dde_strings(int instance)
{
    DdeFreeStringHandle(instance, joiner_string);
    DdeFreeStringHandle(instance, team_name_string);
    DdeFreeStringHandle(instance, team_names_used_string);
    DdeFreeStringHandle(instance, teams_topic);
    DdeFreeStringHandle(instance, packet_topic);
    DdeFreeStringHandle(instance, dde_topic);
    DdeFreeStringHandle(instance, player_ready_string);
    DdeFreeStringHandle(instance, test_connection_string);
    DdeFreeStringHandle(instance, here_we_go_topic);
    DdeFreeStringHandle(instance, can_send_string);
    DdeFreeStringHandle(instance, slave_leaving_string);
    DdeFreeStringHandle(instance, difficulty_string);
}
