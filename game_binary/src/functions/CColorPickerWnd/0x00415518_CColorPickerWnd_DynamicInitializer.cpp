#include "CXStr.h"
// It constructs CColorPickerWnd_c_tiEmpty (0x006302c0): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
extern "C" char CColorPickerWnd_c_tiEmpty[];   // 0x006302c0, its own symbol
extern "C" char g_0x00630160[];   // 0x00630160 (the block; uses below at offsets into it)
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// 0x00415518 CColorPickerWnd_DynamicInitializer
void __cdecl CColorPickerWnd_DynamicInitializer()   // 0x00415518
{
    ((CUITextureInfo*)CColorPickerWnd_c_tiEmpty)->CUITextureInfo::CUITextureInfo(g_0x0062ffe0, 0); // 0x00402285; 0x0062ffe0; 0x006302c0
}
