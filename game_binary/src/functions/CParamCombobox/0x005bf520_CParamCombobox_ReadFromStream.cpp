class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
// 0x005bf520 CParamCombobox::ReadFromStream (Mac, MMOBUGS EQClasses.h:3130): CParamControl's part (0x005babd0), Button, ListHeight,
// Choices (CMemoryStream::GetString 0x005c4d30); then GetStreamSize 0x005bf4f0

#pragma optimize("t", on)
#include "CParamCombobox.h"
#include "CMemoryStream.h"
void CParamCombobox::ReadFromStream(CMemoryStream& ms)   // 0x005bf520
{
    CMemoryStream* stream = &ms;
    CParamControl::ReadFromStream(*stream);   // 0x005babd0 (the base-class member, called directly)

    // Button
    int* pos = (int*)stream->Cursor;
    Button = *pos;

    stream->Cursor += 4;

    // ListHeight
    pos = (int*)stream->Cursor;
    ListHeight = *pos;

    // then Choices
    stream->Cursor += 4;
    stream->GetString(Choices);   // 0x005c4d30

    CParamCombobox::GetStreamSize(); // 0x005bf4f0
}
#pragma optimize("", on)
