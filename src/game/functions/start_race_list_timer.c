/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
extern int race_list_timer_argument;
extern int race_list_timer_proc;
extern int race_list_timer_id;
void stop_race_list_timer();
void __stdcall race_list_timer(int a, int b, int c, int d);
__declspec(dllimport) int __stdcall SetTimer(int, int, int, int);

void start_race_list_timer(int arg)
{
    race_list_timer_argument = arg;
    stop_race_list_timer();
    race_list_timer_proc = (int)race_list_timer;
    race_list_timer_id = SetTimer(0, 0, 0x2710, race_list_timer_proc);
}
