// CXMLEnumInfo.h -- shared class header.
// One enumeration of the XML data (XMLData.o on the Mac): its name and its values. 0x20 bytes (ArrayClass2<CXMLEnumInfo>::
// Assure 0x005aadb0). Layout from the ctor 0x005ab3b0, the dtor 0x0059d1e0 and WriteToStream 0x005a9390. Members, types
// and access from MMOBUGS (EQClasses.h) and the Mac.
#ifndef CXMLENUMINFO_H
#define CXMLENUMINFO_H

#include "CXStr.h"
#include "ArrayClass2.h"

class CMemoryStream;

class CXMLEnumInfo {
public:
    CXMLEnumInfo();                                             // 0x005ab3b0
    ~CXMLEnumInfo();                                            // 0x0059d1e0
    int  GetStreamSize();                                       // 0x005a92f0
    void ReadFromStream(CMemoryStream& stream);                 // 0x005a9310
    void WriteToStream(CMemoryStream& stream);                  // 0x005a9390

    CXStr              Name;                                    // +0x00 the enumeration's name (ReadFromXMLSOM copies the simple type's name; SetEnumHash's key)
    ArrayClass2<CXStr> Values;                                  // +0x04 the values (SetEnumHash inserts name + value = index)
};                                                              // 0x20 bytes

// ArrayClass2<CXMLEnumInfo>::Reset, inline (CXMLDataManager's dtor 0x00596d80 inlines it; no out-of-line copy is known)
template<> inline void ArrayClass2<CXMLEnumInfo>::Reset()
{
    for (int i = 0; i < PageCount; i++) {
        CXMLEnumInfo* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}

#endif // CXMLENUMINFO_H
