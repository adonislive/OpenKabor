#include "CXStr.h"
// It constructs EQPlayer_c_tiEmpty (0x0078c468): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x0051f632 EQPlayer_DynamicInitializer
void __cdecl EQPlayer_DynamicInitializer()   // 0x0051f632
{
    ((CUITextureInfo*)0x78c468)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x78c468 is EQPlayer_c_tiEmpty (a number on purpose, see above)
}
