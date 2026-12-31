// CXMLSOMSimpleType.h -- shared class header.
// A schema simple type, 0x2c bytes (ArrayClass2<CXMLSOMSimpleType>::Assure 0x00592920 builds 0x2c-byte elements with the
// ctor 0x00592ab0 / dtor 0x0058ff40). Members from MMOBUGS (EQClasses.h); layout from the ctor and
// ValidateSchemaSimpleType 0x0058fd40.
#ifndef CXMLSOMSIMPLETYPE_H
#define CXMLSOMSIMPLETYPE_H

#include "CXStr.h"
#include "ArrayClass2.h"

class CXMLSOMSimpleType {
public:
    CXMLSOMSimpleType();                                        // 0x00592ab0
    ~CXMLSOMSimpleType();                                       // 0x0058ff40

    CXStr              Name;                                    // +0x00 attribute "name", must start with E (ValidateSchemaSimpleTypeNode)
    CXStr              Base;                                    // +0x04 attribute "base", which must be xsd:string
    ArrayClass2<CXStr> EnumValues;                              // +0x08 Name + "None", the "enumeration" children's values, then Name + "End" (at most 0x100)
    CXStr              Unknown24;                               // +0x24 unknown: ValidateSchemaSimpleType copies it; no reader found
    CXStr              Unknown28;                               // +0x28 unknown: ValidateSchemaSimpleType copies it; no reader found
};                                                              // 0x2c bytes

#endif // CXMLSOMSIMPLETYPE_H
