// CSidlManager::FindSliderDrawTemplate(unsigned int) (0x0059bbd0) -- the slider draw template by XML id
// (MMOBUGS EQClasses.h:3972 and Mac: FindSliderDrawTemplate(unsigned int) const)
#pragma optimize("t", on)
#include "CSidlManager.h"

CSliderDrawTemplate* CSidlManager::FindSliderDrawTemplate(unsigned int textureId) const   // 0x0059bbd0
{
    int low = textureId & 0xFFFF;
    int high = textureId >> 16;
    CXMLData* xmlData = ((CXMLParamManager*)&Params)->GetXMLData(high, low);   // 0x005a9720
    if (!xmlData)
        return 0;
    return FindSliderDrawTemplate(xmlData->ItemName);         // 0x0059bae0
}
