
// 0x004aa2c1 CDisplay_GetUserDefinedColor
#include "CDisplay.h"
struct ColorRGBA {
    unsigned char r;
    unsigned char g;
    unsigned char b;
    unsigned char a;
};
extern "C" ColorRGBA g_0x0063b7cc[];

// 0x004aa2c1
int CDisplay::GetUserDefinedColor(int colorIndex) {
    if (colorIndex > 0x47 || colorIndex < 0)
        colorIndex = 0;
    return (unsigned char)g_0x0063b7cc[colorIndex].r
        | ((unsigned char)g_0x0063b7cc[colorIndex].g << 8)
        | ((unsigned char)g_0x0063b7cc[colorIndex].b << 16);
}
