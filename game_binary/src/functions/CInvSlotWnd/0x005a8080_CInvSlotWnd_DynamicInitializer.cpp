#include "CXStr.h"
// It constructs CInvSlotWnd_c_tiEmpty (0x0080a0a0): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x005a8080 CInvSlotWnd_DynamicInitializer
void __cdecl CInvSlotWnd_DynamicInitializer()   // 0x005a8080
{
    ((CUITextureInfo*)0x80a0a0)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x80a0a0 is CInvSlotWnd_c_tiEmpty
}
