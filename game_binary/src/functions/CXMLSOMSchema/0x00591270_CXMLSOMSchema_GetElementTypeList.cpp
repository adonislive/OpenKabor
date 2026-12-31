// CXMLSOMSchema::GetElementTypeList (0x00591270) -- the element type and its super types' indices
#include "ArrayClass2.h"   // ArrayClass2<int>::Assure 0x005706f0
#include "Interlocked.h"

#include "CXMLSOMSchema.h"

#pragma optimize("t", on)
bool CXMLSOMSchema::GetElementTypeList(CXStr elementName, ArrayClass2<int>& list)   // 0x00591270
{
    ArrayClass2<int>* hashTable = &list;
    CXStr currentElementName = elementName;

    int itemIndex = GetElementTypeIdx(currentElementName);   // 0x005911a0
    while (itemIndex >= 0) {
        int sz = hashTable->Count;
        if (sz >= 0) {
            hashTable->Assure(sz + 1);
            if (hashTable->Valid) {
                hashTable->Count = sz + 1;
            }
            if (hashTable->Valid) {
                hashTable->GetElementRefIdx(sz) = itemIndex;   // 0x00591cd0 (folded with <CXMLSOMNodePtr>'s)
            }
        }

        CXMLSOMElementType* v = &ElementTypes.Pages[itemIndex >> ElementTypes.PageShift][itemIndex & ElementTypes.PageMask];
        currentElementName.operator=(v->SuperType); // 0x00576140

        itemIndex = GetElementTypeIdx(currentElementName);   // 0x005911a0
    }

    return hashTable->Count > 0;
}
#pragma optimize("", on)
