// 0x0058b250 CXMLSOMNodePtr::Assure (Mac, MMOBUGS Assure() const, protected): when the pointer holds no node, makes one
// (CXMLSOMNode::operator new 0x00591b00, the node's constructor written out inline) with RefCount 1

#include "CXMLSOMNode.h"

inline void* operator new(unsigned int, void* p) { return p; }

#pragma optimize("t", on)

// Left on purpose (measured): ZeroField is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) this function's code changes.
// It also carries inline member bodies that this function's code expands.
struct ZeroField {
    int rep;
    ZeroField() : rep(0) {}
};

// Left on purpose (measured): HT_Small is ArrayClass2's ctor written out for the node's two arrays (CXMLSOMNode::Attributes / Children),
// which this function builds inline; as ArrayClass2.h's ArrayClass2<CXMLSOMAttribute> / <CXMLSOMNodePtr> members Assure is 64 bytes plus a
// 128-byte out-of-line constructor instead of the 160-byte inline form.
template <class T> struct HT_Small {   // T: the element (CXMLSOMAttribute for Attributes, CXMLSOMNodePtr for Children)
    int PageSize;
    int PageMask;
    int PageShift;
    T** Pages;
    int Count;
    int PageCount;
    char Valid;
    HT_Small() {
        PageSize = 1;
        PageShift = 0;
        do {
            PageSize <<= 1;
            PageShift++;
        } while (PageSize < 0x20);
        PageMask = PageSize - 1;
        Pages = 0;
        Count = 0;
        PageCount = 0;
        Valid = 1;
    }
};

// Left on purpose (measured): CollectionObject is CXMLSOMNode with its ctor written out inline, as this function
// builds the node; ::new CXMLSOMNode calls the out-of-line ctor 0x0058b490 instead (64 bytes, not the original 160).
// It also carries inline member bodies that this function's code expands.
struct CollectionObject {
    int NodeType;                          // +0x00
    ZeroField Name;                        // +0x04
    ZeroField Value;                       // +0x08
    HT_Small<CXMLSOMAttribute> Attributes; // +0x0C
    HT_Small<CXMLSOMNodePtr> Children;     // +0x28
    ZeroField SourceFile;                  // +0x44
    int SourceLine;                        // +0x48
    int RefCount;                          // +0x4C
    CollectionObject() {
        RefCount = 1;
        NodeType = 0;
        SourceLine = -1;
    }
};


void CXMLSOMNodePtr::Assure() const   // 0x0058b250
{
    CXMLSOMNodePtr* self = (CXMLSOMNodePtr*)this;
    if (self->Node == 0) {
        CollectionObject* obj = (CollectionObject*)CXMLSOMNode::operator new(0x50); // 0x00591b00
        if (obj != 0) {
            new (obj) CollectionObject();
        } else {
            obj = 0;
        }
        self->Node = (CXMLSOMNode*)obj;
        obj->RefCount = 1;
    }
}

#pragma optimize("", on)
