// 0x0054498e CEverQuest_DoLoadScreen
#pragma optimize("y", off)
#include "CEverQuest.h"
#include "EQ_LoadingS.h"
#include "CDisplay.h"
void CEverQuest::DoLoadScreen(short param)   // 0x0054498e
{
    int zero = 0;
    EQ_LoadingS* pOld = g_pLoadingS;
    if (pOld != (EQ_LoadingS*)zero) {
        delete pOld;
        g_pLoadingS = (EQ_LoadingS*)zero;
    }
    EQ_LoadingS* pNew = new EQ_LoadingS();
    g_pLoadingS = pNew;
    pNew->Unknown084 = zero;
    EQ_LoadingS* pLS = g_pLoadingS;
    pLS->Unknown080 = zero;
    (g_pLoadingS)->Activate();
    int i = 2;
    do {
        (g_pLoadingS)->draw();
        g_pDisplay->DDrawUpdateDisplay(); // 0x004ac9ed
        (g_pLoadingS)->draw();
        g_pDisplay->DDrawUpdateDisplay(); // 0x004ac9ed
    } while (--i);
    if (param != (short)zero) {
        EQ_LoadingS* pCur = g_pLoadingS;
        if (pCur != (EQ_LoadingS*)zero) {
            pCur->Deactivate();
            pCur = g_pLoadingS;
            if (pCur != (EQ_LoadingS*)zero) {
                delete pCur;
            }
            g_pLoadingS = (EQ_LoadingS*)zero;
        }
    }
}
