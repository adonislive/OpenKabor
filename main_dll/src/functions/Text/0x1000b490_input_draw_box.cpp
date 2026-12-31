#include "Text.h"

// 0x1000b490 -- draws a box for rows of text, 14 pixels each: with a border above and below, without one between them
void __cdecl input_draw_box(int x, int y, int width, int rows)
{
    int i;

    x--;
    y--;
    width += 2;
    input_draw_frame(x, y, width);
    y++;
    for (i = 0; i < rows - 1; i++) {
        input_draw_row(x, y, width);
        y += 14;
    }
    y++;
    input_draw_frame(x, y, width);
    y--;
    input_draw_row(x, y, width);
}
