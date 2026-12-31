#include "CXStr.h"
// It constructs CItemDisplayWnd_c_tiEmpty (0x00630500): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x00425de7 CItemDisplayWnd_DynamicInitializer
void __cdecl CItemDisplayWnd_DynamicInitializer()   // 0x00425de7
{
    ((CUITextureInfo*)0x630500)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x630500 is CItemDisplayWnd_c_tiEmpty
}
