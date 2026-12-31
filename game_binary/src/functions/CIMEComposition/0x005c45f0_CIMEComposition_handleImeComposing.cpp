#include "CEditWnd.h"
#include "CIMEComposition.h"
#include "CIMEManager.h"

// 0x005c45f0 CIMEComposition::handleImeComposing() (MMOBUGS EQClasses.h:2346; our earlier name: processIMEComposition): clears
// the composed range and puts the edit window's text back (revertToBackupText 0x005c4ae0); with the IME's composition property
// (CIMEManager::getImeProperties 0x005a8d40, bit 0x10000) it sets the IME state (CIMEManager::setInputState 0x005a8d10), reads the
// composition string (allocateImeCompositionString 0x005c44d0, GCS_COMPSTR 8) into a CXStr (0x00576030), applies the input
// language's rules (CIMEManager::getInputLanguage 0x005a8d30: 3 Korean, applyKoreanComposingRules 0x005c4950; 6 Japanese,
// applyJapaneseComposingRules 0x005c4700; 4 / 5 Chinese, applyChineseComposingRules 0x005c4830), inserts it (addInputString
// 0x005c4250) and highlights the composed range (addCompositionHighlights 0x005c49a0); returns 1 for an empty string, else 0


#include "CXStr.h"




#pragma optimize("t", on)

int CIMEComposition::handleImeComposing()   // 0x005c45f0
{
    int result = 0;
    SelEnd = -1;
    SelStart = -1;
    revertToBackupText(); // 0x005c4ae0
    if (Owner->getImeProperties() & 0x10000) {   // 0x005a8d40
        Owner->setInputState(1); // 0x005a8d10
        unsigned short* wideStr = allocateImeCompositionString(8);   // 0x005c44d0
        CXStr tempStr(wideStr);
        delete wideStr;
        if (!(tempStr == (unsigned char*)0)) {   // CXStr::operator== 0x00576cc0 (empty string)
            int st = Owner->getInputLanguage(); // 0x005a8d30
            if (st == 3) applyKoreanComposingRules(&tempStr);   // 0x005c4950
            else if (st == 6) applyJapaneseComposingRules(&tempStr); // 0x005c4700
            else if (st == 5 || st == 4) applyChineseComposingRules(&tempStr); // 0x005c4830
            addInputString(tempStr, 0);   // 0x005c4250
            addCompositionHighlights(); // 0x005c49a0
        } else {
            result = 1;
        }
    }
    return result;
}
#pragma optimize("s", on)
