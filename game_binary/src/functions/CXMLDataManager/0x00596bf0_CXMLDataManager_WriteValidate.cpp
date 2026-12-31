// CXMLDataManager::WriteValidate (0x00596bf0) -- writes the stream (slot 5), returns true
#pragma optimize("t", on)
#include "CXMLDataManager.h"

bool CXMLDataManager::WriteValidate(CMemoryStream& stream)   // 0x00596bf0
{
    WriteToStream(stream);
    return true;
}
