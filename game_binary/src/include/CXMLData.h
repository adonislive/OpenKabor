// CXMLData.h -- shared class header.
// Base of the CParam* classes. No base; vtable 0x005eb16c has 6 slots (read from the binary): 0 = scalar deleting
// dtor 0x005984d0, 1 = GetStreamSize 0x005c1a50, 2 = ReadFromStream 0x005c1a60, 3 = WriteToStream 0x005c1a70,
// 4 = ReadFromXMLSOM 0x005c1a80, 5 = 0x005c1a80 again (same code; the Mac class also has WriteToXMLSOM — its slot not
// read yet, so slot 5 is not declared). Layout from the ctor 0x005c19b0 / dtor 0x005c19d0 / copy 0x005985b0: four ints
// at +0x04..+0x10, CXStr at +0x14 and +0x18; 0x1C bytes. Names: folder labels (= Mac CXMLData:: names); signatures:
// the definitions'.
#ifndef CXMLDATA_H
#define CXMLDATA_H

#include "CXStr.h"

class CMemoryStream;   // the virtual stream parameter (CXMLData.h)
class CXMLSOMDocument;   // the virtual document parameter (CXMLData.h)
class CXMLData {   // vtable 0x005eb16c (6 slots)
public:
    CXMLData();                                  // 0x005c19b0 (definer still on its stand-in)
    virtual ~CXMLData();                         // slot 0: 0x005984d0 (deleting); dtor 0x005c19d0
    CXMLData& operator=(const CXMLData& o);      // 0x005985b0 (written out: the compiler-generated copy is not byte-identical; §3)
    virtual int  GetStreamSize();                // slot 1: 0x005c1a50
    virtual void ReadFromStream(CMemoryStream& ds);       // slot 2: 0x005c1a60
    virtual void WriteToStream(CMemoryStream& ds);        // slot 3: 0x005c1a70
    virtual bool ReadFromXMLSOM(CXMLSOMDocument& doc);      // slot 4: 0x005c1a80 (bool: `mov al, 1`; MMOBUGS's headers say bool)
    virtual bool WriteToXMLSOM(CXMLSOMDocument& doc);       // slot 5: 0x005c1a80 too (identical code folded; no own definer yet)

    int   RefCount;                              // +0x04  the reference count: CXMLDataPtr::SetNewPtr stores 1, the pointer's dtor drops it and deletes at 0 (ctor 0)
    int   ClassIdx;                              // +0x08  the class number (each CParam ctor stores its own, CXMLDataManager::ReadFromXMLSOM the class index); the high word of an object id (ctor -1)
    int   ItemIdx;                               // +0x0C  the item number (CXMLDataManager::ReadFromStream); the low word of an object id (ctor 0)
    int   Unknown10;                             // +0x10  unknown: the ctor stores -1 and operator= copies it; no reader found
    CXStr ClassName;                             // +0x14  the class name (each CParam ctor stores it); the first half of the "class:item" key
    CXStr ItemName;                              // +0x18  the item name (CXMLDataManager::ReadFromXMLSOM stores attribute "item"); the second half of the key; the only field CXMLData streams
};                                               // 0x1C bytes

#endif // CXMLDATA_H
