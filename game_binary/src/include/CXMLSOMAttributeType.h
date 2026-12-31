// CXMLSOMAttributeType.h -- shared class header.
// A schema attribute type, 0x14 bytes (ArrayClass2<CXMLSOMAttributeType>::Assure 0x00593130 builds 0x14-byte elements with
// the dtor 0x0058fc70; operator= 0x00592f90 assigns its five CXStrs). Members from MMOBUGS (EQClasses.h).
#ifndef CXMLSOMATTRIBUTETYPE_H
#define CXMLSOMATTRIBUTETYPE_H

#include "CXStr.h"

class CXMLSOMAttributeType {
public:
    ~CXMLSOMAttributeType();                                    // 0x0058fc70
    CXMLSOMAttributeType& operator=(const CXMLSOMAttributeType& other); // 0x00592f90

    CXStr Name;                                                 // +0x00 attribute "name" (ValidateSchemaElementType); five strings: the copy 0x00592f90 assigns five CXStrs,
    CXStr Type;                                                 // +0x04 attribute "type" (ValidateSchemaElementType); the implicit default ctor zeroes them, as Assure 0x00593130 inlines it
    CXStr Unknown08;                                            // +0x08 unknown: operator= copies it; no reader found
    CXStr Unknown0C;                                            // +0x0C unknown: operator= copies it; no reader found
    CXStr Unknown10;                                            // +0x10 unknown: operator= copies it; no reader found
};                                                              // 0x14 bytes

#endif // CXMLSOMATTRIBUTETYPE_H
