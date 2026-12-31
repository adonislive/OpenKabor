#include "CIMEComposition.h"

// 0x005c49d0 CIMEComposition::handleImeResult() (MMOBUGS EQClasses.h:2347; our earlier name: commitIMEComposition): reads the
// result string (allocateImeCompositionString 0x005c44d0, GCS_RESULTSTR 0x800) into a CXStr (0x00576030), deletes the buffer
// (::operator delete 0x005c63b3), puts the edit window's text back (revertToBackupText 0x005c4ae0) and inserts the string
// (addInputString 0x005c4250, flag 1); returns 0


#include "CXStr.h"



#pragma optimize("t", on)

int CIMEComposition::handleImeResult()   // 0x005c49d0
{
    unsigned short* wideStr = allocateImeCompositionString(0x800);   // 0x005c44d0
    CXStr tempStr(wideStr);
    delete wideStr;
    revertToBackupText(); // 0x005c4ae0
    addInputString(tempStr, 1);   // 0x005c4250
    return 0;
}
