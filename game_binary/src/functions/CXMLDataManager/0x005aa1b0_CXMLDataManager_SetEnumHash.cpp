// CXMLDataManager::SetEnumHash (0x005aa1b0) -- empties the enum hash (Reset 0x005adec0) and fills it again: "<enum>:<value>" -> the
// value's index (Insert 0x005adde0)
// (Mac, MMOBUGS EQClasses.h:4796 void SetEnumHash(), protected)
#include "CXMLDataManager.h"
#pragma optimize("t", on)

void CXMLDataManager::SetEnumHash()   // 0x005aa1b0
{
    EnumHash.Reset();                                          // 0x005adec0
    unsigned int elementIndex = 0;
    if (Enums.Count > 0) {
        do {
            CXMLEnumInfo* el = &Enums.Pages[(int)elementIndex >> Enums.PageShift][(unsigned int)Enums.PageMask & elementIndex];
            int itemIndex = 0;
            if (el->Values.Count > 0) {
                do {
                    {
                        CXStr local(el->Name);
                        local += (char)0x3a;                    // 0x00577430
                        int row2 = itemIndex >> el->Values.PageShift;
                        CXStr** b2 = el->Values.Pages;
                        local += b2[row2][itemIndex & el->Values.PageMask];   // 0x005770d0
                        EnumHash.Insert(local, itemIndex);     // 0x005adde0
                    }
                    ++itemIndex;
                } while (itemIndex < el->Values.Count);
            }
            ++elementIndex;
        } while ((int)elementIndex < Enums.Count);
    }
}
