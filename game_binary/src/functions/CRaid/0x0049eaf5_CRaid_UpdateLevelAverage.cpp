#include "CRaidWnd.h"

// 0x0049eaf5 CRaid_UpdateLevelAverage
extern "C" unsigned char g_0x008092d8;


#include "CRaid.h"
#include "EQMisc.h"   // g_bNewUI
void CRaid::UpdateLevelAverage()   // 0x0049eaf5
{
    int avg = 0;
    if (g_bNewUI) {
        int count = MemberCount;
        if (count > 0) {
            avg = TotalLevels / count;
        }
        g_pRaidWnd->UpdateLevelAverage(avg); // 0x00431482
    }
}
