#include "CXStr.h"
// It constructs CXMLDataManager_c_tiEmpty (0x0080a0f0): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x005ab8d0 CXMLDataManager_DynamicInitializer
void __cdecl CXMLDataManager_DynamicInitializer()   // 0x005ab8d0
{
    ((CUITextureInfo*)0x80a0f0)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x80a0f0 is CXMLDataManager_c_tiEmpty
}
