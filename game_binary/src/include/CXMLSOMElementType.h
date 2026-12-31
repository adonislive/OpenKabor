// CXMLSOMElementType.h -- shared class header.
// A schema element type, 0x70 bytes (ArrayClass2<CXMLSOMElementType>::Assure 0x00592b00 builds 0x70-byte elements with
// the ctor 0x00592c90 / dtor 0x0058f9d0). Members from MMOBUGS (EQClasses.h); layout from the ctor and
// ValidateSchemaElementType 0x0058edc0.
#ifndef CXMLSOMELEMENTTYPE_H
#define CXMLSOMELEMENTTYPE_H

#include "CXStr.h"
#include "ArrayClass2.h"

class CXMLSOMAttributeType;
class CXMLSOMElement;

class CXMLSOMElementType {
public:
    CXMLSOMElementType();                                       // 0x00592c90
    ~CXMLSOMElementType();                                      // 0x0058f9d0
    int GetItemIdx(CXStr name);                                 // 0x005910e0

    CXStr                             Name;                     // +0x00 attribute "name" (ValidateSchemaElementType)
    CXStr                             SuperType;                // +0x04 the "superType" child's type (ValidateSchemaTypeRefs looks it up)
    ArrayClass2<CXMLSOMAttributeType> Attributes;               // +0x08 the "attribute" children
    ArrayClass2<CXMLSOMElement>       Elements;                 // +0x24 the "element" children
    ArrayClass2<CXStr>                Items;                    // +0x40 the items (ValidateSchemaCategories: AddItem stores each "item"; GetItemIdx searches it)
    CXStr                             Unknown5C;                // +0x5C unknown: only the ctor touches it; no reader found
    CXStr                             Unknown60;                // +0x60 unknown: only the ctor touches it; no reader found
    CXStr                             Unknown64;                // +0x64 unknown: only the ctor touches it; no reader found
    CXStr                             SourceFile;               // +0x68 the node's source file (ValidateSchemaElementType copies it; ValidateSchemaTypeRefs passes it to SetErrorMsgAtLine)
    int                               SourceLine;               // +0x6C the node's source line (the same copy; the ctor: -1)
};                                                              // 0x70 bytes

#endif // CXMLSOMELEMENTTYPE_H
