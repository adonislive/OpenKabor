#include "EQ_PC.h"
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
// 0x00401bc3 CAAWnd_Init

#include "CListWnd.h"


#include "StringTable.h"


#include "CXStr.h"



#include "CAAWnd.h"
void CAAWnd::Init()   // 0x00401bc3
{
    if (g_pCharInfo == 0)
        return;

    Initialized = 1;

    int abilityIndex = 0;
    unsigned short clsTmp = g_pCharInfo->Class;

    ListCount[4] = 0;
    ListCount[3] = 0;
    ListCount[2] = 0;
    ListCount[1] = 0;
    ListCount[0] = 0;

    int classId = clsTmp;

    do {
        AltAdvEntry* entry;
        if (g_pAltAdvManager->AbilitiesByClass(classId, abilityIndex) != 0 && // 0x004b8231
            (entry = g_pAltAdvManager->Abilities[(short)abilityIndex], entry->Enabled != 0)) {
            {
                switch (entry->Type) {
                case 1:
                    Abilities[0][ListCount[0]][0] = abilityIndex;
                    ListCount[0] = ListCount[0] + 1;
                    break;
                case 2:
                    Abilities[1][ListCount[1]][0] = abilityIndex;
                    ListCount[1] = ListCount[1] + 1;
                    break;
                case 3:
                    Abilities[2][ListCount[2]][0] = abilityIndex;
                    ListCount[2] = ListCount[2] + 1;
                    break;
                case 4:
                    Abilities[3][ListCount[3]][0] = abilityIndex;
                    ListCount[3] = ListCount[3] + 1;
                    break;
                case 5:
                    Abilities[4][ListCount[4]][0] = abilityIndex;
                    ListCount[4] = ListCount[4] + 1;
                    break;
                }
            }
        }
        abilityIndex++;
    } while (abilityIndex < 0xe3);

    int outerIndex = 0;
    if (NumGroups > 0) {
        CListWnd** currentList = Lists;   // one walker over Lists that also reads ListCount as ((int*)currentList)[6], on purpose (measured): Lists[i] / ListCount[i], or a walker per array, changes the code
        do {
            CListWnd* listWnd = *currentList;
            if (listWnd) {
                listWnd->DeleteAll();
                int innerIndex = 0;
                if (((int*)currentList)[6] > 0) {
                    do {
                        {
                            int stringId = g_pAltAdvManager->Abilities[(short)Abilities[outerIndex][innerIndex][0]]->LabelId;
                            char* name = g_pStringTable->getString(stringId, 0); // 0x007f9490; 0x00550efe
                            CXStr temp((const char*)name);
                            Abilities[outerIndex][innerIndex][1] = (*currentList)->AddString(temp, -1, 0, 0); // 0x005797a0
                        }
                        innerIndex++;
                    } while (innerIndex < ((int*)currentList)[6]);
                }
            }
            outerIndex++;
            currentList++;
        } while (outerIndex < NumGroups);
    }

    CachedAAExp = -1;
    CachedAAPercent = -1;
    CachedTotalPoints = -1;
}
