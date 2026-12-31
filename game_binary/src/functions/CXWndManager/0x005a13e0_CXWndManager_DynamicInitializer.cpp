#include "CXStr.h"
// It constructs CXWndManager_c_tiEmpty (0x00809fd8): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x005a13e0 CXWndManager_DynamicInitializer
void __cdecl CXWndManager_DynamicInitializer()   // 0x005a13e0
{
    ((CUITextureInfo*)0x809fd8)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x809fd8 is CXWndManager_c_tiEmpty (a number on purpose, see above)
}
