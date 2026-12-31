// CXMLDataManager::AddToSuperType (0x005a9e60) -- for each class named elementName: registers the item under "<class>:<item>" in
// the item hash (Insert 0x005aaf40), appends it to the class's items (SetElementIdx 0x005ab450) and does the same for that class's
// super type (itself, recursively); nothing for an empty name
// (Mac, MMOBUGS EQClasses.h:4795 void AddToSuperType(CXStr, CXMLDataPtr), protected)
// Left on purpose (a local class, measured): this file declares its own CXMLDataPtr / CXMLDataClass /
// HashCXStrElement / CXMLDataManager, with the headers' names, fields and field names, so the symbols agree: the original's
// per-site inline split of CXMLDataPtr's Free / operator= (the two exits, the two copies) is not reproduced by the one shared
// inline CXMLDataPtr; the copy passed to Insert keeps the original two-ctor form. The item's object is the real CXMLData.
#include "CXStr.h"
#include "ArrayClass2.h"
#pragma optimize("t", on)
#pragma inline_depth(0)
void tu_context_005a9e60(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file (see 0x0058d2b0)
#pragma inline_depth()
// Left on purpose: CXStrRep is the CXStr rep's layout (the reference count, the allocated size, the length, ...); the source has
// no class for the rep (CXStr.h keeps it as int rep), so this file declares the part it reads.
struct CXStrRep { int refCount; int alloc; int Length; };
#include "CXMLData.h"
class CXMLDataPtr {                         // local: Free inline with its budget knob; virtual as the header's
public:                                     // (the dtor's out-of-line copy 0x005a9d50 under the real ??1CXMLDataPtr@@UAE)
    char      IsLeaf;   // +4
    CXMLData* Data;     // +8
    void Free() {                           // 0x005a9d90 when declined
        int d1 = (int)Data;
        int d2 = (int)Data;
        int d3 = (int)Data;
        int d4 = (int)Data;
        if (Data) {
            Data->RefCount--;
            if (Data->RefCount == 0) {
                delete Data;
                Data = 0;
            }
        }
    }
    virtual ~CXMLDataPtr() {                // the vptr store (0x005eb244) is the compiler's
        Free();
    }
    CXMLDataPtr& operator=(const CXMLDataPtr& source);   // 0x005aa090
    CXMLDataPtr(const CXMLDataPtr& src) throw() {
        IsLeaf = 0;
        Data = 0;
        if (this != &src) {
            Free();
            IsLeaf = src.IsLeaf;
            Data = src.Data;
            if (src.Data) src.Data->RefCount++;
        }
    }
    CXMLDataPtr(const CXMLDataPtr& src, int) throw() {   // the original form of the copy whose assignment is called
        IsLeaf = 0;
        Data = 0;
        operator=(src);                     // 0x005aa090
    }
protected:
    virtual CXMLData* AllocPtr(int type, const CXMLData* src);  // slot 1: 0x005a9290 (as CXMLDataPtr.h)
};
// Left on purpose (measured): this file's own CXMLDataClass, with the members it uses named as CXMLDataClass.h; with CXMLDataClass.h in its place the file does not compile (C2011: 'CXMLDataPtr': 'class' type redefinition).
class CXMLDataClass {
public:
    CXStr Name;                             // +0x00
    CXStr SuperType;                        // +0x04
    int   ClassIdx;                         // +0x08
    int   SuperIdx;                         // +0x0C
    ArrayClass2<CXMLDataPtr> Items;         // +0x10 (CXMLDataClass.h's layout)
};
#include "HashCXStrElement.h"   // the attested template
// Left on purpose (measured): this file's own CXMLDataManager, with the members it uses named as CXMLDataManager.h; with CXMLDataManager.h in its place the file does not compile (C2011: 'CXMLDataPtr': 'class' type redefinition).
class CXMLDataManager {
public:
    char pad0[0x3c];
    HashCXStrElement<CXMLDataPtr, 16384> ItemHash;   // +0x3c
    ArrayClass2<CXMLDataClass> Classes;   // +0x58
protected:
    void AddToSuperType(CXStr typeName, CXMLDataPtr ptr);
};

void CXMLDataManager::AddToSuperType(CXStr elementName, CXMLDataPtr functionTable)   // 0x005a9e60
{
    if (elementName.rep == 0)
        goto cleanup;
    if (((CXStrRep*)elementName.rep)->Length == 0)
        goto cleanup;
    goto body;
cleanup:
    return;
body:
    {
    functionTable.IsLeaf = (char)0;
    int itemIndex = 0;
    if (Classes.Count > 0) {
        ArrayClass2<CXMLDataClass>* tb = &Classes;
        CXMLDataManager* self = this;
        do {
            if ((tb->Pages[itemIndex >> tb->PageShift]
                 + (itemIndex & tb->PageMask))->Name == elementName) {
                CXStr compositeKey = elementName;
                compositeKey += (char)0x3a;
                compositeKey += functionTable.Data->ItemName;
                self->ItemHash.Insert(compositeKey, CXMLDataPtr(functionTable, 0));
                ArrayClass2<CXMLDataPtr>* c = &(tb->Pages[itemIndex >> tb->PageShift]
                                  + (itemIndex & tb->PageMask))->Items;
                c->SetElementIdx(c->Count, functionTable);
                self->AddToSuperType(tb->GetElementRefIdx(itemIndex).SuperType,
                                   functionTable);
            }
            itemIndex++;
        } while (itemIndex < Classes.Count);
    }
    return;
    }
}
#pragma optimize("", on)
