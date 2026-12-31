
// 0x005a8ee0 CUITextureInfo::Draw (Mac, MMOBUGS EQClasses.h:4678 Draw(CXRect, CXRect, CXRect, unsigned long, unsigned long) const): while the
// texture is valid, copies color1 and color2 to four corners each and draws with them (Draw 0x005a8f90); else 0
// Source shape: one loop fills both arrays, the first colour's first
#include "CUITextureInfo.h"

#pragma optimize("t", on)

// 0x005a8ee0
int CUITextureInfo::Draw(CXRect src, CXRect dest, CXRect clip, unsigned long color1, unsigned long color2) const {   // 0x005a8ee0
    if (!Valid) return 0;

    unsigned long colors2[4];
    unsigned long colors1[4];
    for (int i = 0; i < 4; i++) {
        colors1[i] = color1;
        colors2[i] = color2;
    }

    return Draw(src, dest, clip, colors1, colors2); // 0x005a8f90
}
