#include "CXMLSOMCursor.h"
#include "ArrayClass2.h"
// 0x005b2ef0 Wrapper_5b::copyHashTable (this file's stand-in; no source names it): the out-of-line copy of the XML cursor-stack guards'
// dtor, shared by the CParam ReadFromXMLSOM / WriteToXMLSOM functions' guards (name_va.txt gives 42 guard dtors at this address):
// copies the saved cursors back into the document's CursorStack (ArrayClass2<CXMLSOMCursor>::operator= 0x00592040's body, with the
// cursor and node assigns inline); source = the saved cursors, doc = the document

#pragma optimize("t", on)

// Left on purpose: Wrapper_5b is one of this function's local copies of the XML cursor-stack guard (CXMLSOMCursorSave's job: the
// document's cursor stack saved, then copied back at scope end); each guard here expands its own ctor / dtor body inline,
// with its own dead-read knob, which no single class gives (CXMLSOMCursorSave.h declares only the out-of-line dtor 0x0058c480).
class CXMLSOMDocumentBase;
struct Wrapper_5b {
    ArrayClass2<CXMLSOMCursor>* source;   // +0x00
    CXMLSOMDocumentBase* doc;   // +0x04 the document (its cursor stack is copied back)
    void copyHashTable();   // 0x005b2ef0
};

#include "CXMLSOMDocumentBase.h"   // the document (its CursorStack)
#include "CXMLSOMNode.h"   // the node: its count, dtor 0x004023da and operator delete 0x00591c40
inline void Wrapper_5b::copyHashTable()   // 0x005b2ef0: the body inline, so its out-of-line copy is pick-any and folds with the
{                                         // guards' dtors (one copy); emitted through tu_context_005b2ef0 below
    ArrayClass2<CXMLSOMCursor>* sourceHashTable = source;
    ArrayClass2<CXMLSOMCursor>* destHashTable = &doc->CursorStack;
    if (destHashTable != sourceHashTable) {
        int zero = 0;
        destHashTable->Assure(zero);   // 0x00592130
        if (destHashTable->Pages != (CXMLSOMCursor**)zero) {
            destHashTable->Count = zero;
        }
        int srcSize = sourceHashTable->Count;
        if (srcSize != zero) {
            destHashTable->Assure(srcSize);   // 0x00592130
            if (destHashTable->Valid && sourceHashTable->Count > zero) {
                int bucketIndex = zero;
                do {
                    CXMLSOMCursor* sourceElement = &sourceHashTable->Pages[bucketIndex >> sourceHashTable->PageShift][sourceHashTable->PageMask & bucketIndex];
                    CXMLSOMCursor* destElement = &destHashTable->Pages[bucketIndex >> destHashTable->PageShift][destHashTable->PageMask & bucketIndex];
                    if (destElement != sourceElement) {
                        sourceElement->Node.Assure();   // 0x0058b250
                        CXMLSOMNode* currentObjPtr = destElement->Node.Node;
                        if (currentObjPtr != sourceElement->Node.Node) {
                            if (currentObjPtr != (CXMLSOMNode*)zero) {
                                currentObjPtr->RefCount = currentObjPtr->RefCount - 1;
                                CXMLSOMNode* objToCleanup = destElement->Node.Node;
                                if (objToCleanup->RefCount <= zero && objToCleanup != (CXMLSOMNode*)zero) {
                                    objToCleanup->CXMLSOMNode::~CXMLSOMNode();   // 0x004023da
                                    CXMLSOMNode::operator delete((void*)objToCleanup);   // 0x00591c40
                                }
                            }
                            CXMLSOMNode* newObjPtr = sourceElement->Node.Node;
                            destElement->Node.Node = newObjPtr;
                            if (newObjPtr != (CXMLSOMNode*)zero) {
                                newObjPtr->RefCount++;
                            }
                        }
                    }
                    destElement->ChildIdx = sourceElement->ChildIdx;
                    bucketIndex++;
                } while (bucketIndex < sourceHashTable->Count);
            }
            destHashTable->Count = sourceHashTable->Count;
        }
    }
}
#pragma inline_depth(0)
void tu_context_005b2ef0(Wrapper_5b* w) { w->copyHashTable(); }   // 0x005b2ef0: emits the inline body out of line (the link's /OPT:REF drops this helper)
#pragma inline_depth()
