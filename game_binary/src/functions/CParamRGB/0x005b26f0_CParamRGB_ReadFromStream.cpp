class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b26f0 CParamRGB::ReadFromStream (Mac, MMOBUGS EQClasses.h:3334): reads the CParamClass part (CParamClass::ReadFromStream 0x005b25c0),
// then Alpha, R, G, B (four ints from the stream's cursor), then calls GetStreamSize 0x005b26e0 (the result unused)
#pragma optimize("t", on)



#include "CParamRGB.h"
void CParamRGB::ReadFromStream(CMemoryStream& stream)   // 0x005b26f0
{
    CMemoryStream* ds = &stream;
    CParamClass::ReadFromStream(*ds);   // 0x005b25c0 (the base-class member, called directly)
    Alpha = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    R = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    G = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    B = *(int*)(ds)->Cursor;
    ds->Cursor += 4;
    this->CParamRGB::GetStreamSize(); // 0x005b26e0 (called directly)
}
#pragma optimize("", on)
