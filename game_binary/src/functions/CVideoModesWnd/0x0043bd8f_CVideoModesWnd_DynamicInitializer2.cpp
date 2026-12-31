// Not CVideoModesWnd's chain: a source file of its own with no code left in our binary (its object 0x0063ae90 comes after
// CVideoModesWnd's data and before EQ_3DView's 0x0063aea4; no source names the file), so it keeps the nearest named file's name.
#include "CXStr.h"
// It constructs CVideoModesWnd_c_tiEmpty2 (0x0063ae90): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x0043bd8f CVideoModesWnd_DynamicInitializer2
void __cdecl CVideoModesWnd_DynamicInitializer2()   // 0x0043bd8f
{
    ((CUITextureInfo*)0x63ae90)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x63ae90 is CVideoModesWnd_c_tiEmpty2
}
