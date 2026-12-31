
// 0x005c41a0 CIMEComposition::addInputChar(unsigned short) (MMOBUGS EQClasses.h:2335, Mac addInputChar(wchar_t); our earlier name:
// handleSingleCharacterInput): adds one character (addInputString 0x005c41e0 with a two-character wide buffer and 1), then saves the
// edit window's caret and text (backupCurrentText 0x005c4a60); returns addInputString's result



#pragma optimize("t", on)
#include "CIMEComposition.h"
int CIMEComposition::addInputChar(unsigned short charCode)   // 0x005c41a0
{
    unsigned short buf[2];
    buf[0] = charCode;
    buf[1] = 0;
    int result = addInputString(buf, 1); // 0x005c41e0
    backupCurrentText(); // 0x005c4a60
    return result;
}
#pragma optimize("", on)
