/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00535c10.

extern int difficulty_string;
extern int slave_leaving_string;
extern int dde_topic;
extern int team_names_used_string;
extern int team_name_string;
extern int teams_topic;
extern int packet_topic_name;
extern int player_ready_string;
extern int joiner_string;
extern int packet_topic;
extern int can_send_string;
extern int test_connection_string;
extern int dde_topic_name;
extern int here_we_go_topic;
int __stdcall DdeCreateStringHandleA(int, int, int);

int create_dde_strings(int instance)
{
    joiner_string = DdeCreateStringHandleA(instance, "GPM_JOINER", 0);
    if (joiner_string == 0) {
        return 0;
    }
    team_name_string = DdeCreateStringHandleA(instance, "GPM_TEAM_NAME", 0);
    if (team_name_string == 0) {
        return 0;
    }
    team_names_used_string = DdeCreateStringHandleA(instance, "TEAM_NAMES_USED", 0);
    if (team_names_used_string == 0) {
        return 0;
    }
    teams_topic = DdeCreateStringHandleA(instance, "AVAILABLE_TEAMS", 0);
    if (teams_topic == 0) {
        return 0;
    }
    packet_topic = DdeCreateStringHandleA(instance, (int)&packet_topic_name, 0);
    if (packet_topic == 0) {
        return 0;
    }
    dde_topic = DdeCreateStringHandleA(instance, (int)&dde_topic_name, 0);
    if (dde_topic == 0) {
        return 0;
    }
    player_ready_string = DdeCreateStringHandleA(instance, "PLAYER_READY", 0);
    if (player_ready_string == 0) {
        return 0;
    }
    test_connection_string = DdeCreateStringHandleA(instance, "GPM_TEST_CONNECTION", 0);
    if (test_connection_string == 0) {
        return 0;
    }
    here_we_go_topic = DdeCreateStringHandleA(instance, "GPM_HERE_WE_GO", 0);
    if (here_we_go_topic == 0) {
        return 0;
    }
    can_send_string = DdeCreateStringHandleA(instance, "GPM_SERVER_YOU_CAN_SEND", 0);
    if (can_send_string == 0) {
        return 0;
    }
    slave_leaving_string = DdeCreateStringHandleA(instance, "GPM_SLAVE_LEAVING", 0);
    if (slave_leaving_string == 0) {
        return 0;
    }
    difficulty_string = DdeCreateStringHandleA(instance, "GPM_DIFFICULTY", 0);
    if (difficulty_string == 0) {
        return 0;
    }
    return 1;
}
