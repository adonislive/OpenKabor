// CXMLSOMSchema.h -- shared class header.
// The document's schema, 0x38 bytes: the simple types and the element types (CXMLSOMDocumentBase's dtor tears down
// +0x40 / +0x5c in that order; the schema ctor 0x0058e360 inits two ArrayClass2). Members from MMOBUGS / Mac (EQClasses.h,
// XMLSOMDocumentBase.o).
#ifndef CXMLSOMSCHEMA_H
#define CXMLSOMSCHEMA_H

#include "CXStr.h"
#include "ArrayClass2.h"
#include "CXMLSOMSimpleType.h"
#include "CXMLSOMElementType.h"

class CXMLSOMSchema {
public:
    CXMLSOMSchema();                                            // 0x0058e360
    ~CXMLSOMSchema();                                           // 0x0058e3d0
    int  GetElementTypeIdx(CXStr name);                         // 0x005911a0
    bool GetElementTypeList(CXStr name, ArrayClass2<int>& list);// 0x00591270 (Mac)
    bool IsDerivedFrom(CXStr type, CXStr base);                 // 0x005913e0
    bool FindElementType(CXStr name);                           // 0x005915a0
    bool FindSimpleType(CXStr name);                            // 0x00591670
    bool FindItem(CXStr type, CXStr item);                      // 0x00591730
    bool AddItem(CXStr type, CXStr item);                       // 0x005918b0

    ArrayClass2<CXMLSOMSimpleType>  SimpleTypes;                // +0x00 the simple types (FindSimpleType)
    ArrayClass2<CXMLSOMElementType> ElementTypes;               // +0x1C the element types (FindElementType, GetElementTypeIdx)
};                                                              // 0x38 bytes

#endif // CXMLSOMSCHEMA_H
