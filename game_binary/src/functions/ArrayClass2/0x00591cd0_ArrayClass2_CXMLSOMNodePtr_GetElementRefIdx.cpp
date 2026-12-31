// 0x00591cd0 ArrayClass2<CXMLSOMNodePtr>::GetElementRefIdx -- the element at an index (page index >> shift, slot index & mask)
#pragma optimize("t", on)
#include "CXMLSOMNodePtr.h"
#include "ArrayClass2.h"

template<> CXMLSOMNodePtr& ArrayClass2<CXMLSOMNodePtr>::GetElementRefIdx(int index) const   // 0x00591cd0
{
    return Pages[index >> PageShift][PageMask & index];
}

// The same code for the other 4-byte element types, which the linker folds onto 0x00591cd0 (identical COMDATs):
// GetValue(CXStr, ArrayClass2<CXStr>&) 0x0058cec0 and the schema's GetElementTypeList 0x00591270 call them there.
template<> CXStr& ArrayClass2<CXStr>::GetElementRefIdx(int index) const   // 0x00591cd0, folded
{
    return Pages[index >> PageShift][PageMask & index];
}

template<> int& ArrayClass2<int>::GetElementRefIdx(int index) const   // 0x00591cd0, folded
{
    return Pages[index >> PageShift][PageMask & index];
}

// the same element accessor under the CListWnd ctor 0x00578a60's name (HashTable::getValueByIndex, int*) -- fold line
// Left on purpose (measured): HashTable is ArrayClass2<CXMLSOMNodePtr> (the array) in this file's own form; as ArrayClass2<CXMLSOMNodePtr> (its header's fields at
// the same offsets) the file does not compile (C2039: 'getValueByIndex' : is not a member of 'ArrayClass2<class CXMLSOMNodePtr>').
// It also carries inline member bodies that this function's code expands.
struct HashTable {
    int PageSize;
    unsigned int PageMask;
    int PageShift;
    int** Pages;
    int* getValueByIndex(int index);
};
int* HashTable::getValueByIndex(int index)
{
    return &Pages[index >> PageShift][PageMask & index];
}
// Link-steering item, NOT recovered source: eqgame's
// run after this file's function holds ~ArrayClass2<CXMLSOMAttributeType> and ~ArrayClass2<CXMLSOMElement> (ArrayClass2.h, Reset
// inline). The helpers are never called (/OPT:REF drops them); at inline_depth(0) the explicit dtor stays a call. The template
// members are instantiated at the END of the file, under the pragma state there, so the file now ends in "t" (measured: ending in
// the default state gives the /Os copies, a jmp to an out-of-line Reset).
#pragma optimize("", on)
#pragma optimize("t", on)
#include "CXMLSOMAttributeType.h"
#include "CXMLSOMElement.h"
#pragma inline_depth(0)
void tu_context_00591cd0_1(ArrayClass2<CXMLSOMAttributeType>* p) { p->ArrayClass2<CXMLSOMAttributeType>::~ArrayClass2(); }   // Link-steering item, NOT recovered source
void tu_context_00591cd0_2(ArrayClass2<CXMLSOMElement>* p) { p->ArrayClass2<CXMLSOMElement>::~ArrayClass2(); }               // Link-steering item, NOT recovered source
#pragma inline_depth()
