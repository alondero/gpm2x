/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00480000.

extern unsigned short race_flags;
extern unsigned int page_choice_1;
extern unsigned int control_pictures;
extern unsigned int page_button_pictures;
int set_up_session(void);
int choose_track(void);
int load_race_pictures(void);

void start_session(int session)
{
    int unread_2;
    int the_unread;
    int unread;
    int this_unread;

    unread_2 = 0;
    this_unread = 0;
    the_unread = 0;
    unread = 0;
    if ((session == 4) || (session == 8)) {
        race_flags = 0;
    }
    else if (session == 2) {
        race_flags = race_flags | 8;
    }
    choose_track();
    load_race_pictures();
    control_pictures = page_button_pictures;
    page_choice_1 = session;
    set_up_session();
}
