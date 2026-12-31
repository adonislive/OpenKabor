#include "Text.h"

// 0x1000b090 -- draws the frame of an input field with several lines. It is made from the pictures for one line: their rows 1 to 4 are drawn again
// and again below, and row 0 as the lower edge
void __cdecl input_draw_frame_lines(int x, int y, int width, int height)
{
    UISurface *left;
    UISurface *middle;
    UISurface *right;
    int middleCount;
    int i;
    int at;
    int down;
    int rows;
    int fill;

    x -= 4;
    y -= 2;
    left = surface_load_cached(L"textL12.bmp", 0x10);
    middle = surface_load_cached(L"text12.bmp", 0x10);
    right = surface_load_cached(L"textR12.bmp", 0x10);
    surface_blit(screenSurface, x, y, left, 0, 0, left->width, left->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    at = x + left->width;
    middleCount = (width - right->width - left->width) / middle->width + 1;
    for (i = 0; i < middleCount; i++) {
        surface_blit(screenSurface, at, y, middle, 0, 0, middle->width, middle->height, 0);   // 0x1005e1b0
        at += middle->width;
    }
    surface_blit(screenSurface, at, y, right, 0, 0, right->width, right->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    rows = height / 4;
    down = y + 5;
    fill = middle->width * middleCount + right->width + left->width - 6;
    x += 3;
    y++;
    for (i = 0; i < rows; i++) {
        surface_blit(screenSurface, x, down, screenSurface, x, y, fill, 4, 0);   // 0x1005e1b0
        down += 4;
    }
    y--;
    surface_blit(screenSurface, x, down, screenSurface, x, y, fill, 1, 0);   // 0x1005e1b0
    surface_release(left);
    surface_release(middle);
    surface_release(right);
}
