class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b2aa0 CParamSize::WriteToStream (Mac, MMOBUGS EQClasses.h:3399): writes the CXMLData part (CXMLData::WriteToStream 0x005c1a70),
// then CX and CY (two ints at the stream's cursor), then calls GetStreamSize 0x005b2940 (the result unused).
// CParamPoint::WriteToStream 0x005b2aa0 (Mac, MMOBUGS EQClasses.h:3320) is the same code, folded (below)

#include "CXMLData.h"


#pragma optimize("t", on)
#include "CParamSize.h"
void CParamSize::WriteToStream(CMemoryStream& stream)   // 0x005b2aa0
{
    CMemoryStream* buf = &stream;
    CXMLData::WriteToStream(*buf); // 0x005c1a70

    *(int*)(buf)->Cursor = CX;
    buf->Cursor += 4;

    *(int*)(buf)->Cursor = CY;
    buf->Cursor += 4;

    this->CParamSize::GetStreamSize(); // 0x005b2940 (called directly)
}

#include "CParamPoint.h"
void CParamPoint::WriteToStream(CMemoryStream& stream)   // CParamPoint vtable 0x005eb094 slot 3 = 0x005b2aa0: the same code, folded (compiler_generated.txt fold line)
{
    CMemoryStream* buf = &stream;
    CXMLData::WriteToStream(*buf); // 0x005c1a70

    *(int*)(buf)->Cursor = X;
    buf->Cursor += 4;

    *(int*)(buf)->Cursor = Y;
    buf->Cursor += 4;

    this->CParamPoint::GetStreamSize(); // 0x005b2940 (CParamPoint's own slot 1, folded there)
}
#pragma optimize("", on)
