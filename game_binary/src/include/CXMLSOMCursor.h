// CXMLSOMCursor.h -- shared class header.
// A position in an XML document: the node and one int (8 bytes: the ArrayClass2<CXMLSOMCursor> pages hold 8-byte
// elements; operator= 0x00592430 is CXMLSOMNodePtr::operator= plus a copy of +4). Members from MMOBUGS (EQClasses.h).
// The CParam classes keep one ArrayClass2<CXMLSOMCursor> each (Mac: their dtors reset it).
#ifndef CXMLSOMCURSOR_H
#define CXMLSOMCURSOR_H

#include "CXMLSOMNodePtr.h"

class CXMLSOMCursor {
public:
    ~CXMLSOMCursor();                                           // 0x0040218e (jmp ~CXMLSOMNodePtr)
    CXMLSOMCursor& operator=(const CXMLSOMCursor& other);       // 0x00592430

    CXMLSOMNodePtr Node;                                        // +0x00 the current node
    int            ChildIdx;                                    // +0x04 the child index (CursorNextSibling adds 1 and fetches that child of the parent)
};                                                              // 0x08 bytes

#endif // CXMLSOMCURSOR_H
