extern unsigned char g_0x0062a864;   // 0x0062a864: CXWnd::sm_byCurrentAlpha (Mac, MMOBUGS EQClasses.h:564), the current drawing alpha (CXWnd::DoAllDrawing 0x00573fb0 sets it for each window)

// 0x005a8f90 CUITextureInfo::Draw (MMOBUGS EQClasses.h:4677 Draw(CXRect, CXRect, CXRect, unsigned long*, unsigned long*) const): while the texture
// is valid, scales the alpha of the four first colours by the current drawing alpha (g_0x0062a864) and hands the texture, the three
// rects and both colour arrays to UITextureInfo_Draw 0x004358da (Mac's name); else 0
#include "CUITextureInfo.h"

#pragma optimize("t", on)

extern "C" int UITextureInfo_Draw(const CUITextureInfo* tex, CXRect src, CXRect dest, CXRect clip, unsigned long* colors1, unsigned long* colors2);   // 0x004358da (Mac's name)

// 0x005a8f90
int CUITextureInfo::Draw(CXRect src, CXRect dest, CXRect clip, unsigned long* colors1, unsigned long* colors2) const {   // 0x005a8f90
    if (Valid == 0) return 0;

    int count = 4;
    unsigned long* p = colors1;
    do {
        unsigned int v = *p;
        int alpha = (int)((v >> 24) * (unsigned int)g_0x0062a864) / 255;
        unsigned int byte_alpha = (unsigned int)alpha & 0xff;
        *p = (byte_alpha << 24) | (v & 0xffffff);
        p++;
        count--;
    } while (count != 0);

    return UITextureInfo_Draw(this, src, dest, clip, colors1, colors2);   // 0x004358da
}
