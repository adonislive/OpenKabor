// CXMLDataManager::GetItemIdx (0x005a9960) -- the index of the class's item named keyString (GetNumItem 0x005a9860, GetXMLData
// 0x005a9720), or -1
// (MMOBUGS EQClasses.h:4779 int GetItemIdx(int, CXStr))
#include "Interlocked.h"
#include "CXMLDataManager.h"
#pragma optimize("t", on)
int CXMLDataManager::GetItemIdx(int pathHash, CXStr keyString)   // 0x005a9960
{
    for (int i = 0; i < GetNumItem(pathHash); i++) {   // 0x005a9860
        CXMLData* data = GetXMLData(pathHash, i);       // 0x005a9720
        if (data != 0 && data->ItemName == keyString) {
            return i;
        }
    }
    return -1;
}
#pragma optimize("", on)
