/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x0044b3c0.

extern int link_service_count;
extern int link_service_ids[];
extern char link_service_names[];
extern int panel_width;
extern int add_panel_hotspot();
extern int malloc();
extern int strcpy();
struct block_16 { char bytes[16]; };

int __stdcall add_link_service(int service, int text, int major_version, int minor_version, int context)
{
    int buffer_9;
    int x;
    int unread;

    unread = context;
    if (link_service_count >= 0xa) {
        return 0;
    }
    x = (unsigned int)(panel_width - 0xe0) >> 1;
    buffer_9 = malloc(0x10);
    *(struct block_16 *)(buffer_9) = *(struct block_16 *)(service);
    link_service_ids[link_service_count] = buffer_9;
    strcpy((int)(link_service_names + link_service_count * 0x32), text);
    add_panel_hotspot(0, x, link_service_count * 0x1e + 0x20, 0xe0, 0x20);
    link_service_count++;
    return 1;
}
