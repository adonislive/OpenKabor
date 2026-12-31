// CSidlManager::GetParsingErrorMsg (0x0059b1f0) -- the document's error text
// (MMOBUGS EQClasses.h:3980 and Mac: GetParsingErrorMsg() const)
#pragma optimize("t", on)
#include "CSidlManager.h"

CXStr CSidlManager::GetParsingErrorMsg() const   // 0x0059b1f0
{
    return Document.GetErrorMsg();   // 0x0058e300
}
