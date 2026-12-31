#include "CXStr.h"

// 0x005c2f20 CGaugeWnd_DynamicInitializer

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x00570af0 -> 0x0057f550).
void __cdecl CGaugeWnd_DynamicInitializer()   // 0x005c2f20
{
    ((CUITextureInfo*)0x80a198)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x80a198 is CGaugeWnd_c_tiEmpty
}
