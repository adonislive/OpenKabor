// CSidlManager::FindObject(const ArrayClass<void*>*, const CHashCXStrInt32&, CXStr) (0x0059b520) -- the object of that name
// (the hash gives its index)
// (PPC: FindObject(const ArrayClass<void*>*, const CHashCXStrInt32&, CXStr) const)
#include "CSidlManager.h"
#pragma optimize("t", on)

void* CSidlManager::FindObject(const ArrayClass<void*>* arr, const CHashCXStrInt32& hash, CXStr name) const   // 0x0059b520
{
    if (name.rep == 0)
        goto do_invalid;
    if (*(int*)(name.rep + 8) == 0) {
do_invalid:
        return 0;
    }
    int itemIndex = -1;
    if (hash.LookUp(name, itemIndex)) {                 // 0x005add60
        return (*arr)[itemIndex];
    }
    return 0;
}
