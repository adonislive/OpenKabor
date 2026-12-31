// CXMLDataPtr.h -- shared class header.
// The reference-counted pointer to a CXMLData (XMLData.o on the Mac). One vtable (0x005eb244, two slots: the vector deleting
// dtor 0x005ab330, AllocPtr 0x005a9290). Layout from the dtor 0x005a9d50 / operator= 0x005aa090: the leaf flag at +0x04 (a
// byte), the data at +0x08 (its reference count at data+0x04). Members, types and access from MMOBUGS (EQClasses.h) and the
// Mac. (Until this header held a placeholder whose dtor 0x0040218e is CXMLSOMCursor's; see CXMLSOMCursor.h.)
#ifndef CXMLDATAPTR_H
#define CXMLDATAPTR_H

#include "CXMLData.h"
#include "ArrayClass2.h"

class CXMLDataPtr {                                             // vtable 0x005eb244
public:
    CXMLDataPtr()                                               // inline (HashCXStrElement's entry ctor 0x005ab8a0 inlines it); its
    {                                                           // out-of-line copy 0x005aad90 (the array new's element ctor in
        IsLeaf = 0;                                          // ArrayClass2<CXMLDataPtr>::Assure 0x005aac10)
        Data = 0;
    }
    CXMLDataPtr(const CXMLDataPtr& other)                       // inline (the by-value copies: CXMLDataManager::ReadFromXMLSOM
    {                                                           // 0x005aa2c0, AddToSuperType 0x005a9e60)
        IsLeaf = 0;
        Data = 0;
        *this = other;
    }
    virtual ~CXMLDataPtr()                                      // inline: its out-of-line copy 0x005a9d50 and the vector deleting
    {                                                           // dtor 0x005ab330 (slot 0) are compiler-generated (no direct callers)
        if (Data) {
            Data->RefCount--;
            if (Data->RefCount == 0) {
                delete Data;
                Data = 0;
            }
        }
    }
    CXMLDataPtr& operator=(const CXMLDataPtr& other);           // 0x005aa090
    void SetNewPtr(CXMLData* data);                             // 0x005a92a0
protected:
    virtual CXMLData* AllocPtr(int type, const CXMLData* src);  // slot 1: 0x005a9290 (returns 0)
public:
    void Free();                                                // 0x005a9d90 (protected in MMOBUGS)

    char      IsLeaf;                                           // +0x04 set for a leaf item: CXMLDataClass::GetNumLeaf counts these; ReadFromXMLSOM / ReadFromStream store 1, AddToSuperType 0 on its copies
    CXMLData* Data;                                             // +0x08 the object, reference counted (SetNewPtr; its RefCount)
};                                                              // 0x0C bytes

// ArrayClass2<CXMLDataPtr>::Reset, inline (CXMLDataClass's dtor 0x0059d280 inlines it; no out-of-line copy is known)
template<> inline void ArrayClass2<CXMLDataPtr>::Reset()
{
    int zero = 0;
    for (int i = 0; i < PageCount; i++) {
        CXMLDataPtr* page = Pages[i];
        delete[] page;
    }
    delete[] Pages;
    Pages = (CXMLDataPtr**)zero;
    PageCount = zero;
    Count = zero;
}

#endif // CXMLDATAPTR_H
