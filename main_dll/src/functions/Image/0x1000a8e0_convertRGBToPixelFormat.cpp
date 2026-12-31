#include "Image.h"

// 0x1000a8e0 -- a color as a 16-bit pixel of the screen. Blue has a cast where red and green have a mask: with a mask the bytes differ
unsigned short __cdecl convertRGBToPixelFormat(int red, int green, int blue)
{
    if (pixelFormat == PIXELFORMAT_565)   // 0x1005e198
        return ((red & 0xf8) << 8) | ((green & 0xfc) << 3) | ((unsigned short)blue >> 3);
    return ((red & 0xf8) << 7) | ((green & 0xf8) << 2) | ((unsigned short)blue >> 3);
}
