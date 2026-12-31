class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CParamClass.h"
#include "CMemoryStream.h"


// 0x005b25c0 CParamClass::ReadFromStream (Mac, MMOBUGS EQClasses.h:3114): reads the CXMLData part (CXMLData::ReadFromStream 0x005c1a60)
// and Item (CMemoryStream::GetString 0x005a9330), then calls GetStreamSize 0x005b25a0 (the result unused)

#pragma optimize("t", on)
#include "CXMLData.h"
void CParamClass::ReadFromStream(CMemoryStream& ms) {
    CMemoryStream* stream = &ms;   // slot 2 (CParamClass.h); WriteToStream 0x005b25f0 takes the stream the same way
    CXMLData::ReadFromStream(*stream); // 0x005c1a60
    stream->GetString(Item); // 0x005a9330
    CParamClass::GetStreamSize(); // 0x005b25a0
}
