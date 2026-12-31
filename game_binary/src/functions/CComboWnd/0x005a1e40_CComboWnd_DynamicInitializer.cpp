#include "CXStr.h"
// It constructs CComboWnd_c_tiEmpty (0x00809ff8): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
extern "C" char CComboWnd_c_tiEmpty[];   // 0x00809ff8, its own symbol
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// 0x005a1e40 CComboWnd_DynamicInitializer
void __cdecl CComboWnd_DynamicInitializer()   // 0x005a1e40
{
    ((CUITextureInfo*)CComboWnd_c_tiEmpty)->CUITextureInfo::CUITextureInfo(g_0x0062ffe0, 0); // 0x00402285; 0x0062ffe0; 0x00809ff8
}
