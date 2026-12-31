// CXMLParamManager::AllocPtr (0x00596ed0) -- makes the CParam* of the type (a copy of src), hands it to ptr
// (MMOBUGS EQClasses.h:4829 and Mac: AllocPtr(CXMLDataPtr&, int, const CXMLData*)); XMLParamAlloc 0x005ae160 is its definer's name
#pragma optimize("t", on)
#include "CXMLParamManager.h"
class CParam;
CParam* XMLParamAlloc(int type, const CParam* source);   // 0x005ae160 (definer's declaration)

CXMLData* CXMLParamManager::AllocPtr(CXMLDataPtr& ptr, int type, const CXMLData* src)   // 0x00596ed0
{
    CXMLData* result = (CXMLData*)XMLParamAlloc(type, (const CParam*)src);   // 0x005ae160
    ptr.SetNewPtr(result);                                         // 0x005a92a0
    return result;
}
