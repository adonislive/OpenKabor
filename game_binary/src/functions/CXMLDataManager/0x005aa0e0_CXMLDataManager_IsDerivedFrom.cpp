// CXMLDataManager::IsDerivedFrom (0x005aa0e0) -- whether class sourceTypeId is class targetPathHash or derives from it (it walks the
// super type indices); a target below 0 is true for any valid class, an index past the classes false
// (Mac, MMOBUGS EQClasses.h:4774 bool IsDerivedFrom(int, int))
#pragma optimize("t", on)
#include "CXMLDataManager.h"
inline int ParentOf(ArrayClass2<CXMLDataClass>& t, int i)   // the class's super type index
{
    int s = t.PageShift;
    return t.Pages[i >> s][t.PageMask & (unsigned int)i].SuperIdx;
}
bool CXMLDataManager::IsDerivedFrom(int targetPathHash, int sourceTypeId)   // 0x005aa0e0
{
    if (sourceTypeId < 0) return 0;
    if (sourceTypeId >= Classes.Count) return 0;
    if (targetPathHash >= Classes.Count) return 0;
    if (targetPathHash < 0) return 1;
    if (sourceTypeId == targetPathHash) return 1;
    int currentNodeId = ParentOf(Classes, sourceTypeId);
    while (currentNodeId >= 0) {
        if (ParentOf(Classes, sourceTypeId) == targetPathHash) return 1;
        sourceTypeId = ParentOf(Classes, sourceTypeId);
        currentNodeId = ParentOf(Classes, sourceTypeId);
    }
    return 0;
}
#pragma optimize("", on)
