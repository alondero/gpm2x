/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x005079b0.

#define WIN32_LEAN_AND_MEAN
#define sprintf sprintf_hidden
#define strlen strlen_hidden
#include <windows.h>
#undef sprintf
#undef strlen
#include "text.h"
#include "zmodem.h"

extern int unread_transfer_30;
extern int unread_transfer_40;
extern int shown_transfer_bytes;
extern int unread_transfer_38;
extern int unread_transfer_4c;
extern int unread_transfer_size;
extern int unread_transfer_5a;
extern unsigned char text_buffer[];
extern unsigned int app_instance;
extern unsigned int transfer_dialog;
int sprintf();
int strlen();

void __fastcall show_transfer_progress(struct zmodem_transfer *transfer)
{
    char the_text[200];
    RECT rect;
    RECT rect_3;
    TEXTMETRICA the_metrics;
    HDC dc_2;

    dc_2 = GetDC(transfer_dialog);
    GetClientRect(transfer_dialog, &rect_3);
    GetTextMetricsA(dc_2, &the_metrics);
    rect.left = rect_3.left + 0xf;
    rect.right = (rect_3.right - rect_3.left) - rect.left * 2;
    rect.top = the_metrics.tmHeight * 3 + 5;
    rect.bottom = rect.top + the_metrics.tmHeight / 2 + the_metrics.tmHeight;
    if (transfer->bytes_done != shown_transfer_bytes) {
        FillRect(dc_2, &rect, GetStockObject(4));
        if ((transfer->bytes_done <= transfer->file_size) && (0 < transfer->file_size) &&
            (0 < transfer->bytes_done)) {
            rect.right = (transfer->bytes_done * rect.right) / transfer->file_size;
            if (rect.left <= rect.right) {
                FillRect(dc_2, &rect, GetStockObject(2));
            }
        }
        sprintf(the_text, load_text(0x3e83), transfer->bytes_done, transfer->file_size);
        TextOutA(dc_2, rect.left, (rect.top - the_metrics.tmHeight) - 0x14, the_text, strlen(the_text));
    }
    ReleaseDC(transfer_dialog, dc_2);
    unread_transfer_30 = transfer->unread_30;
    unread_transfer_40 = transfer->unread_40;
    shown_transfer_bytes = transfer->bytes_done;
    unread_transfer_38 = transfer->unread_38;
    unread_transfer_4c = transfer->unread_4c;
    unread_transfer_size = transfer->file_size;
    unread_transfer_5a = transfer->unread_5a;
}
