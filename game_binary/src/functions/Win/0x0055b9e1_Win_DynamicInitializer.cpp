#include "CXStr.h"
// It constructs Win_c_tiEmpty (0x008063f8): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x0055b9e1 Win_DynamicInitializer (our earlier name CEverQuest_DynamicInitializer3)
void __cdecl Win_DynamicInitializer()   // 0x0055b9e1
{
    ((CUITextureInfo*)0x8063f8)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x8063f8 is Win_c_tiEmpty
}
