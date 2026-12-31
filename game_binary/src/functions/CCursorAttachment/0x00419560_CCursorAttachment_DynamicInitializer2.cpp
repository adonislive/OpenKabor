#include "CXStr.h"
// It constructs CCursorAttachment_c_tiEmpty2 (0x00630368): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x00419560 CCursorAttachment_DynamicInitializer2
void __cdecl CCursorAttachment_DynamicInitializer2()   // 0x00419560
{
    ((CUITextureInfo*)0x630368)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x630368 is CCursorAttachment_c_tiEmpty2
}
