class CMemoryStream;   // the virtual stream parameter (CXMLData.h)

// 0x005b71e0 CParamWindowDrawTemplate::WriteToStream (Mac, MMOBUGS EQClasses.h:3634): CParamClass's part (0x005b25f0), Background,
// then the seven member templates to the stream; then GetStreamSize 0x005b70c0

#pragma optimize("t", on)




#include "CParamWindowDrawTemplate.h"
#include "CMemoryStream.h"   // CMemoryStream
void CParamWindowDrawTemplate::WriteToStream(CMemoryStream& ms)   // 0x005b71e0
{
    CMemoryStream* stream = &ms;
    CParamClass::WriteToStream(*stream);   // 0x005b25f0 (CParamClass.h's member)

    *(int*)stream->Cursor = Background;
    stream->Cursor += 4;

    VSBTemplate.WriteToStream(*stream);
    HSBTemplate.WriteToStream(*stream);
    CloseBox.WriteToStream(*stream);
    MinimizeBox.WriteToStream(*stream);
    TileBox.WriteToStream(*stream);
    Border.WriteToStream(*stream);
    Titlebar.WriteToStream(*stream);

    CParamWindowDrawTemplate::GetStreamSize(); // 0x005b70c0
}
