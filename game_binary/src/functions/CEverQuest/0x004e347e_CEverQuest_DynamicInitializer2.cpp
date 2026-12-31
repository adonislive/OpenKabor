#include "CXStr.h"
// It constructs CEverQuest_c_tiEmpty2 (0x006ec6f0): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
extern "C" char CEverQuest_c_tiEmpty2[];   // 0x006ec6f0, its own symbol
extern int g_0x006ec6ec;   // 0x006ec6ec (the block; uses below at offsets into it)
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// 0x004e347e CEverQuest_DynamicInitializer2
void __cdecl CEverQuest_DynamicInitializer2()   // 0x004e347e
{
    ((CUITextureInfo*)CEverQuest_c_tiEmpty2)->CUITextureInfo::CUITextureInfo(g_0x0062ffe0, 0); // 0x00402285; 0x0062ffe0; 0x006ec6f0
}
