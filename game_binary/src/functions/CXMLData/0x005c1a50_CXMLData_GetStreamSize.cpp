// 0x005c1a50 CXMLData::GetStreamSize (Mac, MMOBUGS EQClasses.h:4741): ItemName's stream size (CMemoryStream::GetStringSize 0x005c4b40)
#include "CXMLData.h"
#include "CMemoryStream.h"
#pragma optimize("t", on)
int CXMLData::GetStreamSize() {   // 0x005c1a50
    return CMemoryStream::GetStringSize(ItemName);
}
#pragma optimize("", on)
