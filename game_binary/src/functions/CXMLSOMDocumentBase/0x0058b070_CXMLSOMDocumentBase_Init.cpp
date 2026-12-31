#include "CXStr.h"
// 0x0058b070 CXMLSOMDocumentBase::Init (Mac, MMOBUGS Init()): empties the document: the cursor stack, the root node's type, name,
// attributes and children, the schema's two arrays, and sets the two default strings (Unknown88 "Param", Unknown8C "CParam")
// Source shape: ArrayClass2<T>::Reset is written inline here (ArrayView_b070) with two reads that do nothing; with them the last two
// arrays' page deletes are calls of the vector deleting destructors 0x00592370 / 0x005923d0, as eqgame (measured: without
// them 22 bytes more, with 4 or 6 47 bytes fewer); the pages are freed by delete[] on the real element types

#include "CXMLSOMDocumentBase.h"
#include "CXMLSOMAttribute.h"
#include "CXMLSOMNode.h"
#include "CXMLSOMCursor.h"
extern "C" char strings_Param[];   // 0x0062acac
// the original had these three dtors inline (pick any); this file emits their out-of-line
// copies -- the binary's 0x004023da / 0x004023b4 / 0x0040218e -- each calling the next one out of line as there
inline CXMLSOMNode::~CXMLSOMNode()   // 0x004023da
{
}
#pragma inline_depth(0)
inline CXMLSOMNodePtr::~CXMLSOMNodePtr()   // 0x004023b4
{
    if (this->Node != 0) {
        this->Node->RefCount--;
        CXMLSOMNode* p = this->Node;
        if (p->RefCount <= 0 && p != 0) {
            p->CXMLSOMNode::~CXMLSOMNode(); // 0x004023da
            CXMLSOMNode::operator delete(p); // 0x00591c40
        }
    }
}
inline CXMLSOMCursor::~CXMLSOMCursor()   // 0x0040218e
{
}
#pragma inline_depth()

// Left on purpose (measured): ArrayView_b070 is ArrayClass2<T>'s fields with its Reset written out with the two dead reads (see
// the note at the top); with ArrayClass2.h's Reset in the five calls Init compiles to 496 bytes instead of 480, its out-of-line copies changed.
template <class T> struct ArrayView_b070 {   // ArrayClass2<T>'s fields; its Reset inline here as in the original (the shared
    int   PageSize;                             // ArrayClass2.h declares it out of line for these element types)
    int   PageMask;
    int   PageShift;
    T**   Pages;
    int   Count;
    int   PageCount;
    bool  Valid;
    void Reset()    // for the other element types; CXMLSOMSimpleType / CXMLSOMElementType: the explicit specializations below
    {
        int d1 = PageCount, d2 = PageCount;
        for (int i = 0; i < PageCount; i++) {
            T* page = Pages[i];
            delete[] page;
        }
        delete[] Pages;
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};
#pragma optimize("t", on)
// (kept-copy check): Reset as explicit specializations -- ordinary functions, compiled under the "t" above
// instead of the template body, which VC6 instantiated at the end of the file (default state): the vector deleting dtors
// ??_ECXMLSOMSimpleType / ??_ECXMLSOMElementType these page deletes emit then take the binary's forms (0x00592370 /
// 0x005923d0, as the producers 0x00592920 / 0x00592b00), and the end of the file keeps ArrayClass2.h's copies as they were.
template<> inline void ArrayView_b070<CXMLSOMSimpleType>::Reset()
{
    int d1 = PageCount, d2 = PageCount;
    for (int i = 0; i < PageCount; i++) {
        CXMLSOMSimpleType* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
template<> inline void ArrayView_b070<CXMLSOMElementType>::Reset()
{
    int d1 = PageCount, d2 = PageCount;
    for (int i = 0; i < PageCount; i++) {
        CXMLSOMElementType* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}
void CXMLSOMDocumentBase::Init()   // 0x0058b070
{
    CXMLSOMDocumentBase* const self_ = this;
    self_->Unknown78 = 0;
    ((ArrayView_b070<CXMLSOMCursor>*)&CursorStack)->Reset();   // the cursor stack
    self_->Root.Assure();   // 0x0058b250
    self_->Root.Node->NodeType = 0;   // the root's type
    self_->Root.Assure();   // 0x0058b250
    {
        CXMLSOMNode* c = self_->Root.Node;   // the root's name
        if (c->Name.rep) {
            c->Name.FreeRep(c->Name.rep); // 0x00575dc0
        }
        c->Name.rep = 0;
    }
    self_->Root.Assure();   // 0x0058b250
    ((ArrayView_b070<CXMLSOMAttribute>*)&self_->Root.Node->Attributes)->Reset();   // the root's attributes
    self_->Root.Assure();   // 0x0058b250
    ((ArrayView_b070<CXMLSOMNodePtr>*)&self_->Root.Node->Children)->Reset();   // the root's children
    ((ArrayView_b070<CXMLSOMSimpleType>*)&Schema.SimpleTypes)->Reset();   // the schema's simple types
    ((ArrayView_b070<CXMLSOMElementType>*)&Schema.ElementTypes)->Reset();   // the schema's element types
    self_->Unknown8C.operator=(strings_Param + 8); // 0x00576190; 0x0062acb4
    self_->Unknown88.operator=(strings_Param); // 0x00576190; 0x0062acac
}
#pragma optimize("", on)
