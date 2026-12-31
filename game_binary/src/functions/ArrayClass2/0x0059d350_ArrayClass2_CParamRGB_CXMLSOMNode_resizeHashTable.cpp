
#include "ArrayClass2.h"   // ArrayClass2<CParamRGB>::Assure 0x0059d3e0
// 0x0059d350 ArrayClass2<CParamRGB>::CXMLSOMNode_resizeHashTable (our earlier name: ItemContainer_ItemContainer_setSize): Assure(size) 0x0059d3e0
#pragma optimize("t", on)
class CParamRGB;
// 0x0059d350: ArrayClass2's set-size member, the name chosen for 0x00591cb0 (ArrayClass2.h; not attested)
template<> void ArrayClass2<CParamRGB>::CXMLSOMNode_resizeHashTable(int size)   // 0x0059d350
{
    Assure(size); // 0x0059d3e0
    if (Pages)
        Count = size;
}
// Link-steering item, NOT recovered source: this object emits the keeper copy ??1HashCXStrElement<CXMLDataPtr, 16384> (0x0059d370) right after its main
#include "CXMLDataManager.h"
#pragma inline_depth(0)
void tu_context_0059d350_1(HashCXStrElement<CXMLDataPtr, 16384>* p) { p->HashCXStrElement<CXMLDataPtr, 16384>::~HashCXStrElement(); }   // Link-steering item, NOT recovered source
#pragma inline_depth()
#pragma optimize("", on)
