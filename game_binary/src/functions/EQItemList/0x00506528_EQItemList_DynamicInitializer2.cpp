#include "CXStr.h"
// It constructs EQItemList_c_tiEmpty2 (0x0078c0b0): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x00506528 EQItemList_DynamicInitializer2
void __cdecl EQItemList_DynamicInitializer2()   // 0x00506528
{
    ((CUITextureInfo*)0x78c0b0)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x78c0b0 is EQItemList_c_tiEmpty2
}
