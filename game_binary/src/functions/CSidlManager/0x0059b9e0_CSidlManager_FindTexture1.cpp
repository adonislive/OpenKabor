// CSidlManager::FindTexture(unsigned int) (0x0059b9e0) -- the texture by XML id
// (MMOBUGS EQClasses.h:3992 FindTexture(unsigned __int32) const)
#pragma optimize("t", on)
#include "CSidlManager.h"

CUITextureInfo* CSidlManager::FindTexture(unsigned int xmlId) const   // 0x0059b9e0
{
    int low = xmlId & 0xFFFF;
    int high = xmlId >> 16;
    CXMLData* xmlData = ((CXMLParamManager*)&Params)->GetXMLData(high, low);   // 0x005a9720
    if (!xmlData)
        return 0;
    return FindTexture(xmlData->ItemName);                  // 0x0059b8e0
}
