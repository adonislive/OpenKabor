// CSidlManager::AddDrawTemplateInOrder (0x0059b6b0) -- appends the window draw template and hashes its name to its index
// (MMOBUGS EQClasses.h:3994 and Mac: AddDrawTemplateInOrder(CXWndDrawTemplate*))
#pragma optimize("t", on)
#include "CSidlManager.h"
#include "CXWndDrawTemplate.h"
void CSidlManager::AddDrawTemplateInOrder(CXWndDrawTemplate* tmpl)   // 0x0059b6b0
{
    if (tmpl == 0)
        return;
    WindowDrawTemplates.Add(tmpl);   // ArrayClass's inline Add
    WindowDrawTemplateNames.Insert(tmpl->Name, WindowDrawTemplates.count - 1);   // 0x005adde0
}
