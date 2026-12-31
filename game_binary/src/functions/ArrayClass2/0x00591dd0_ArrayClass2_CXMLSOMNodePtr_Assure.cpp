// 0x00591dd0 ArrayClass2<CXMLSOMNodePtr>::Assure -- grows the page table / pages to hold n elements
// Source shape: the for loop with its increment in the clause, as ArrayClass2<CXMLDataPtr>::Assure 0x005aac10 has it


#pragma optimize("t", on)

// Element destructor = 0x004023b4 (ref-count release that runs the target's destructor 0x004023da), INLINE: each
// `delete[] bucket` inlines the vector-deleting destructor and the target's 4 member states come along (the original's
// unwind entries 1-4 have no action). Copies of the definers 0x004023b4 / 0x004023da, as in 0x0058c480.
#include "CXStr.h"



#include "CXMLSOMNodePtr.h"
#include "ArrayClass2.h"
#include "CXMLSOMNode.h"
// the original's two dtors inline here (pick any), as 0x0058b070 Init defines them, so the
// delete[] path brings the node's member states into this FuncInfo (out-of-line copies: compiler_generated.txt)
inline CXMLSOMNode::~CXMLSOMNode()   // 0x004023da
{
}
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

template<> void ArrayClass2<CXMLSOMNodePtr>::Assure(int newCapacity_)   // 0x00591dd0
{
    int newCapacity = newCapacity_;
    if (this->Valid == 0) return;
    if (newCapacity <= 0) return;

    int requiredBuckets = ((newCapacity - 1) >> this->PageShift) + 1;

    if (requiredBuckets > this->PageCount) {
        CXMLSOMNodePtr** newBuffer = (CXMLSOMNodePtr**)::operator new(requiredBuckets * 4);  // 0x005c675d
        if (newBuffer == 0) {
            this->Valid = 0;
        } else {
            int copyIndex = 0;
            if (this->PageCount > 0) {
                do {
                    copyIndex++;
                    newBuffer[copyIndex - 1] = this->Pages[copyIndex - 1];
                } while (copyIndex < this->PageCount);
            }

            int curCount = this->PageCount;
            if (curCount < requiredBuckets) {
                CXMLSOMNodePtr** slot = newBuffer + curCount;
                for (; curCount < requiredBuckets; curCount++, slot++) {
                    CXMLSOMNodePtr* newBucket = new CXMLSOMNodePtr[this->PageSize];
                    *slot = newBucket;
                    if (newBucket == 0) {
                        this->Valid = 0;
                        break;
                    }
                }
            }

            if (this->Valid != 0) {
                ::operator delete(this->Pages);  // 0x005c63b3
                this->Pages = newBuffer;
                this->PageCount = requiredBuckets;
            }
        }
    }

    if (this->Valid != 0) return;

    int i = 0;
    if (this->PageCount > 0) {
        do {
            CXMLSOMNodePtr* bucket = this->Pages[i];
            if (bucket != 0) {
                delete[] bucket;
            }
            i++;
        } while (i < this->PageCount);
    }
    ::operator delete(this->Pages);  // 0x005c63b3
    this->Pages = 0;
    this->PageCount = 0;
    this->Count = 0;
}
// Link-steering item, NOT recovered source: eqgame's
// run after Assure holds ~ArrayClass2<CXMLSOMSimpleType> and ArrayClass2<CXMLSOMElementType>::Reset (ArrayClass2.h). The helpers
// are never called (/OPT:REF drops them); at inline_depth(0) the calls stay calls; the template members are instantiated at the
// end of the file under the state there ("t", as the whole file).
#include "CXMLSOMSimpleType.h"
#include "CXMLSOMElementType.h"
#pragma inline_depth(0)
void tu_context_00591dd0_1(ArrayClass2<CXMLSOMSimpleType>* p) { p->ArrayClass2<CXMLSOMSimpleType>::~ArrayClass2(); }   // Link-steering item, NOT recovered source
void tu_context_00591dd0_2(ArrayClass2<CXMLSOMElementType>* p) { p->Reset(); }                                       // Link-steering item, NOT recovered source
#pragma inline_depth()
