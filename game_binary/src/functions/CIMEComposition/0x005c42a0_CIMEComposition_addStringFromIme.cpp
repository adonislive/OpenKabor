#include "CEditWnd.h"
#include "CIMEManager.h"

// 0x005c42a0 CIMEComposition::addStringFromIme(long) (MMOBUGS EQClasses.h:2338, Mac; our earlier name: handleIMEInput): takes the
// composition flags: saves the edit window's text first unless composing (backupCurrentText 0x005c4a60); the result string (0x800,
// GCS_RESULTSTR) ends composing and is inserted (handleImeResult 0x005c49d0, then backupCurrentText); a composition string (8,
// GCS_COMPSTR) starts composing (handleImeComposing 0x005c45f0); no flags, or a composition that fails, puts the text back
// (revertToBackupText 0x005c4ae0) and for Korean input (CIMEManager::getInputLanguage 0x005a8d30 = 3) resets the IME state
// (CIMEManager::setInputState 0x005a8d10); returns 0



#pragma optimize("t", on)
#include "CIMEComposition.h"
int CIMEComposition::addStringFromIme(long flags)   // 0x005c42a0
{
    if (!Composing) {
        backupCurrentText(); // 0x005c4a60
    }
    if (flags & 0x800) {
        Composing = 0;
        handleImeResult(); // 0x005c49d0
        backupCurrentText(); // 0x005c4a60
    } else if (flags & 0x8) {
        Composing = 1;
        if (handleImeComposing() != 0) goto reset; // 0x005c45f0
    }
    if (flags != 0) return 0;
reset:
    Composing = 0;
    revertToBackupText(); // 0x005c4ae0
    if (Owner->getInputLanguage() == 3) { // 0x005a8d30
        Owner->setInputState(0); // 0x005a8d10
    }
    return 0;
}
#pragma optimize("", on)
