#include "CXStr.h"
// It constructs CLabel_c_tiEmpty (0x0080a0b8): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x005a84f0 CLabel_DynamicInitializer
void __cdecl CLabel_DynamicInitializer()   // 0x005a84f0
{
    ((CUITextureInfo*)0x80a0b8)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x80a0b8 is CLabel_c_tiEmpty (a number on purpose, see above)
}
