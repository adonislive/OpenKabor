// CXMLDataClass.h -- shared class header.
// One class of the XML data (XMLData.o on the Mac): its name, its super type, two indices and its items (CXMLDataPtr).
// 0x2C bytes (ArrayClass2<CXMLDataClass>::Assure 0x005ab120 builds 0x2C-byte elements). Layout from the ctor 0x005ab2b0
// and the dtor 0x0059d280. Members, types and access from MMOBUGS (EQClasses.h) and the Mac.
#ifndef CXMLDATACLASS_H
#define CXMLDATACLASS_H

#include "CXStr.h"
#include "ArrayClass2.h"
#include "CXMLDataPtr.h"

class CMemoryStream;
class CXMLDataManager;

class CXMLDataClass {
public:
    CXMLDataClass();                                            // 0x005ab2b0
    ~CXMLDataClass();                                           // 0x0059d280
    int  GetNumLeaf();                                          // 0x005a93b0
    int  GetStreamSize();                                       // 0x005a9410
    void ReadFromStream(CMemoryStream& stream, CXMLDataManager& mgr);  // 0x005a9490
    void WriteToStream(CMemoryStream& stream);                  // 0x005a9570

    CXStr                    Name;                              // +0x00 the class name (ReadFromXMLSOM copies the element type's name)
    CXStr                    SuperType;                         // +0x04 the super type's name (AddToSuperType walks it)
    int                      ClassIdx;                          // +0x08 the class's own index (ReadFromXMLSOM; ReadFromStream passes it to AllocPtr; the ctor -1)
    int                      SuperIdx;                          // +0x0C the super type's class index (GetElementTypeIdx(super); IsDerivedFrom walks it; the ctor -1)
    ArrayClass2<CXMLDataPtr> Items;                             // +0x10 the items (GetNumLeaf, the stream functions)
};                                                              // 0x2C bytes

// ArrayClass2<CXMLDataClass>::Reset, inline (CXMLDataManager's dtor 0x00596d80 inlines it; no out-of-line copy is known)
template<> inline void ArrayClass2<CXMLDataClass>::Reset()
{
    for (int i = 0; i < PageCount; i++) {
        CXMLDataClass* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}

#endif // CXMLDATACLASS_H
