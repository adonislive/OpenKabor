#include "CHashCXStrInt32.h"   // first, before the optimize pragma: its CKeyCXStrValueInt32 dtor copy takes the binary's /Os form (= ~CXStr 0x00402247, fold; CXStr checklist item 15)
// CHashCXStrInt32::Insert (0x005adde0) -- appends (key, value) to the key's bin (KeyToBin 0x005adcf0, Assure 0x005adfd0); returns true
// (Mac, MMOBUGS EQClasses.h:2273 bool Insert(const CXStr&, int))
#pragma optimize("t", on)

bool CHashCXStrInt32::Insert(const CXStr& key, int value)   // 0x005adde0
{
    unsigned int hash = KeyToBin(key);   // 0x005adcf0
    int shiftedIdx = (int)hash >> Bins.PageShift;
    ArrayClass2<CKeyCXStrValueInt32>** bkt;
    unsigned int mv = (bkt = Bins.Pages, Bins.PageMask);
    ArrayClass2<CKeyCXStrValueInt32>* sub = &bkt[shiftedIdx][mv & hash];
    CKeyCXStrValueInt32 localEntry;
    localEntry.Key = key;
    localEntry.Value = value;
    int count = sub->Count;
    if (count >= 0) {
        sub->Assure(count + 1);   // 0x005adfd0
        if (sub->Valid) {
            sub->Count = count + 1;
        }
        if (sub->Valid) {
            CKeyCXStrValueInt32* slot = &sub->Pages[count >> sub->PageShift][sub->PageMask & count];
            slot->Key = localEntry.Key;
            slot->Value = localEntry.Value;
        }
    }
    return 1;
}
