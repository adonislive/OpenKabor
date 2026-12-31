// CXMLDataManager::ReadValidate (0x00596be0) -- reads the stream (slot 4), returns true
#pragma optimize("t", on)
#include "CXMLDataManager.h"

bool CXMLDataManager::ReadValidate(CMemoryStream& stream)   // 0x00596be0
{
    ReadFromStream(stream);
    return true;
}
