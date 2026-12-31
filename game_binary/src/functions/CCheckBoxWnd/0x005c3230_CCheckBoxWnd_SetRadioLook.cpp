#include "CCheckBoxWnd.h"
// 0x005c3230 CCheckBoxWnd::SetRadioLook (MMOBUGS EQClasses.h:1187): unless the box draws its own textures (DrawTextures), its
// ButtonTemplate takes the radio template CCheckBoxWnd_sm_bdtRadio (0x0080a138: the name by CXStr::operator= 0x00576140, then the ten
// textures)

#pragma optimize("t", on)

#include "CXStr.h"


void CCheckBoxWnd::SetRadioLook()   // 0x005c3230
{
    if (DrawTextures != 0) return;
    ButtonTemplate = CCheckBoxWnd_sm_bdtRadio;   // 0x0080a138: the implicit operator= (Name by CXStr::operator= 0x00576140, then the ten textures)
}
