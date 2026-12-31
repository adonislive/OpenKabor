class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CParamClass.h"
#include "CMemoryStream.h"

// 0x005b25f0 CParamClass::WriteToStream (Mac, MMOBUGS EQClasses.h:3115): writes the CXMLData part (CXMLData::WriteToStream 0x005c1a70)
// and Item (CMemoryStream::PutString 0x005c4b60), then calls GetStreamSize 0x005b25a0 (the result unused)
#pragma optimize("t", on)
#include "CXMLData.h"
void CParamClass::WriteToStream(CMemoryStream& ms) {
    CMemoryStream* stream = &ms;   // slot 3 (CParamClass.h); ReadFromStream 0x005b25c0 takes the stream the same way
    CXMLData::WriteToStream(*stream); // 0x005c1a70
    stream->PutString(Item);   // 0x005c4b60
    CParamClass::GetStreamSize(); // 0x005b25a0
}
