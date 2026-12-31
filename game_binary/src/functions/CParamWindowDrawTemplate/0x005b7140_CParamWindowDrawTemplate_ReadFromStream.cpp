class CMemoryStream;   // the virtual stream parameter (CXMLData.h)

// 0x005b7140 CParamWindowDrawTemplate::ReadFromStream (Mac, MMOBUGS EQClasses.h:3633): CParamClass's part (0x005b25c0), Background,
// then the seven member templates from the stream; then GetStreamSize 0x005b70c0

#pragma optimize("t", on)




#include "CParamWindowDrawTemplate.h"
#include "CMemoryStream.h"   // CMemoryStream
void CParamWindowDrawTemplate::ReadFromStream(CMemoryStream& ms)   // 0x005b7140
{
    CMemoryStream* stream = &ms;
    CParamClass::ReadFromStream(*stream);   // 0x005b25c0 (CParamClass.h's member)

    Background = *(int*)stream->Cursor;
    stream->Cursor += 4;

    VSBTemplate.ReadFromStream(*stream);
    HSBTemplate.ReadFromStream(*stream);
    CloseBox.ReadFromStream(*stream);
    MinimizeBox.ReadFromStream(*stream);
    TileBox.ReadFromStream(*stream);
    Border.ReadFromStream(*stream);
    Titlebar.ReadFromStream(*stream);

    CParamWindowDrawTemplate::GetStreamSize(); // 0x005b70c0
}
