
// 0x005a89d0 CIMEManager::handleCloseCandidates (MMOBUGS; our earlier name: handleRightArrow): hides the candidate list (IMN_CLOSECANDIDATE)
#pragma optimize("t", on)


#include "CIMEManager.h"
#include "CIMECandidateList.h"
int CIMEManager::handleCloseCandidates()   // 0x005a89d0
{
    if (imeIsOff()) // 0x005a8b70
        return 1;
    listCtx->hideIMECompositionWindow(); // 0x005c3d80
    return 0;
}
