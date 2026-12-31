#include "CXStr.h"
// It constructs CUITexturePiece_c_tiEmpty (0x00630030): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x004042a0 CUITexturePiece_DynamicInitializer: builds g_EmptyTextureInfo (0x00630030) as CUITextureInfo("", 0)
void __cdecl CUITexturePiece_DynamicInitializer()   // 0x004042a0
{
    // Left on purpose (measured): g_EmptyTextureInfo by its literal address. Written as
    // g_EmptyTextureInfo.CUITextureInfo::CUITextureInfo(...) (extern "C" CUITextureInfo CUITexturePiece_c_tiEmpty) the build gives 0 of 4:
    // the fold at 0x00570af0 (~CButtonDrawTemplate / CXStr::Empty) lands 0xE8B0 bytes later and the code from 0x00570b10 on
    // moves 0x20 bytes, as 0x00595a70's note records for another reference.
    ((CUITextureInfo*)0x630030)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x630030 is CUITexturePiece_c_tiEmpty
}
