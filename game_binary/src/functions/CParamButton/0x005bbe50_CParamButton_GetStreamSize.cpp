#include "CParamControl.h"
#include "CMemoryStream.h"

// 0x005bbe50 CParamButton::GetStreamSize (Mac, MMOBUGS EQClasses.h:3079): the CParamControl part's size
// (CParamControl::GetStreamSize 0x005baba0) + 1 (Style_Checkbox) + each string's (RadioGroup, Text, SoundPressed, SoundUp,
// SoundFlyby; CMemoryStream::GetStringSize 0x005c4b40) + ButtonDrawTemplate's (CParamButtonDrawTemplate::GetStreamSize 0x005b4c90)
// + DecalOffset's and DecalSize's (CParamPoint / CParamSize::GetStreamSize 0x005b2940, the one folded copy)
#pragma optimize("t", on)
#include "CParamButton.h"
int CParamButton::GetStreamSize()   // 0x005bbe50
{
    int size = CParamControl::GetStreamSize() + 1; // 0x005baba0
    size += CMemoryStream::GetStringSize(RadioGroup);
    size += CMemoryStream::GetStringSize(Text);
    size += ButtonDrawTemplate.GetStreamSize();
    size += CMemoryStream::GetStringSize(SoundPressed);
    size += CMemoryStream::GetStringSize(SoundUp);
    size += CMemoryStream::GetStringSize(SoundFlyby);
    size += DecalOffset.GetStreamSize();
    return size + DecalSize.GetStreamSize();
}
#pragma optimize("", on)
