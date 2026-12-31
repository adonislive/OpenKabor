class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CXMLData.h"
#include "CMemoryStream.h"
// 0x005c1a70 CXMLData::WriteToStream (Mac, MMOBUGS EQClasses.h:4745): writes ItemName (CMemoryStream::PutString 0x005c4b60)
void CXMLData::WriteToStream(CMemoryStream& stream) {
    CMemoryStream* ds = &stream;   // 0x005c1a70
    ds->PutString(ItemName);
}
