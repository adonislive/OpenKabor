class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b2750 CParamRGB::WriteToStream (Mac, MMOBUGS EQClasses.h:3335): writes the CParamClass part (CParamClass::WriteToStream 0x005b25f0),
// then Alpha, R, G, B (four ints at the stream's cursor), then calls GetStreamSize 0x005b26e0 (the result unused)
#pragma optimize("t", on)

#include "CParamRGB.h"
void CParamRGB::WriteToStream(CMemoryStream& stream)   // 0x005b2750
{
    CMemoryStream* buf = &stream;
    CParamClass::WriteToStream(*buf);   // 0x005b25f0 (the base-class member, called directly)

    *(int*)(buf)->Cursor = Alpha;
    buf->Cursor += 4;
    *(int*)(buf)->Cursor = R;
    buf->Cursor += 4;
    *(int*)(buf)->Cursor = G;
    buf->Cursor += 4;
    *(int*)(buf)->Cursor = B;
    buf->Cursor += 4;

    this->CParamRGB::GetStreamSize(); // 0x005b26e0 (called directly)
}
