#include "CXStr.h"
// It constructs CCheckBoxWnd_c_tiEmpty (0x0080a1b0): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
extern "C" char CCheckBoxWnd_c_tiEmpty[];   // 0x0080a1b0
// Not tried one by one: 1 hard-coded address below stays a number -- in the dynamic initializers tried, a name here read 0 of 4 (the CXStr::Empty fold) in every file where the empty-string swap had failed.
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// 0x005c34f0 CCheckBoxWnd_DynamicInitializer
void __cdecl CCheckBoxWnd_DynamicInitializer()   // 0x005c34f0
{
    ((CUITextureInfo*)CCheckBoxWnd_c_tiEmpty)->CUITextureInfo::CUITextureInfo(g_0x0062ffe0, 0); // 0x00402285; 0x0062ffe0; 0x0080a1b0
}
