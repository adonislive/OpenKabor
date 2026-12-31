// CXMLSOMAttribute.h -- shared class header.
// An XML attribute: two CXStrs (the Mac's ArrayClass2<CXMLSOMAttribute> elements are 8 bytes; operator= 0x00592340
// assigns +0 and +4). Members from MMOBUGS (EQClasses.h) and the Mac.
#ifndef CXMLSOMATTRIBUTE_H
#define CXMLSOMATTRIBUTE_H

#include "CXStr.h"

class CXMLSOMAttribute {
public:
    ~CXMLSOMAttribute();                                        // 0x00402574
    CXMLSOMAttribute& operator=(const CXMLSOMAttribute& other); // 0x00592340

    CXStr Name;                                                 // +0x00 the name (ParseStartTag; GetAttrValueStr compares it)
    CXStr Value;                                                // +0x04 the value (GetAttrValueStr returns it)
};                                                              // 0x08 bytes

#endif // CXMLSOMATTRIBUTE_H
