class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
#include "CXMLData.h"
#include "CMemoryStream.h"
// 0x005c1a60 CXMLData::ReadFromStream (Mac, MMOBUGS EQClasses.h:4744): reads ItemName (CMemoryStream::GetString 0x005a9330)
void CXMLData::ReadFromStream(CMemoryStream& stream) {
    CMemoryStream* ds = &stream;   // 0x005c1a60
    ds->GetString(ItemName); // 0x005a9330
}
