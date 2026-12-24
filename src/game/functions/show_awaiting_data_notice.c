/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x00509f00.

struct promptlocal { int mm; int rect[4]; };
extern char text_buffer[];
extern int app_instance;
extern int waiting_notice;
extern int cursor_before_wait;
int show_notice();
int set_cursor();
__declspec(dllimport) int __stdcall GetDesktopWindow();
__declspec(dllimport) int __stdcall GetClientRect(int, int *);
__declspec(dllimport) int __stdcall LoadStringA(int, int, char *, int);

void show_awaiting_data_notice()
{
    struct promptlocal prompt;

    GetClientRect(GetDesktopWindow(), prompt.rect);
    LoadStringA(app_instance, 0x3b58, text_buffer, 0xff);
    prompt.mm = (int)text_buffer;
    waiting_notice = show_notice(prompt.mm, 1, 0);
    cursor_before_wait = set_cursor(0x7f02);
}
