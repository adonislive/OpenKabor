// CXMLDataManager::GetNumItem (0x005a9860) -- the number of the class's items, or 0 when the index is out of range
// (Mac, MMOBUGS EQClasses.h:4781 int GetNumItem(int))
#pragma optimize("t", on)
#include "CXMLDataManager.h"
int CXMLDataManager::GetNumItem(int index)   // 0x005a9860
{
    if (index < 0 || index >= Classes.Count)
        return 0;
    int bucketIdx = index >> Classes.PageShift;
    int offset = index & Classes.PageMask;
    CXMLDataClass* bucket = Classes.Pages[bucketIdx];
    return bucket[offset].Items.Count;   // the class's item count
}
#pragma optimize("", on)
