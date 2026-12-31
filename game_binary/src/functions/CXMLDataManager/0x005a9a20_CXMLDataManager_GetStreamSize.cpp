// CXMLDataManager::GetStreamSize (0x005a9a20) -- the bytes WriteToStream 0x005a9dc0 writes: the enumeration count and each
// enumeration (CXMLEnumInfo::GetStreamSize 0x005a92f0), the class count (GetNumClass 0x005a9850) and each class
// (CXMLDataClass::GetStreamSize 0x005a9410)
// (Mac, MMOBUGS EQClasses.h:4787 virtual int GetStreamSize(); vtable slot 3)
#include "CXMLDataManager.h"
#pragma optimize("t", on)
int CXMLDataManager::GetStreamSize()   // 0x005a9a20
{
    int totalSize = 4;
    int index = 0;
    if (Enums.Count > 0) {
        do {
            CXMLEnumInfo* el = &Enums.Pages[index >> Enums.PageShift][Enums.PageMask & index];
            totalSize += el->GetStreamSize();
            index++;
        } while (index < Enums.Count);
    }
    totalSize += 4;
    index = 0;
    if (GetNumClass() > 0) {
        do {
            CXMLDataClass* el = &Classes.Pages[index >> Classes.PageShift][Classes.PageMask & index];
            totalSize += el->GetStreamSize();
            index++;
        } while (index < GetNumClass());
    }
    return totalSize;
}
#pragma optimize("", on)
