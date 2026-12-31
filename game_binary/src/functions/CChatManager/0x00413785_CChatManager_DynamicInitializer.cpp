#include "CXStr.h"
// It constructs CChatManager_c_tiEmpty (0x00630290): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
extern "C" char CChatManager_c_tiEmpty[];   // 0x00630290, its own symbol
extern "C" char g_0x00630160[];   // 0x00630160 (the block; uses below at offsets into it)
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// 0x00413785 CChatManager_DynamicInitializer
void __cdecl CChatManager_DynamicInitializer()   // 0x00413785
{
    ((CUITextureInfo*)CChatManager_c_tiEmpty)->CUITextureInfo::CUITextureInfo(g_0x0062ffe0, 0); // 0x00402285; 0x0062ffe0; 0x00630290
}
