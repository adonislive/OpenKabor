// CXMLDataPtr::AllocPtr (0x005a9290) -- the base's: returns 0, no data (CXMLParamManager::AllocPtr 0x00596ed0 makes the data)
// (Mac, MMOBUGS EQClasses.h:4809 virtual CXMLData* AllocPtr(int, const CXMLData*), protected; CXMLDataPtr's vtable 0x005eb244 slot 1)
#pragma optimize("t", on)   // eqgame compiled this function /Ot (16-byte aligned, 0x90-padded)
#include "CXMLDataPtr.h"

CXMLData* CXMLDataPtr::AllocPtr(int type, const CXMLData* src)   // 0x005a9290
{
    return 0;
}
