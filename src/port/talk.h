/* What was said while a contract is negotiated.
 *
 * The original draws each offer and each answer into the picture of the page and keeps neither. The modern interface
 * shows them as a conversation, so draw_driver_letter and draw_staff_letter note them here as well.
 */
#ifndef GPM2X_TALK_H
#define GPM2X_TALK_H

struct talk_line {
    int is_answer; /* of the person; 0 is the offer of the team */
    char text[200];
};

void talk_note(int is_answer, const char *text); /* the first note on a new page forgets those of the page before */
int talk_lines(const struct talk_line **lines);  /* of the page that is open; returns how many */

#endif
