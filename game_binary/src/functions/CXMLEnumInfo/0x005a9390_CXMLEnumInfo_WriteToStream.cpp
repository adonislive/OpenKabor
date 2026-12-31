// CXMLEnumInfo::WriteToStream (0x005a9390) -- writes the name, then the values (CMemoryStream::PutString 0x005c4b60 / 0x005c4ce0)
// (MMOBUGS EQClasses.h:4820 void WriteToStream(CMemoryStream&))
#pragma optimize("t", on)
#include "CXMLEnumInfo.h"
#include "CMemoryStream.h"
void CXMLEnumInfo::WriteToStream(CMemoryStream& stream)   // 0x005a9390
{
    stream.PutString(Name);     // 0x005c4b60
    stream.PutString(Values);   // 0x005c4ce0
}
