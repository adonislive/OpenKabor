// CXMLDataManager::GetClassIdx (0x005a98a0) -- the index of the class named pathString, or -1
// (Mac, MMOBUGS EQClasses.h:4778 int GetClassIdx(CXStr))
#include "Interlocked.h"
#include "CXMLDataManager.h"
#pragma optimize("t", on)
int CXMLDataManager::GetClassIdx(CXStr pathString)   // 0x005a98a0
{
    for (int i = 0; i < Classes.Count; i++) {
        if (Classes.Pages[i >> Classes.PageShift][Classes.PageMask & i].Name == pathString) {
            return i;
        }
    }
    return -1;
}
#pragma optimize("", on)
