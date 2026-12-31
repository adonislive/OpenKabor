// CXMLSOMNode.h -- shared class header.
// A node of the XML document object model, 0x50 bytes, pool-allocated by its own operator new / delete (a free list at
// 0x00809d24, blocks at 0x00809d28). Layout from the ctor 0x0058b490 and the dtor 0x004023da: three CXStrs, the
// attribute array (+0x0C) and the child array (+0x28, 4-byte CXMLSOMNodePtr elements as in the Mac's inline node
// teardown), the line (+0x48, -1), the reference count (+0x4C, 1; CXMLSOMNodePtr releases the node when it drops to
// 0). Members from MMOBUGS (EQClasses.h: the ctor / dtor are private there; public here because today's callers construct
// nodes through explicit calls).
#ifndef CXMLSOMNODE_H
#define CXMLSOMNODE_H

#include "CXStr.h"
#include "ArrayClass2.h"
#include "CXMLSOMAttribute.h"
#include "CXMLSOMNodePtr.h"

class CXMLSOMNode {
public:
    static void* __cdecl operator new(unsigned int size);      // 0x00591b00 (every caller passes 0x50)
    static void __cdecl operator delete(void* p);              // 0x00591c40
    static void __cdecl FreeAllAllocs();                       // 0x00591ad0
    CXMLSOMNode();                                             // 0x0058b490
    ~CXMLSOMNode();                                            // 0x004023da

    int                              NodeType;                 // +0x00 0 an element, 1 a comment, 2 a processing instruction (ParseDocument); ValidateSchemaElementType skips all but 0
    CXStr                            Name;                     // +0x04 the element name
    CXStr                            Value;                    // +0x08 the value (ValidateSchemaElementType reads an element's default from it)
    ArrayClass2<CXMLSOMAttribute>    Attributes;               // +0x0C the attributes (ParseStartTag; GetAttrValueStr) (Reset 0x0040246a)
    ArrayClass2<CXMLSOMNodePtr>      Children;                 // +0x28 the children (CursorPush, CursorNextSibling) (Reset 0x004024a4)
    CXStr                            SourceFile;               // +0x44 the source file (ParseDocument stores GetCurFile(); SetErrorMsgAtCursor prints it as Source)
    int                              SourceLine;               // +0x48 the source line (ParseDocument: the tokenizer's Line + 1; the ctor -1)
    int                              RefCount;                 // +0x4C the reference count (the ctor 1; CXMLSOMNodePtr frees the node at 0)
};                                                             // 0x50 bytes

#endif // CXMLSOMNODE_H
