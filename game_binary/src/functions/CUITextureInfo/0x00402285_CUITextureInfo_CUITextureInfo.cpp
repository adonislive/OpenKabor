// 0x00402285 CUITextureInfo::CUITextureInfo(CXStr, int)
// takes CXStr by value + int arg
// SEH from CXStr destructor cleanup + C++ operator= call

#include "CUITextureInfo.h"

// 0x00402285
CUITextureInfo::CUITextureInfo(CXStr s, int arg2) : Name() {
    Valid = 1;
    Name = s;
    Height = arg2;
    Width = arg2;
    TextureSlot = -1;
}
