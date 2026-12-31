#include "CXStr.h"
// It constructs CAAWnd_c_tiEmpty (0x0062ffe8): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
extern "C" char CAAWnd_c_tiEmpty[];   // 0x0062ffe8, its own symbol
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// 0x00402265 CAAWnd_DynamicInitializer
void __cdecl CAAWnd_DynamicInitializer()   // 0x00402265
{
    ((CUITextureInfo*)CAAWnd_c_tiEmpty)->CUITextureInfo::CUITextureInfo(g_0x0062ffe0, 0); // 0x00402285; 0x0062ffe0; 0x0062ffe8
}
