/* Replaces src/game/functions/trace_track.c.
 *
 * Changed: the original reads the local variable x before it has a value. It and y start as 0 here; they are only
 * what the dialog suggests.
 */
extern char file_name_buffer[];
extern int framebuffer;
extern char track_path[];
extern short track_path_points;
extern int track_write_start;
extern short track_number;
extern int track_write_point;
extern int saved_screen;
struct block_19 { char bytes[19]; };
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
extern int save_file();
extern int ask_amount();
extern int ask_file_name();
extern int refresh_area();
extern int sprintf();
extern int strcpy();

void trace_track(void)
{
    char the_text[32];
    int y = 0;
    int y_3;
    int x = 0;
    int x_3;
    int y_4;
    int pixel;
    int p;
    int x_2;
    int x_step_2;

    *(struct block_19 *)the_text = *(struct block_19 *)"tracks\\track15.trk";
    memset(((the_text + 0x13)), 0, 0xb);
    track_write_point = (int)track_path;
    track_write_start = track_write_point;
    track_write_point += 4;
    x = ask_amount(x, 0x27e, 1);
    x_2 = x;
    y = ask_amount(y, 0x1cc, 1);
    y_3 = y;
    x_3 = ask_amount(x, 0x27e, 1);
    y_4 = ask_amount(y, 0x1cc, 1);
    track_path_points = 0;
    *(short *)(track_write_point) = x;
    track_write_point += 2;
    *(short *)(track_write_point) = y;
    track_write_point += 2;
    do {
        do {
            for (x_step_2 = -1; x_step_2 < 2; x_step_2++) {
                for (p = -1; p < 2; p++) {
                    pixel = (p + y) * 0x280 + (int)((unsigned int)x_step_2 + x);
                    if (((*(unsigned char *)(pixel + saved_screen) >= 0x60 && *(unsigned char *)(pixel + saved_screen) <= 0x6d) || *(unsigned char *)(pixel + saved_screen) == 0x70 || *(unsigned char *)(pixel + saved_screen) == 0x71 || *(unsigned char *)(pixel + saved_screen) == 0x72 || *(unsigned char *)(pixel + saved_screen) == 0x73 ? 1 : 0) && (x_step_2 != 0 || p != 0) && (x_step_2 + x != x_3 || p + y != y_4)) {
                        x_3 = x;
                        y_4 = y;
                        x += x_step_2;
                        y += p;
                        p = 3;
                        x_step_2 = p;
                        *(short *)(track_write_point) = x;
                        track_write_point += 2;
                        *(short *)(track_write_point) = y;
                        track_write_point += 2;
                        track_path_points++;
                        pixel = y * 0x280 + x;
                        *(char *)(pixel + saved_screen) = 0x10;
                        *(char *)(pixel + framebuffer) = 0xb;
                        refresh_area(x, y, 2, 2);
                    }
                }
            }
        } while (x_2 != x);
    } while (y_3 != y);
    *(short *)(track_write_start) = track_path_points - 2;
    sprintf((int)the_text, "tracks\\track%d.trk", track_number);
    strcpy((int)file_name_buffer, (int)the_text);
    ask_file_name(0);
    save_file((int)file_name_buffer, track_write_start, track_write_point - track_write_start >> 1 << 1);
}
