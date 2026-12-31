class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005c0720 CParamTabBox::ReadFromStream (Mac, MMOBUGS EQClasses.h:3588): CParamControl's part (0x005babd0), TabBorderTemplate,
// PageBorderTemplate, Pages (CMemoryStream::GetUInt32 0x005c4ec0); then GetStreamSize 0x005c06f0

#pragma optimize("t", on)

#include "CParamTabBox.h"
#include "CMemoryStream.h"
void CParamTabBox::ReadFromStream(CMemoryStream& ms)   // 0x005c0720
{
    CMemoryStream* stream = &ms;
    CParamControl::ReadFromStream(*stream);   // 0x005babd0 (the base-class member, called directly)

    // TabBorderTemplate
    int* pos = (int*)stream->Cursor;
    TabBorderTemplate = *pos;

    stream->Cursor += 4;

    // PageBorderTemplate
    pos = (int*)stream->Cursor;
    PageBorderTemplate = *pos;

    // then Pages
    stream->Cursor += 4;
    stream->GetUInt32(Pages);   // 0x005c4ec0

    CParamTabBox::GetStreamSize(); // 0x005c06f0
}
#pragma optimize("", on)
