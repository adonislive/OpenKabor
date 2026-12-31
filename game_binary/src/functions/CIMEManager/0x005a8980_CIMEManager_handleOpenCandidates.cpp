#pragma optimize("t", on)


// 0x005a8980 CIMEManager::handleOpenCandidates (MMOBUGS; our earlier name: HandlePageUp): shows the IME candidate list (IMN_OPENCANDIDATE)
#include "CIMEManager.h"
#include "CIMECandidateList.h"
int CIMEManager::handleOpenCandidates()   // 0x005a8980
{
    if (imeIsOff()) // 0x005a8b70
        return 1;
    return listCtx->show(editCtx); // 0x005c3bf0
}
#pragma optimize("", on)
