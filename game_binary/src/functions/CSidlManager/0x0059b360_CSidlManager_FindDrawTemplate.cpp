// CSidlManager::FindDrawTemplate(CXStr) (0x0059b360) -- the window draw template by name
// (MMOBUGS EQClasses.h:3982 and Mac: FindDrawTemplate(CXStr) const)
#include "CSidlManager.h"
#pragma optimize("t", on)

CXWndDrawTemplate* CSidlManager::FindDrawTemplate(CXStr name) const   // 0x0059b360
{
    return (CXWndDrawTemplate*)FindObject((const ArrayClass<void*>*)&WindowDrawTemplates, WindowDrawTemplateNames, name);   // 0x0059b520
}
