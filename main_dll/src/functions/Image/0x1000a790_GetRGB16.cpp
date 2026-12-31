#include "Image.h"

// 0x1000a790 GetRGB16 (the DLL's own text) -- works out where the screen's pixels keep red, green and blue; sets format and pixelFormat. The masks
// have to be read through a pointer that is set again for each color: read directly, or through one pointer to all three, the counters of the last
// two loops go to the stack.
bool __cdecl GetRGB16(UISurface *surface, UIColorFormat *format)
{
    DDSURFACEDESC description;
    unsigned long *mask;
    int shift;
    unsigned long red;
    unsigned long green;
    unsigned long blue;

    description.dwSize = sizeof(description);
    description.dwFlags = DDSD_PIXELFORMAT;
    if (surface->surface->GetSurfaceDesc(&description) != 0) {
        showErrorMessageAndExit(eqText.strings[ERROR_GETRGB16_FAILED]);   // 0x1007ff60
        return false;
    }

    mask = &description.ddpfPixelFormat.dwRBitMask;
    red = *mask;
    for (shift = 0; !(red & 1); shift++)
        red >>= 1;
    format->most.rgbRed = red;
    format->shift.rgbRed = shift;
    format->loss.rgbRed = red == 0x1f ? 3 : 2;   // 8 less the number of the color's bits, 5 or 6

    mask = &description.ddpfPixelFormat.dwGBitMask;
    green = *mask;
    for (shift = 0; !(green & 1); shift++)
        green >>= 1;
    format->most.rgbGreen = green;
    format->shift.rgbGreen = shift;
    format->loss.rgbGreen = green == 0x1f ? 3 : 2;

    mask = &description.ddpfPixelFormat.dwBBitMask;
    blue = *mask;
    for (shift = 0; !(blue & 1); shift++)
        blue >>= 1;
    format->most.rgbBlue = blue;
    format->shift.rgbBlue = shift;
    format->loss.rgbBlue = blue == 0x1f ? 3 : 2;

    if (8 - format->loss.rgbRed == 5 && 8 - format->loss.rgbGreen == 5 && 8 - format->loss.rgbBlue == 5)
        pixelFormat = PIXELFORMAT_555;   // 0x1005e198
    else if (8 - format->loss.rgbRed == 5 && 8 - format->loss.rgbGreen == 6 && 8 - format->loss.rgbBlue == 5)
        pixelFormat = PIXELFORMAT_565;   // 0x1005e198
    else
        pixelFormat = PIXELFORMAT_OTHER;   // 0x1005e198
    return true;
}
