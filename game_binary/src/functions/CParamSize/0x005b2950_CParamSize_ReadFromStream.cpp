class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CMemoryStream.h"

// 0x005b2950 CParamSize::ReadFromStream (Mac, MMOBUGS EQClasses.h:3398): reads the CXMLData part (CXMLData::ReadFromStream 0x005c1a60),
// then CX and CY (two ints from the stream's cursor), then calls GetStreamSize 0x005b2940 (the result unused).
// CParamPoint::ReadFromStream 0x005b2950 (Mac, MMOBUGS EQClasses.h:3319) is the same code, folded (below)

#include "CXMLData.h"


#pragma optimize("t", on)
#include "CParamSize.h"
void CParamSize::ReadFromStream(CMemoryStream& stream)   // 0x005b2950
{
    CMemoryStream* buf = &stream;
    CXMLData::ReadFromStream(*buf); // 0x005c1a60

    CX = *(int*)(buf)->Cursor;
    buf->Cursor += 4;

    CY = *(int*)(buf)->Cursor;
    buf->Cursor += 4;

    this->CParamSize::GetStreamSize(); // 0x005b2940 (called directly)
}

#include "CParamPoint.h"
void CParamPoint::ReadFromStream(CMemoryStream& stream)   // CParamPoint vtable 0x005eb094 slot 2 = 0x005b2950: the same code, folded (compiler_generated.txt fold line)
{
    CMemoryStream* buf = &stream;
    CXMLData::ReadFromStream(*buf); // 0x005c1a60

    X = *(int*)(buf)->Cursor;
    buf->Cursor += 4;

    Y = *(int*)(buf)->Cursor;
    buf->Cursor += 4;

    this->CParamPoint::GetStreamSize(); // 0x005b2940 (CParamPoint's own slot 1, folded there)
}
