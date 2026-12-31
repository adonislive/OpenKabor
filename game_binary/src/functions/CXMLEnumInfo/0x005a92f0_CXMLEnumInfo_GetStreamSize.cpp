// CXMLEnumInfo::GetStreamSize (0x005a92f0) -- the bytes WriteToStream 0x005a9390 writes: the name's and the values' stream sizes
// (CMemoryStream::GetStringSize 0x005c4b40 / 0x005c4c90)
// (MMOBUGS EQClasses.h:4818 int GetStreamSize())
#pragma optimize("t", on)
#include "CXMLEnumInfo.h"
#include "CMemoryStream.h"

int CXMLEnumInfo::GetStreamSize()   // 0x005a92f0
{
    int hdr = CMemoryStream::GetStringSize(Name);
    int content = CMemoryStream::GetStringSize(Values);
    return content + hdr;
}
#pragma optimize("", on)
