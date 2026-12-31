// 0x004aa40e CDisplay_SetUserDefinedColor
#include "CDisplay.h"
#pragma pack(push, 1)
struct UserColor { char r; char g; char b; char pad; };
#pragma pack(pop)
extern "C" UserColor g_0x0063b7cc[];
// 0x004aa40e
void CDisplay::SetUserDefinedColor(int colorIndex, char red, char green, char blue) {
    if (colorIndex > 0x47 || colorIndex < 0)
        return;
    g_0x0063b7cc[colorIndex].r = red;
    g_0x0063b7cc[colorIndex].g = green;
    g_0x0063b7cc[colorIndex].b = blue;
}
