#include "CTrackingWnd.h"

// 0x00438ff7 CTrackingWnd_RemoveFromListWndByData
#include "CListWnd.h"
void CTrackingWnd::RemoveFromListWndByData(int data)   // 0x00438ff7
{
    int savedData = -1;
    if (TrackingList) {
        int curSel = TrackingList->GetCurSel(); // 0x00578e40
        if (curSel >= 0) {
            savedData = TrackingList->GetItemData(curSel); // 0x00578e80
        }
        int idx = GetListIdByData(data); // 0x0043905b
        if (idx >= 0) {
            TrackingList->RemoveString(idx); // 0x00579970
        }
        if (savedData >= 0) {
            int newIdx = GetListIdByData(savedData); // 0x0043905b
            if (newIdx >= 0) {
                TrackingList->SetCurSel(newIdx); // 0x00579af0
            }
        }
    }
}
