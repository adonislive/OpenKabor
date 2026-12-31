// ArrayClass2<CXMLDataClass>::GetElementRefIdx (0x005ab300) -- a reference to the class at the index (its page, then its place in
// the page)
// (the template's member: PPC GetElementRefIdx on ArrayClass2<STempTableRow>, ours 0x005898b0, and other instances; an explicit
// specialization)
#pragma optimize("t", on)
#include "CXMLDataClass.h"

template<> CXMLDataClass& ArrayClass2<CXMLDataClass>::GetElementRefIdx(int index) const   // 0x005ab300
{
    return Pages[index >> PageShift][index & PageMask];
}
// Link-steering items, NOT recovered source: eqgame's run after this main holds
// ??_ECXMLDataPtr. Never called (/OPT:REF drops them); new[] / delete[] of the virtual class make this object emit the ??_E here, at the default inline depth (eqgame's ??_E inlines ~CXMLDataPtr).
CXMLDataPtr* tu_context_005ab300_1(int n) { return new CXMLDataPtr[n]; }   // Link-steering item, NOT recovered source
void tu_context_005ab300_2(CXMLDataPtr* p) { delete[] p; }                 // Link-steering item, NOT recovered source
