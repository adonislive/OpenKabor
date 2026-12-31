#include "CXStr.h"
// It constructs CTradeWnd_c_tiEmpty (0x00630e40): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x00439f66 CTradeWnd_DynamicInitializer
void __cdecl CTradeWnd_DynamicInitializer()   // 0x00439f66
{
    ((CUITextureInfo*)0x630e40)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x630e40 is CTradeWnd_c_tiEmpty (a number on purpose, see above)
}
