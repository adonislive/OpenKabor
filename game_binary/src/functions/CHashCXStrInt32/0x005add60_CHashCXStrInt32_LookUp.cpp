#include "CXStr.h"
// CHashCXStrInt32::LookUp (0x005add60) -- finds the key in its bin (KeyToBin 0x005adcf0); true with its value in value, else false
// (Mac, MMOBUGS EQClasses.h:2274 bool LookUp(const CXStr&, int&) const)
// Source shape: the page table read before the mask in one statement, (bkt = Bins.Pages, Bins.PageMask), as Insert 0x005adde0 has it
#pragma optimize("t", on)
#include "CHashCXStrInt32.h"
bool CHashCXStrInt32::LookUp(const CXStr& key, int& value) const   // 0x005add60
{
    unsigned int hash = KeyToBin(key);   // 0x005adcf0
    int shiftedIdx = (int)hash >> Bins.PageShift;
    ArrayClass2<CKeyCXStrValueInt32>** bkt;
    unsigned int mv = (bkt = Bins.Pages, Bins.PageMask);
    ArrayClass2<CKeyCXStrValueInt32>* sub = &bkt[shiftedIdx][mv & hash];
    int entryIndex = 0;
    int n = bkt[shiftedIdx][mv & hash].Count;
    while (entryIndex < n) {
        CKeyCXStrValueInt32* entry = &sub->Pages[entryIndex >> sub->PageShift][sub->PageMask & entryIndex];
        if (entry->Key == key) { value = entry->Value; return 1; } // 0x00576a70
        entryIndex++;
        n = sub->Count;
    }
    return 0;
}
