#include "CXStr.h"
// It constructs CBazaarSearchWnd_c_tiEmpty (0x00630108): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
extern "C" char CBazaarSearchWnd_c_tiEmpty[];   // 0x00630108, its own symbol
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// 0x00406882 CBazaarSearchWnd_DynamicInitializer
void __cdecl CBazaarSearchWnd_DynamicInitializer()   // 0x00406882
{
    ((CUITextureInfo*)CBazaarSearchWnd_c_tiEmpty)->CUITextureInfo::CUITextureInfo(g_0x0062ffe0, 0); // 0x00402285; 0x0062ffe0; 0x00630108
}
