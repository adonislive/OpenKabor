// CSidlManager::FindObject(const ArrayClass<void*>*, const CHashCXStrInt32&, unsigned int) (0x0059b4a0) -- the object named by
// the XML item ((class << 16) | item)
// (Mac: FindObject(const ArrayClass<void*>*, const CHashCXStrInt32&, unsigned int) const)
#pragma optimize("t", on)
#include "CSidlManager.h"

void* CSidlManager::FindObject(const ArrayClass<void*>* arr, const CHashCXStrInt32& hash, unsigned int id) const   // 0x0059b4a0
{
    if (id == 0)
        return 0;
    int low = id & 0xFFFF;
    int high = id >> 16;
    CXMLData* xmlData = ((CXMLParamManager*)&Params)->GetXMLData(high, low);   // 0x005a9720
    if (xmlData == 0)
        return 0;
    return FindObject(arr, hash, xmlData->ItemName);   // 0x0059b520
}
