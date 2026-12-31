// CXMLDataManager.h -- shared class header.
// The XML data store (XMLData.o on the Mac): the classes, their items and the enumerations read from the XML schema. Base of
// CXMLParamManager. vtable 0x005eb038, 11 slots (read from the binary; slots 1 and 2 are _purecall). Layout from the ctor
// 0x005a9630 and the dtor 0x00596d80. Members, types and access from MMOBUGS (EQClasses.h) and the Mac.
#ifndef CXMLDATAMANAGER_H
#define CXMLDATAMANAGER_H

#include "CXStr.h"
#include "ArrayClass2.h"
#include "CXMLData.h"
#include "CXMLDataPtr.h"
#include "CXMLDataClass.h"
#include "CXMLEnumInfo.h"
#include "CHashCXStrInt32.h"
#include "HashCXStrElement.h"

class CMemoryStream;
class CXMLSOMDocument;

// ArrayClass2<HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType>::Reset and the bins' Reset, inline (the bins'
// dtor 0x0059d950 and the manager's dtor 0x00596d80 inline them; no out-of-line copy is known)
template<> inline void ArrayClass2<HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType>::Reset()
{
    for (int i = 0; i < PageCount; i++) {
        HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}

template<> inline void ArrayClass2<ArrayClass2<HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType> >::Reset()
{
    for (int i = 0; i < PageCount; i++) {
        ArrayClass2<HashCXStrElement<CXMLDataPtr, 16384>::CKeyCXStrElementType>* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = 0;
    PageCount = 0;
    Count = 0;
}

class CXMLDataManager {                                         // vtable 0x005eb038
public:
    CXMLDataManager();                                          // 0x005a9630
    virtual ~CXMLDataManager() {}                               // inline (CXMLParamManager's dtor 0x00596c10 inlines it); its
                                                                // out-of-line copy 0x00596d80; slot 0: the scalar deleting
                                                                // dtor 0x00596d60
    virtual CXMLData* AllocPtr(CXMLDataPtr& ptr, int type, const CXMLData* src) = 0;  // slot 1 (pure)
    virtual bool XMLDataCopy(CXMLData* dst, CXMLData* src) = 0; // slot 2 (pure)
    virtual int  GetStreamSize();                               // slot 3: 0x005a9a20
    virtual void ReadFromStream(CMemoryStream& stream);         // slot 4: 0x005a9ab0
    virtual void WriteToStream(CMemoryStream& stream);          // slot 5: 0x005a9dc0
    virtual bool ReadValidate(CMemoryStream& stream);           // slot 6: 0x00596be0
    virtual bool WriteValidate(CMemoryStream& stream);          // slot 7: 0x00596bf0
    virtual bool DataValidate();                                // slot 8: 0x00596c00
    virtual void Set(CXMLDataManager& other);                   // slot 9: 0x005aaa20
    virtual void IndexAll();                                    // slot 10: 0x005aac00 (an empty function; folded)
    CXMLData* GetXMLData(int classIdx, int itemIdx);            // 0x005a9720
    CXMLData* GetXMLData(CXStr className, CXStr itemName);      // 0x005a9780
    int  GetNumItem(int classIdx);                              // 0x005a9860
    int  GetClassIdx(CXStr className);                          // 0x005a98a0
    int  GetItemIdx(int classIdx, CXStr itemName);              // 0x005a9960
    int  GetNumClass();                                         // 0x005a9850
    bool IsDerivedFrom(int classIdx, int superIdx);             // 0x005aa0e0
    bool ReadFromXMLSOM(CXMLSOMDocument& doc);                  // 0x005aa2c0
protected:
    void AddToSuperType(CXStr typeName, CXMLDataPtr ptr);       // 0x005a9e60
    void SetEnumHash();                                         // 0x005aa1b0
public:

    CHashCXStrInt32                      EnumHash;              // +0x04 the enumeration values by name (SetEnumHash: Reset, then Insert for each value)
    ArrayClass2<CXMLEnumInfo>            Enums;                 // +0x20 the enumerations (ReadFromStream; SetEnumHash walks it)
    HashCXStrElement<CXMLDataPtr, 16384> ItemHash;              // +0x3C the items by "class:item" (Insert in ReadFromStream, ReadFromXMLSOM and AddToSuperType)
    ArrayClass2<CXMLDataClass>           Classes;               // +0x58 the classes, indexed by class number
};                                                              // 0x74 bytes

#endif // CXMLDATAMANAGER_H
