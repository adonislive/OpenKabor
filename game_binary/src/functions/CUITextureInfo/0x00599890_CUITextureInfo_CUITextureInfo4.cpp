// 0x00599890 CUITextureInfo::CUITextureInfo(CXStr name, CXSize size) (MMOBUGS EQClasses.h:4671 CUITextureInfo(CXStr, CXSize)):
// a valid texture of that name and size, not loaded yet (TextureSlot -1)
// LoadSidl 0x005992c0 builds each texture of its Textures list with it (the XML texture entry's name and size).


#include "CXStr.h"
#include "CXSize.h"
#include "CUITextureInfo.h"

#pragma optimize("t", on)
// 0x00599890
CUITextureInfo::CUITextureInfo(CXStr name, CXSize size)
{
    Valid = 1;
    Name = name;
    Width = size.cx;
    TextureSlot = -1;
    Height = size.cy;
}
#pragma optimize("", on)
