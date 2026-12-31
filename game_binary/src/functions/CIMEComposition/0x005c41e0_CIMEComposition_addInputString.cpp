#include "CIMEComposition.h"

// 0x005c41e0 CIMEComposition::addInputString(unsigned short*, int) (MMOBUGS EQClasses.h:2337; our earlier name:
// ReplaceSelectionWithCharacter): the wide string as a CXStr (CXStr::CXStr(const unsigned short*) 0x00576030), then addInputString
// 0x005c4250 with it and the flag; returns its result


#include "CXStr.h"



#pragma optimize("t", on)

int CIMEComposition::addInputString(unsigned short* characterPtr, int selectionOptions)   // 0x005c41e0
{
    CXStr tempStr(characterPtr);
    return addInputString(tempStr, selectionOptions);   // 0x005c4250
}
