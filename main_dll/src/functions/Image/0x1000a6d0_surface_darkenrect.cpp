#include "Image.h"

// 0x1000a6d0 -- makes a part of a surface half as bright: each color loses its last bit, and the mask takes out that bit where it got into the next
// color. Every format but 565 is taken for 555
void __cdecl surface_darkenrect(UISurface *surface, int x, int y, int width, int height)
{
    unsigned short mask;
    unsigned short *pixel;
    int right;
    int bottom;
    int row;
    int column;

    row = y;
    right = x + width;
    bottom = y + height;
    mask = pixelFormat == PIXELFORMAT_565 ? 0x7bef : 0x3def;   // 0x1005e198
    surface_lock(surface);
    while (row < bottom) {
        pixel = (unsigned short *)surface->pixels + surface->pitch / sizeof(unsigned short) * row + x;
        row++;
        column = x;
        while (column++ < right) {
            *pixel = (*pixel >> 1) & mask;
            pixel++;
        }
    }
    surface_unlock(surface);
}
