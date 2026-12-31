// CXMLDataManager::ReadFromStream (0x005a9ab0) -- reads the enumerations (CXMLEnumInfo::ReadFromStream 0x005a9310), then the enum
// hash (SetEnumHash 0x005aa1b0), the classes (CXMLDataClass::ReadFromStream 0x005a9490) and their items, each set item registered
// under "<class>:<item>" (Insert 0x005aaf40) and for its super types (AddToSuperType 0x005a9e60);
// then GetStreamSize (slot 3, 0x005a9a20) and IndexAll (slot 10, 0x005aac00)
// (Mac, MMOBUGS EQClasses.h:4791 virtual void ReadFromStream(CMemoryStream&); vtable slot 4)
// Left on purpose (a local class, measured): this file declares its own CXMLDataClass /
// CXMLDataPtr / HashCXStrElement / CXMLDataManager (CXMLEnumInfo is the header's since), with the headers' names, fields and field names, so the symbols agree:
// the original's copy of the item for Insert inlines CXMLDataPtr's operator= and calls Free, which the one shared inline
// CXMLDataPtr (CXMLDataPtr.h) does not reproduce. The item's object is the real CXMLData, the stream the real CMemoryStream.
#include "Interlocked.h"
#include "CXStr.h"
#include "ArrayClass2.h"
#include "CXMLData.h"
#include "CMemoryStream.h"
#include "CXMLEnumInfo.h"   // the real class
class CXMLDataManager;
class CXMLDataPtr;
// Left on purpose (measured): this file's own CXMLDataClass, with the members it uses named as CXMLDataClass.h; with CXMLDataClass.h in its place the file does not compile (C2011: 'CXMLDataPtr': 'class' type redefinition).
class CXMLDataClass {   // CXMLDataClass.h's fields (0x2C bytes)
public:
    void ReadFromStream(CMemoryStream& stream, CXMLDataManager& mgr);  // 0x005a9490
    CXStr                    Name;        // +0x00
    CXStr                    SuperType;   // +0x04
    int                      ClassIdx;    // +0x08
    int                      SuperIdx;    // +0x0C
    ArrayClass2<CXMLDataPtr> Items;       // +0x10
};
// Left on purpose (measured): this file's own CXMLDataPtr, with the members it uses named as CXMLDataPtr.h; with CXMLDataPtr.h in its place the file does not compile (C2084: function '__thiscall CXMLDataPtr::CXMLDataPtr(void)' already has a body).
class CXMLDataPtr {                         // local: the copy's assignment inline, Free called; virtual as the header's
public:                                     // (the dtor call is the real ??1CXMLDataPtr@@UAE, 0x005a9d50)
    char      IsLeaf;   // +0x04
    CXMLData* Data;     // +0x08
    void Free();                            // 0x005a9d90
    CXMLDataPtr();
    CXMLDataPtr(const CXMLDataPtr& other);
    virtual ~CXMLDataPtr();
protected:
    virtual CXMLData* AllocPtr(int type, const CXMLData* src);  // slot 1: 0x005a9290 (as CXMLDataPtr.h)
};
inline CXMLDataPtr::CXMLDataPtr() {         // the vptr store (0x005eb244) is the compiler's
    IsLeaf = 0;
    Data = 0;
}
inline CXMLDataPtr::CXMLDataPtr(const CXMLDataPtr& other) {
    IsLeaf = 0;
    Data = 0;
    if (this != &other) {
        Free();                             // 0x005a9d90
        IsLeaf = other.IsLeaf;
        Data = other.Data;
        if (Data) ++Data->RefCount;
    }
}
// Left on purpose (measured, both element classes at their real sizes): ColData_5a9 is the manager's two arrays (+0x20 CXMLDataManager::Enums,
// ArrayClass2<CXMLEnumInfo>; +0x58 Classes, ArrayClass2<CXMLDataClass>) with ArrayClass2.h's fields, so that one local (col) walks both, each element
// indexed on its own page type. As the two ArrayClass2 members, with a local each, ReadFromStream compiles to other code in the same size (0x2A0).
struct ColData_5a9 {
    int PageSize;
    unsigned int PageMask;
    int PageShift;
    void** Pages;   // the page table (CXMLEnumInfo pages for col_20, CXMLDataClass pages for col_58)
    int Count;
    int PageCount;
    char Valid;
};
#include "HashCXStrElement.h"   // the attested template
// Left on purpose (measured): this file's own CXMLDataManager, with the members it uses named as CXMLDataManager.h; with CXMLDataManager.h in its place the file does not compile (C2011: 'CXMLDataPtr': 'class' type redefinition).
class CXMLDataManager {
public:
    virtual ~CXMLDataManager();
    virtual CXMLData* AllocPtr(CXMLDataPtr& ptr, int type, const CXMLData* src) = 0;
    virtual bool XMLDataCopy(CXMLData* dst, CXMLData* src) = 0;
    virtual int  GetStreamSize();
    virtual void ReadFromStream(CMemoryStream& stream);
    virtual void WriteToStream(CMemoryStream& stream);
    virtual bool ReadValidate(CMemoryStream& stream);
    virtual bool WriteValidate(CMemoryStream& stream);
    virtual bool DataValidate();
    virtual void Set(CXMLDataManager& other);
    virtual void IndexAll();
    char pad_04[0x20 - 0x04];
    ColData_5a9 Enums;   // +0x20
    HashCXStrElement<CXMLDataPtr, 16384> ItemHash;   // +0x3c
    ColData_5a9 Classes;   // +0x58
protected:
    void AddToSuperType(CXStr typeName, CXMLDataPtr ptr);   // 0x005a9e60
    void SetEnumHash();                                     // 0x005aa1b0
};
#pragma optimize("t", on)
#pragma optimize("y", off)

void CXMLDataManager::ReadFromStream(CMemoryStream& stream)   // 0x005a9ab0
{
    CMemoryStream* dataSource = &stream;
    unsigned int xmlElementCount = *(unsigned int*)dataSource->Cursor;
    dataSource->Cursor += 4;
    ColData_5a9* col = &this->Enums;
    ((ArrayClass2<CXMLEnumInfo>*)col)->Assure(xmlElementCount);   // 0x005aadb0
    if (col->Pages) col->Count = (int)xmlElementCount;
    unsigned int elementIndex = 0;
    if ((int)xmlElementCount > 0) {
                while ((int)elementIndex < (int)xmlElementCount) {
            CXMLEnumInfo* elem = &((CXMLEnumInfo**)col->Pages)[(int)elementIndex >> col->PageShift][col->PageMask & elementIndex];
            elem->ReadFromStream(*dataSource);    // 0x005a9310
            elementIndex++;
        }
    }
    SetEnumHash();                                                // 0x005aa1b0
    unsigned int newSize = *(unsigned int*)dataSource->Cursor;
    dataSource->Cursor += 4;
    col = &this->Classes;
    ((ArrayClass2<CXMLDataClass>*)col)->Assure(newSize);          // 0x005ab120
    if (col->Pages) col->Count = (int)newSize;
    unsigned int itemIndex = 0;
    if ((int)newSize > 0) {
        do {
            ColData_5a9* cb = &this->Classes;
            ((CXMLDataClass**)cb->Pages)[(int)itemIndex >> cb->PageShift][cb->PageMask & itemIndex].ReadFromStream(*dataSource, *this);   // 0x005a9490
            CXMLDataClass* item = &((CXMLDataClass**)cb->Pages)[(int)itemIndex >> cb->PageShift][cb->PageMask & itemIndex];
            elementIndex = 0;
            if (item->Items.Count > 0) {
                do {
                    CXMLDataPtr* bucket = &item->Items.Pages[(int)elementIndex >> item->Items.PageShift][item->Items.PageMask & elementIndex];
                    char flag = bucket->IsLeaf;
                    if (flag != 0) {
                        CXMLData* inner = bucket->Data;
                        inner->ClassIdx = itemIndex;
                        inner->ClassName = item->Name;   // CXStr::operator=(const CXStr&) 0x00576140
                        inner->ItemIdx = elementIndex;
                        inner = bucket->Data;
                        CXStr stringRef(inner->ClassName);
                        stringRef += (char)0x3a;   // CXStr::operator+=(char) 0x00577430
                        CXMLData* e = bucket->Data;
                        stringRef += e->ItemName;   // CXStr::operator+=(const CXStr&) 0x005770d0
                        this->ItemHash.Insert(stringRef, *bucket);       // 0x005aaf40
                        AddToSuperType(CXStr(item->SuperType), *bucket);   // 0x005a9e60
                    }
                    elementIndex++;
                } while ((int)elementIndex < item->Items.Count);
            }
            itemIndex++;
        } while ((int)itemIndex < (int)newSize);
    }
    GetStreamSize();                                              // slot 3
    IndexAll();                                                   // slot 10
}
