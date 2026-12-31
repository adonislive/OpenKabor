#include "CXStr.h"
// It constructs CBazaarWnd_c_tiEmpty (0x006301a0): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
extern "C" char CBazaarWnd_c_tiEmpty[];   // 0x006301a0, its own symbol
extern "C" char g_0x00630160[];   // 0x00630160 (the block; uses below at offsets into it)
extern "C" char g_0x0062ffe0[];   // 0x0062ffe0
// 0x004082c0 CBazaarWnd_DynamicInitializer
void __cdecl CBazaarWnd_DynamicInitializer()   // 0x004082c0
{
    ((CUITextureInfo*)CBazaarWnd_c_tiEmpty)->CUITextureInfo::CUITextureInfo(g_0x0062ffe0, 0); // 0x00402285; 0x0062ffe0; 0x006301a0
}
