/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0041e790.

#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "staff.h"

extern int unused_0;
extern int unused_1;
extern int unused_2;
extern int unused_3;
extern int unused_4;
extern int kept_assistants[];
extern unsigned int kept_assistant_salaries[];

void keep_or_restore_assistants(unsigned int role, int person, int restore)
{
    int assistant;

    for (assistant = 0; assistant < 5; assistant = assistant + 1) {
        switch(role) {
        case 4:
            if (restore == 1) {
                kept_assistants[assistant] =
                    (int)designers[person].assistants[assistant];
                kept_assistant_salaries[assistant] =
                    designers[person].assistant_salary[assistant];
            }
            else {
                designers[person].assistants[assistant] =
                    (short)kept_assistants[assistant];
                designers[person].assistant_salary[assistant] =
                    kept_assistant_salaries[assistant];
            }
            break;
        case 5:
            if (restore == 1) {
                kept_assistants[assistant] =
                    (int)engineers[person].assistants[assistant];
                kept_assistant_salaries[assistant] =
                    engineers[person].assistant_salary[assistant];
            }
            else {
                engineers[person].assistants[assistant] =
                    (short)kept_assistants[assistant];
                engineers[person].assistant_salary[assistant] =
                    kept_assistant_salaries[assistant];
            }
            break;
        case 6:
            if (restore == 1) {
                kept_assistants[assistant] =
                    (int)mechanics[person].assistants[assistant];
                kept_assistant_salaries[assistant] =
                    mechanics[person].assistant_salary[assistant];
            }
            else {
                mechanics[person].assistants[assistant] =
                    (short)kept_assistants[assistant];
                mechanics[person].assistant_salary[assistant] =
                    kept_assistant_salaries[assistant];
            }
            break;
        case 7:
            if (restore == 1) {
                kept_assistants[assistant] =
                    (int)commercial_managers[person].assistants[assistant];
                kept_assistant_salaries[assistant] =
                    commercial_managers[person].assistant_salary[assistant];
            }
            else {
                commercial_managers[person].assistants[assistant] =
                    (short)kept_assistants[assistant];
                commercial_managers[person].assistant_salary[assistant] =
                    kept_assistant_salaries[assistant];
            }
            break;
        }
    }
}
