#include "CXStr.h"
// It constructs CPageWnd_c_tiEmpty (0x0080a120): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x00570af0 -> 0x0057f550).
// 0x005c1ce0 CPageWnd_DynamicInitializer
void __cdecl CPageWnd_DynamicInitializer()   // 0x005c1ce0
{
    ((CUITextureInfo*)0x80a120)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x80a120 is CPageWnd_c_tiEmpty
}
