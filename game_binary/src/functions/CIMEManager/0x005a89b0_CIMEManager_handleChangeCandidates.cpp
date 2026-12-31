
// 0x005a89b0 CIMEManager::handleChangeCandidates (MMOBUGS; our earlier name: HandleLeftArrow): updates the candidate list's selection (IMN_CHANGECANDIDATE)
#pragma optimize("t", on)


#include "CIMEManager.h"
#include "CIMECandidateList.h"
int CIMEManager::handleChangeCandidates()   // 0x005a89b0
{
    if (imeIsOff()) // 0x005a8b70
        return 1;
    return listCtx->UpdateListWindowSelection(); // 0x005c3d30
}
