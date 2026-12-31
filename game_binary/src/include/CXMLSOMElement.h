// CXMLSOMElement.h -- shared class header.
// A schema element, 0x2c bytes (ArrayClass2<CXMLSOMElement>::Assure 0x005932e0 builds 0x2c-byte elements with the ctor
// 0x00593470 / dtor 0x0058fb50). Members from MMOBUGS (EQClasses.h); layout from the
// ctor / operator=.
#ifndef CXMLSOMELEMENT_H
#define CXMLSOMELEMENT_H

#include "CXStr.h"

class CXMLSOMElement {
public:
    CXMLSOMElement();                                           // 0x00593470
    ~CXMLSOMElement();                                          // 0x0058fb50
    CXMLSOMElement& operator=(const CXMLSOMElement& other);     // 0x00593040

    CXStr Name;                                                 // +0x00 attribute "name" (ValidateSchemaElementType)
    CXStr Type;                                                 // +0x04 attribute "type" (ValidateSchemaElementType)
    CXStr TypeClass;                                            // +0x08 the class part of Type (ValidateSchemaTypeRefs: FieldParseClassItem splits Type)
    CXStr TypeItem;                                             // +0x0C the item part of Type (the same call; compared with "item")
    int   MinOccurs;                                            // +0x10 attribute "minOccurs", 1 when absent (the ctor: -1)
    int   MaxOccurs;                                            // +0x14 attribute "maxOccurs", 1 when absent (the ctor: -1)
    CXStr DefaultValue;                                         // +0x18 the text of the element's "default" child
    char  IsInternal;                                           // +0x1C set when attribute "scope" is "internal" (any other value is an error)
    char  Unknown1D;                                            // +0x1D unknown: the ctor stores 0 and operator= copies it; no reader found
    char  Unknown1E;                                            // +0x1E unknown: the ctor stores 0 and operator= copies it; no reader found
    CXStr Unknown20;                                            // +0x20 unknown: operator= copies it; no reader found
    CXStr Unknown24;                                            // +0x24 unknown: operator= copies it; no reader found
    CXStr Unknown28;                                            // +0x28 unknown: operator= copies it; no reader found
};                                                              // 0x2c bytes

#endif // CXMLSOMELEMENT_H
