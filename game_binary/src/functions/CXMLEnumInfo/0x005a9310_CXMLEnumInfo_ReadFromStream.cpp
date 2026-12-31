// CXMLEnumInfo::ReadFromStream (0x005a9310) -- reads the name, then the values (CMemoryStream::GetString 0x005a9330 / 0x005c4d30)
// (MMOBUGS EQClasses.h:4819 void ReadFromStream(CMemoryStream&))
#pragma optimize("t", on)
#include "CXMLEnumInfo.h"
#include "CMemoryStream.h"

void CXMLEnumInfo::ReadFromStream(CMemoryStream& stream)   // 0x005a9310
{
    stream.GetString(Name);   // 0x005a9330
    stream.GetString(Values);      // 0x005c4d30
}
