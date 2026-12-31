
// 0x00438fc5 CTrackingWnd_RemovePlayerFromTracking
// MMOBUGS's list's name (EQClasses.h:4605, void RemovePlayerFromTracking(int); EQClasses.cpp:2849, its key
// CTrackingWnd__RemovePlayerFromTracking1): the int overload of RemovePlayerFromTracking(EQPlayer*) 0x00438f7c, which
// Mac and PPC have; they have no int one. Ours: RemovePlayerFromTracking2. It clears tracking entry `index`. Callers:
// the constructor 0x00437f45, GenerateTrackingList 0x0043885a, RemovePlayerFromTracking 0x00438f7c.
// FLD needs to be early. Try putting float assignment first in C++ order.
// Under /Os, scheduler may still move things, but source order often matters.



#include "CTrackingWnd.h"
void CTrackingWnd::RemovePlayerFromTracking(int index)   // 0x00438fc5
{
    float f = (-1.0f);   // 0x005e7378
    Entries[index].Entity = 0;
    Entries[index].Distance = f;
    Entries[index].Index = -1;
    Entries[index].Flags = 0;
}
