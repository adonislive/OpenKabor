#include "CTrackingWnd.h"

// 0x0043905b CTrackingWnd_GetListIdByData
// MMOBUGS's list's name only (EQClasses.h:4599, int GetListIdByData(unsigned int); EQClasses.cpp:2855); Mac and PPC
// have no such name. Ours: FindItemIndexByData. It returns the row of TrackingList whose item data equals the
// argument, or -1. Callers: RemoveFromListWndByData 0x00438ff7 (twice).
#include "CListWnd.h"
int CTrackingWnd::GetListIdByData(int targetItemData)   // 0x0043905b
{
    CListWnd* list = TrackingList;
    if (list) {
        int count = list->Lines.count;
        for (int i = 0; i < count; i++) {
            if (TrackingList->GetItemData(i) == targetItemData) { // 0x00578e80
                return i;
            }
        }
    }
    return -1;
}
