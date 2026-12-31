// CSidlManager::FindButtonDrawTemplate(unsigned int) (0x0059ba50) -- the button draw template named by the XML item
// (MMOBUGS EQClasses.h:3964 and Mac: FindButtonDrawTemplate(unsigned int) const)
#pragma optimize("t", on)
#include "CSidlManager.h"
#include "CButtonDrawTemplate.h"   // Name

CButtonDrawTemplate* CSidlManager::FindButtonDrawTemplate(unsigned int templateId) const   // 0x0059ba50
{
    CXMLData* xmlData = ((CXMLParamManager*)&Params)->GetXMLData(templateId >> 16, templateId & 0xFFFF);   // 0x005a9720
    if (!xmlData) return 0;
    int i = 0;
    while (i < ButtonDrawTemplates.count) {
        CXStr* key = &xmlData->ItemName;
        CButtonDrawTemplate** entry = &ButtonDrawTemplates[i];
        if ((*entry)->Name.operator==(*key)) {   // 0x00576a70
            return ButtonDrawTemplates[i];
        }
        i++;
    }
    return 0;
}
