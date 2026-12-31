class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005bf570 CParamCombobox::WriteToStream (Mac, MMOBUGS EQClasses.h:3131): CParamControl's part (0x005bac70), Button, ListHeight,
// Choices (CMemoryStream::PutString 0x005c4ce0); then GetStreamSize 0x005bf4f0

#pragma optimize("t", on)
#include "CParamCombobox.h"
#include "CMemoryStream.h"
void CParamCombobox::WriteToStream(CMemoryStream& ms)   // 0x005bf570
{
    CMemoryStream* stream = &ms;
    CParamControl::WriteToStream(*stream);   // 0x005bac70 (the base-class member, called directly)

    // Button
    int* pos = (int*)stream->Cursor;
    *pos = Button;

    stream->Cursor += 4;

    // ListHeight
    pos = (int*)stream->Cursor;
    *pos = ListHeight;

    // then Choices
    stream->Cursor += 4;
    stream->PutString(Choices);   // 0x005c4ce0

    CParamCombobox::GetStreamSize(); // 0x005bf4f0
}
#pragma optimize("", on)
