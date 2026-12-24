/* Imported from gpm2-decomp by tools/import_decomp.py. Do not edit; see docs/ARCHITECTURE.md. */
// MATCH: exact
// Oracle function at virtual address 0x004080c0.

extern int main_saved_screen;
extern int saved_screen;
extern int common_button_pictures;
extern int main_button_pictures;
extern int thin_font;
extern int buffer_handles;
extern int main_button_pictures_handle;
extern int large_buttons_handle;
extern int page_button_pictures_handle;
extern int scratch_buffer_handle;
extern int graphics_buffer_handle;
extern int thin_font_handle;
extern int icon_bar_pictures_handle;
extern int control_sheet_mono_2_handle;
extern int control_sheet_colour_2_handle;
extern int common_button_pictures_handle;
extern int control_sheet_mono_handle;
extern int control_sheet_colour_handle;
extern int page_button_pictures;
extern int graphics_buffer;
extern int icon_bar_pictures;
extern int control_sheet_mono;
extern int control_sheet_colour;
extern int control_sheet_mono_2;
extern int control_sheet_colour_2;
extern int large_buttons;
extern int scratch_buffer;
__declspec(dllimport) int __stdcall GlobalLock(int);

void lock_buffers()
{
    main_saved_screen = GlobalLock(buffer_handles);
    saved_screen = main_saved_screen;
    main_button_pictures = GlobalLock(main_button_pictures_handle);
    large_buttons = GlobalLock(large_buttons_handle);
    page_button_pictures = GlobalLock(page_button_pictures_handle);
    scratch_buffer = GlobalLock(scratch_buffer_handle);
    graphics_buffer = GlobalLock(graphics_buffer_handle);
    thin_font = GlobalLock(thin_font_handle);
    icon_bar_pictures = GlobalLock(icon_bar_pictures_handle);
    control_sheet_mono_2 = GlobalLock(control_sheet_mono_2_handle);
    control_sheet_colour_2 = GlobalLock(control_sheet_colour_2_handle);
    common_button_pictures = GlobalLock(common_button_pictures_handle);
    control_sheet_mono = GlobalLock(control_sheet_mono_handle);
    control_sheet_colour = GlobalLock(control_sheet_colour_handle);
}
