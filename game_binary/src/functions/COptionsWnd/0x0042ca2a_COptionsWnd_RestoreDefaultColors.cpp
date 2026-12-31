// 0x0042ca2a COptionsWnd_RestoreDefaultColors
extern "C" void __cdecl GetDefaultUserDefinedColor(int, int*, int*, int*);   // 0x004aa2ee
#include "COptionsWnd.h"
void COptionsWnd::RestoreDefaultColors()   // 0x0042ca2a
{
    int i = 0;
    do {
        int r, g, b;
        GetDefaultUserDefinedColor(i, &r, &g, &b);   // 0x004aa2ee
        SaveColors(i, r, g, b); // 0x0042c92b
        i++;
    } while (i < 0x48);
}
