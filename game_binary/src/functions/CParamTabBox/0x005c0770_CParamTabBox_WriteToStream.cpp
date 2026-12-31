class CMemoryStream;   // the virtual stream parameter (CXMLData.h)

// 0x005c0770 CParamTabBox::WriteToStream (Mac, MMOBUGS EQClasses.h:3589): CParamControl's part (0x005bac70), TabBorderTemplate,
// PageBorderTemplate, Pages (CMemoryStream::PutUInt32 0x005c4e60); then GetStreamSize 0x005c06f0

#pragma optimize("t", on)
#include "CParamTabBox.h"
#include "CMemoryStream.h"
void CParamTabBox::WriteToStream(CMemoryStream& ms)   // 0x005c0770
{
    CMemoryStream* stream = &ms;
    CParamControl::WriteToStream(*stream);   // 0x005bac70 (the base-class member, called directly)

    // TabBorderTemplate
    int* pos = (int*)stream->Cursor;
    *pos = TabBorderTemplate;

    stream->Cursor += 4;

    // PageBorderTemplate
    pos = (int*)stream->Cursor;
    *pos = PageBorderTemplate;

    // then Pages
    stream->Cursor += 4;
    stream->PutUInt32(Pages);   // 0x005c4e60

    CParamTabBox::GetStreamSize(); // 0x005c06f0
}
#pragma optimize("", on)
