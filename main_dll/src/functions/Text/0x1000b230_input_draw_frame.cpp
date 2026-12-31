#include "Text.h"

// 0x1000b230 -- draws the frame of an input field with one line: left end, middle as often as it takes, right end
void __cdecl input_draw_frame(int x, int y, int width)
{
    UISurface *left;
    UISurface *middle;
    UISurface *right;
    int at;
    int rest;

    x -= 4;
    y -= 2;
    left = surface_load_cached(L"textL12.bmp", 0x10);
    middle = surface_load_cached(L"text12.bmp", 0x10);
    right = surface_load_cached(L"textR12.bmp", 0x10);
    surface_blit(screenSurface, x, y, left, 0, 0, left->width, left->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    at = x + left->width;
    rest = width - right->width - left->width + 4;
    while (rest - middle->width >= 0) {
        surface_blit(screenSurface, at, y, middle, 0, 0, middle->width, middle->height, 0);   // 0x1005e1b0
        rest -= middle->width;
        at += middle->width;
    }
    if (rest > 0) {
        at += rest - middle->width;
        surface_blit(screenSurface, at, y, middle, 0, 0, middle->width, middle->height, 0);   // 0x1005e1b0
        at += middle->width;
    }
    surface_blit(screenSurface, at, y, right, 0, 0, right->width, right->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    surface_release(left);
    surface_release(middle);
    surface_release(right);
}
