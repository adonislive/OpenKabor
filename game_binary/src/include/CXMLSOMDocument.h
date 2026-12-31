// CXMLSOMDocument.h -- shared class header.
// The document as the SIDL code uses it (XMLSOMDocument.o on the Mac): a CXMLSOMDocumentBase with object-id helpers
// that go through the global CXMLDataManager. One virtual: the dtor (vtable 0x005eb008, one slot: the scalar deleting
// dtor 0x005969f0). Members and overloads from MMOBUGS (EQClasses.h) and the Mac / PPC symbols.
#ifndef CXMLSOMDOCUMENT_H
#define CXMLSOMDOCUMENT_H

#include "CXStr.h"
#include "ArrayClass2.h"
#include "CXMLSOMDocumentBase.h"

class CXMLDataManager;

class CXMLSOMDocument : public CXMLSOMDocumentBase {      // vtable 0x005eb008
public:
    virtual ~CXMLSOMDocument();                                 // 0x00596a10
    bool GetValueObjectId(CXStr cls, CXStr name, unsigned int& id);                  // 0x005c4ff0
    bool GetValueObjectId(CXStr cls, CXStr name, ArrayClass2<unsigned int>& ids);    // 0x005c5150
    bool SetValueObjectId(CXStr cls, CXStr name, unsigned int id);                   // 0x005c5430
    bool SetValueObjectId(CXStr cls, CXStr name, ArrayClass2<unsigned int>& ids);    // 0x005c5720
    bool FieldParseItemOfClass(CXStr field, CXStr cls, unsigned int& id);            // 0x005c5ae0

    CXMLDataManager* DataManager;                               // +0x90 the data manager (CXMLDataManager::ReadFromXMLSOM sets it; GetValueObjectId uses it)
};                                                              // 0x94 bytes

#endif // CXMLSOMDOCUMENT_H
