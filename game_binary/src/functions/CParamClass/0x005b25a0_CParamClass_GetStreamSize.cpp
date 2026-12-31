
// 0x005b25a0 CParamClass::GetStreamSize (Mac, MMOBUGS EQClasses.h:3111): CXMLData's stream size (CXMLData::GetStreamSize 0x005c1a50)
// plus Item's (CMemoryStream::GetStringSize 0x005c4b40)

#pragma optimize("t", on)
#include "CXMLData.h"
#include "CMemoryStream.h"

#include "CParamClass.h"
int CParamClass::GetStreamSize()   // 0x005b25a0
{
    int headerSize = CXMLData::GetStreamSize(); // 0x005c1a50
    return CMemoryStream::GetStringSize(Item) + headerSize;
}
#pragma optimize("", on)
