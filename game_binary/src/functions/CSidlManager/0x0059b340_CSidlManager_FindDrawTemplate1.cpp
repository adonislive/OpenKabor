// CSidlManager::FindDrawTemplate(unsigned int) (0x0059b340) -- the window draw template by XML id
// (MMOBUGS EQClasses.h:3983 and Mac: FindDrawTemplate(unsigned int) const)
#pragma optimize("t", on)
#include "CSidlManager.h"

CXWndDrawTemplate* CSidlManager::FindDrawTemplate(unsigned int id) const   // 0x0059b340
{
    return (CXWndDrawTemplate*)FindObject((const ArrayClass<void*>*)&WindowDrawTemplates, WindowDrawTemplateNames, id);   // 0x0059b4a0
}
