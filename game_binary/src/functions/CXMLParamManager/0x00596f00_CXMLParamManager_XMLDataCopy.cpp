// CXMLParamManager::XMLDataCopy (0x00596f00) -- copies a CParam* of the same type
// (MMOBUGS EQClasses.h:4828 and Mac: bool XMLDataCopy(CXMLData*, CXMLData*)); the copy is XMLParamCopy 0x005b0160 (its definer's
// name: bool XMLParamCopy(CParam*, CParam*))
#pragma optimize("t", on)
#include "CXMLParamManager.h"
class CParam;
bool XMLParamCopy(CParam* dest, CParam* src);   // 0x005b0160 (definer's declaration)

bool CXMLParamManager::XMLDataCopy(CXMLData* dst, CXMLData* src)   // 0x00596f00
{
    return XMLParamCopy((CParam*)dst, (CParam*)src);   // 0x005b0160
}
// Link-steering item, NOT recovered source: an identical-code twin of
// ??_GCXMLParamManager (0x00596f20) under its own name, emitted here right after XMLDataCopy. The CSidlManager ctor file
// (0x00596850) emits ??_GCXMLParamManager too and loads first, so it keeps that name; with this twin kept alive (link.py's
// STEERING_KEEP), link 8447's identical-code fold can keep THIS copy (eqgame's place) instead.
struct tu_context_00596f00 {
    void* twin(unsigned int flags)   // = ??_GCXMLParamManager's body
    {
        ((CXMLParamManager*)this)->CXMLParamManager::~CXMLParamManager();
        if (flags & 1)
            ::operator delete(this);
        return this;
    }
};
#pragma inline_depth(0)
void tu_context_00596f00_1(tu_context_00596f00* p) { p->twin(1); }
#pragma inline_depth()
