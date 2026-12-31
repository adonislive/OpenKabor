#include "CXStr.h"
// It constructs CEverQuest_c_tiEmpty (0x00791450): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x0052af22 CEverQuest_DynamicInitializer
void __cdecl CEverQuest_DynamicInitializer()   // 0x0052af22
{
    ((CUITextureInfo*)0x791450)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x791450 is CEverQuest_c_tiEmpty
}
