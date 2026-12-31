#include "CTrackingWnd.h"

// 0x00438f7c CTrackingWnd_RemovePlayerFromTracking
// thiscall: ECX=this, 1 stack param (RET 4)



void CTrackingWnd::RemovePlayerFromTracking(EQPlayer* player)   // 0x00438f7c
{
    if (!Activated)
        return;
    for (int i = 0; i < 1000; i++) {
        if (Entries[i].Entity == player) {
            RemovePlayerFromTracking(i); // 0x00438fc5
            if (Activated) {
                RemoveFromListWndByData(i); // 0x00438ff7
            }
            return;
        }
    }
}
