// Suite_EQ's own chain: it ends the module's code, and its object 0x00630700 starts the module's data. This function
// was CSpellBookWnd_DynamicInitializer3 0x004376d5, named for the file before it.
#include "CXStr.h"
// It constructs Suite_EQ_c_tiEmpty (0x00630700): CUITextureInfo::CUITextureInfo 0x00402285 with the empty string (0x0062ffe0) and 0.

#include "CUITextureInfo.h"   // the real class (0x00402285)
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, the build reads 0 of 4 (the link keeps another copy of CXStr::Empty, 0x570af0 -> 0x57f550).
// 0x004376d5 Suite_EQ_DynamicInitializer
void __cdecl Suite_EQ_DynamicInitializer()   // 0x004376d5
{
    ((CUITextureInfo*)0x630700)->CUITextureInfo::CUITextureInfo((const char*)0x62ffe0, 0); // 0x00402285; 0x630700 is Suite_EQ_c_tiEmpty
}
