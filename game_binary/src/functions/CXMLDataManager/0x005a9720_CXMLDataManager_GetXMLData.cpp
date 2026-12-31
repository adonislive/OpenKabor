// CXMLDataManager::GetXMLData(int, int) (0x005a9720) -- the data of the class's item (Classes, then that class's Items), or 0 when
// either index is out of range
// (Mac, MMOBUGS EQClasses.h:4777 CXMLData* GetXMLData(int, int); MMOBUGS eqgame.h:388 CXMLDataManager__GetXMLData 0x5A9720)
#pragma optimize("t", on)
#include "CXMLDataManager.h"
CXMLData* CXMLDataManager::GetXMLData(int xmlIdx, int dataIdx)   // 0x005a9720
{
    if (xmlIdx < 0 || xmlIdx >= Classes.Count)
        return 0;
    int oBkt = xmlIdx >> Classes.PageShift;
    int oOff = xmlIdx & Classes.PageMask;
    ArrayClass2<CXMLDataPtr>* sub = &Classes.Pages[oBkt][oOff].Items;
    if (dataIdx < 0 || dataIdx >= sub->Count)
        return 0;
    int iBkt = dataIdx >> sub->PageShift;
    int iOff = dataIdx & sub->PageMask;
    CXMLDataPtr* bkt = sub->Pages[iBkt];
    return bkt[iOff].Data;
}
