#include "CParamClass.h"
#include "CMemoryStream.h"

// 0x005b66c0 CParamScrollbarDrawTemplate::GetStreamSize (Mac, MMOBUGS EQClasses.h:3379): CParamClass's size (0x005b25a0) + the sizes of
// UpButton, DownButton, Thumb, MiddleTextureInfo (CMemoryStream::GetStringSize 0x005c4b40) and MiddleTint

#pragma optimize("t", on)

#include "CParamScrollbarDrawTemplate.h"
int CParamScrollbarDrawTemplate::GetStreamSize()   // 0x005b66c0
{
    int total = CParamClass::GetStreamSize(); // 0x005b25a0
    total += this->UpButton.GetStreamSize();
    total += this->DownButton.GetStreamSize();
    total += this->Thumb.GetStreamSize();
    total += CMemoryStream::GetStringSize(this->MiddleTextureInfo);   // 0x005c4b40
    total += this->MiddleTint.GetStreamSize();
    return total;
}
