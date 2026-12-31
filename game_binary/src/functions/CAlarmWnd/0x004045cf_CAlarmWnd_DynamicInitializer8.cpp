#include "CXStr.h"
// It constructs CAlarmWnd_c_tiEmpty8 (0x006300d8): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x004045cf CAlarmWnd_DynamicInitializer8
void __cdecl CAlarmWnd_DynamicInitializer8()   // 0x004045cf
{
    ((CUITextureInfo*)0x6300d8)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x6300d8 is CAlarmWnd_c_tiEmpty8
}
