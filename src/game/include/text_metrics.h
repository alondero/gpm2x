/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
/* What GetTextMetricsA fills in about a font: the TEXTMETRIC of Windows. The game reads the height only. */
#ifndef TEXT_METRICS_H
#define TEXT_METRICS_H

struct text_metrics {
    int height;                         /* +0x00 */
    char unread_04[49];                 /* +0x04 */
};

extern struct text_metrics message_window_metrics;

#endif
