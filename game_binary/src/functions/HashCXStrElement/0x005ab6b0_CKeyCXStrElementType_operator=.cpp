// HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType::operator= (0x005ab6b0) -- assigns the key (CXStr::operator= 0x00576140),
// then the value (CXMLDataPtr::operator= 0x005aa090, inline here as in the original)
// (the hash entry's copy assignment; Mac and PPC name the entry class, no hint names its operator=)
#pragma optimize("t", on)
#include "CXMLDataManager.h"

template<> HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType& HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType::operator=(const HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType& src)   // 0x005ab6b0
{
    Key = src.Key;
    const CXMLDataPtr* srcSub = &src.Value;
    CXMLDataPtr* dst = &Value;
    if (dst != srcSub) {
        if (dst->Data) {
            dst->Data->RefCount--;
            CXMLData* p = dst->Data;
            if (p->RefCount == 0) {
                delete p;
                dst->Data = 0;
            }
        }
        dst->IsLeaf = srcSub->IsLeaf;
        dst->Data = srcSub->Data;
        if (dst->Data) dst->Data->RefCount++;
    }
    return *this;
}
