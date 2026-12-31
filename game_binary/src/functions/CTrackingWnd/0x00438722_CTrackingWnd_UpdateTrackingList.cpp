#include <string.h>  // strcpy, strcat (the real C runtime header)
#include "CTrackingWnd.h"
#include "EQPlayer.h"
// 0x00438722 CTrackingWnd_UpdateTrackingList -- CAAWnd CXStr R4 recipe: dtor + pragma y off + implicit conversion
#pragma optimize("y", off)


#include "CEverQuest.h"
#include "CListWnd.h"
#include "CXStr.h"

void CTrackingWnd::UpdateTrackingList(bool keepSelection)   // 0x00438722
{
    char localBuf[80];

    if (TrackingList) {
        int savedSel = -1;
        int i;
        TrackEntry* entry;
        int color;
        if (keepSelection) {
            int curSel = TrackingList->GetCurSel(); // 0x00578e40
            if (curSel >= 0) {
                savedSel = TrackingList->GetItemData(curSel); // 0x00578e80
            }
        }

        TrackingList->ClearAllSel(); // 0x00579cc0
        TrackingList->DeleteAll();   // slot 69

        i = 0;
        entry = Entries;
        do {
            if (entry->Entity != 0 && (entry->Flags & 1) == 0) {
                color = GetTrackColor(i); // 0x0043868b
                if (entry->Flags & 4) {
                    strcpy(localBuf, ":");  // 0x005c63c0; 0x005fe858
                    char* name = g_pEverQuest->trimName(entry->Entity->Name); // 0x00537d39
                    strcat(localBuf, name);  // 0x005c63d0
                } else {
                    char* name = g_pEverQuest->trimName(entry->Entity->Name); // 0x00537d39
                    strcpy(localBuf, name);  // 0x005c63c0
                }
                int idx = TrackingList->AddString(localBuf, color, i, 0); // 0x005797a0
                if (savedSel >= 0) {
                    EQPlayer* savedEntity = Entries[savedSel].Entity;
                    if (savedEntity != 0) {
                        if ((short)entry->Entity->SpawnId == (short)savedEntity->SpawnId) {
                            TrackingList->SetCurSel(idx); // 0x00579af0
                        }
                    }
                }
            }
            i++;
            entry++;
        } while (i < 1000);
    }
}
