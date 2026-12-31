// CXMLDataManager::ReadFromXMLSOM (0x005aa2c0) -- reads the schema's simple types into the enumerations (then the enum hash,
// SetEnumHash 0x005aa1b0) and its element types into the classes, then every <Schema> item of each class: made by the manager
// (slot 1, CXMLParamManager::AllocPtr 0x00596ed0), read by its own ReadFromXMLSOM (CXMLData slot 4), registered under
// "<class>:<item>" (Insert 0x005aaf40) and for its super types (AddToSuperType 0x005a9e60); then IndexAll (slot 10, 0x005aac00).
// False when an item reported an error (the messages joined into the document's, SetErrorMsg 0x0058e2a0), or at once when
// <Schema> is missing or an item cannot be made
// (Mac, MMOBUGS EQClasses.h:4775 bool ReadFromXMLSOM(CXMLSOMDocument&))
// Left on purpose (a local class, measured): this file declares its own CXMLDataClass /
// CXMLDataPtr / HashCXStrElement / CXMLDataManager (CXMLEnumInfo is the header's since), with the headers' names, fields and field names, so the symbols agree:
// the original's two copies of the item (for Insert and for AddToSuperType) take the two inline forms of CXMLDataPtr's
// copy, which the one shared inline CXMLDataPtr does not reproduce (its vptr store written out as vt); the arrays are
// ArrayClass2.
#include "Interlocked.h"
#include "CXStr.h"
#include "ArrayClass2.h"
#include "CXMLData.h"
#include "CXMLSOMNode.h"
#include "CXMLSOMDocument.h"
// Left on purpose: CXStrRep is the CXStr rep's layout (the reference count, the allocated size, the length, ...); the source has
// no class for the rep (CXStr.h keeps it as int rep), so this file declares the part it reads.
struct CXStrRep { int refcount; int alloc; int length; };
// Left on purpose (measured): CXStr_t_5aa2c0 is CXStr (a string) in this file's own form; as CXStr (its header's fields at
// the same offsets) the file does not compile (C2039: 'Length' : is not a member of 'CXStr').
// It also carries inline member bodies that this function's code expands.
struct CXStr_t_5aa2c0 { int rep; int Length() const { return rep ? ((CXStrRep*)rep)->length : 0; } };   // this file's inline length accessor
class CXMLEnumInfo;
class CMemoryStream;
#pragma optimize("t", on)   // kept-copy check: CXMLDataClass + its Reset under "t", so the vector deleting dtor ??_ECXMLDataClass this file emits takes the binary's form (0x005ab3f0, as producer 0x005ab120)
class CXMLDataPtr;
class CXMLDataClass { public: ~CXMLDataClass(); CXStr Name; CXStr SuperType; int ClassIdx; int SuperIdx; ArrayClass2<CXMLDataPtr> Items; };   // 0x2c bytes: the element size 0x005ab3f0 pushes; 0x0059d280 (the pages' vector delete calls its vector deleting dtor 0x005ab3f0)
template<> inline void ArrayClass2<CXMLDataClass>::Reset()   // inline (as CXMLDataClass.h's); its page vector delete is declined here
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
#pragma optimize("", on)   // back to the default for the rest of the declarations
// an inner collection of CXStr (ArrayClass2<CXStr>): its length set
inline void SetSize(ArrayClass2<CXStr>* a, int n) { a->Assure(n); if (a->Pages) a->Count = n; } // 0x00578880
// the enumerations' element (this+0x20): 0x20 bytes (CXMLEnumInfo.h's two members)
#include "CXMLEnumInfo.h"   // the real class
// Left on purpose (measured): this file's own CXMLDataPtr, with the members it uses named as CXMLDataPtr.h; with CXMLDataPtr.h in its place the file does not compile (C2440: 'type cast': cannot convert from 'class CXMLDataPtr *' to 'class CXMLDataPtr').
class CXMLDataPtr {                         // local: vtable 0x005eb244 written out; the two inline forms of the copy
public:
    void* vt;               // +0x00
    char IsLeaf;            // +0x04
    char pad5[3];
    CXMLData* Data;         // +0x08
    void Free();                                      // 0x005a9d90
    CXMLDataPtr& operator=(const CXMLDataPtr& s);     // 0x005aa090
    CXMLDataPtr() { vt = (void*)0x5eb244; IsLeaf = 0; Data = 0; }   // ??_7CXMLDataPtr@@6B@, a vtable address left as a number on purpose: C++ has no name for a vtable
    CXMLDataPtr(CXMLDataPtr* s) { vt = (void*)0x5eb244; IsLeaf = 0; Data = 0; operator=(*s); }   // the original form of the copy whose assignment is called; ??_7CXMLDataPtr@@6B@, a vtable address left as a number on purpose: C++ has no name for a vtable
    CXMLDataPtr(const CXMLDataPtr& o) {
        vt = (void*)0x5eb244;   // ??_7CXMLDataPtr@@6B@, a vtable address left as a number on purpose: C++ has no name for a vtable
        IsLeaf = 0;
        Data = 0;
        if (this != &o) {
            Free();
            IsLeaf = o.IsLeaf;
            Data = o.Data;
            if (Data) Data->RefCount++;
        }
    }
};
// a class's items (dstElem+0x10; ArrayClass2<CXMLDataPtr>): its length set, an item
inline void SetSize(ArrayClass2<CXMLDataPtr>* a, int n) { a->Assure(n); if (a->Pages) a->Count = n; } // 0x005aac10
inline CXMLDataPtr& Get(ArrayClass2<CXMLDataPtr>* a, int i) { return *(a->Pages[i >> a->PageShift] + (i & a->PageMask)); }
// the schema's two arrays as this function reads them (the document's +0x40 CXMLSOMSchema)
inline CXMLSOMSimpleType& Get(ArrayClass2<CXMLSOMSimpleType>* a, int i) { return *(a->Pages[i >> a->PageShift] + (i & a->PageMask)); }
inline CXMLSOMElementType& Get5c(CXMLSOMSchema* s, int i) { return *(s->ElementTypes.Pages[i >> s->ElementTypes.PageShift] + (i & s->ElementTypes.PageMask)); }
static inline CXMLSOMCursor* getSlot(CXMLSOMDocument* d)
{
    CXMLSOMCursor* s = &d->Cursor();                  // 0x0058b510
    s->Node.Assure();                            // 0x0058b250
    return s;
}
// the enumerations (this+0x20, ArrayClass2<CXMLEnumInfo>): their length set, an enumeration
inline void SetSize(ArrayClass2<CXMLEnumInfo>* a, int n) { a->Assure(n); if (a->Pages) a->Count = n; }   // 0x005aadb0
inline CXMLEnumInfo& Get(ArrayClass2<CXMLEnumInfo>* a, int i) { return *(a->Pages[i >> a->PageShift] + (i & a->PageMask)); }
#include "HashCXStrElement.h"   // the attested template
// the classes (this+0x58, ArrayClass2<CXMLDataClass>): their length set, a class
inline void SetSize(ArrayClass2<CXMLDataClass>* a, int n) { a->Assure(n); if (a->Pages) a->Count = n; }   // 0x005ab120
inline CXMLDataClass& Get(ArrayClass2<CXMLDataClass>* a, int i) { return *(a->Pages[i >> a->PageShift] + (i & a->PageMask)); }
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
    bool ReadFromXMLSOM(CXMLSOMDocument& doc);
    char pad04[0x20 - 0x4];
    ArrayClass2<CXMLEnumInfo> Enums;   // +0x20
    HashCXStrElement<CXMLDataPtr, 16384> ItemHash;   // +0x3c
    ArrayClass2<CXMLDataClass> Classes;   // +0x58
protected:
    void AddToSuperType(CXStr typeName, CXMLDataPtr ptr);   // 0x005a9e60
    void SetEnumHash();                                     // 0x005aa1b0
};
#pragma optimize("t", on)

bool CXMLDataManager::ReadFromXMLSOM(CXMLSOMDocument& docRef)   // 0x005aa2c0
{
    CXMLSOMDocument* xmlDocument = &docRef;
    char hasSchema = 0;
    xmlDocument->ErrorMsg.Empty();
    CXStr schemaString;
    schemaString.rep = 0;
    xmlDocument->DataManager = this;
    CXMLSOMSchema* t = &xmlDocument->Schema;
    int n = t->SimpleTypes.Count;
    ArrayClass2<CXMLEnumInfo>* dstColl = &Enums;
    SetSize(dstColl, n);
    int i = 0;
    {
        while (i < t->SimpleTypes.Count) {
            CXMLSOMSimpleType* srcEl = &Get(&t->SimpleTypes, i);
            Get(dstColl, i).Name = srcEl->Name;   // CXStr::operator=(const CXStr&) 0x00576140
            ArrayClass2<CXStr>* srcInner = &srcEl->EnumValues;
            ArrayClass2<CXStr>* dstInner = &Get(dstColl, i).Values;            if (dstInner != srcInner) {
                SetSize(dstInner, 0);
                if (srcInner->Count != 0) {
                    dstInner->Assure(srcInner->Count); // 0x00578880
                    if (dstInner->Valid != 0) {
                        int j = 0;
                        while (j < srcInner->Count) {
                            dstInner->GetElementRefIdx(j) = srcInner->GetElementRefIdx(j);   // 0x00591cd0; CXStr::operator= 0x00576140
                            ++j;
                        }
                    }
                    dstInner->Count = srcInner->Count;
                }
            }
            ++i;
        }
    }
    SetEnumHash();                                    // 0x005aa1b0
    ArrayClass2<CXMLDataClass>* c58 = &this->Classes;
    c58->Reset();
    int m = t->ElementTypes.Count;
    SetSize(c58, m);
    int currentIndex = 0;
    {
        while (currentIndex < t->ElementTypes.Count) {
            CXMLSOMElementType* srcElem = &Get5c(t, currentIndex);
            Get(c58, currentIndex).Name = srcElem->Name;   // CXStr::operator=(const CXStr&) 0x00576140
            Get(c58, currentIndex).ClassIdx = currentIndex;
            Get(c58, currentIndex).SuperType = srcElem->SuperType;   // CXStr::operator=(const CXStr&) 0x00576140
            Get(c58, currentIndex).SuperIdx = t->GetElementTypeIdx(srcElem->SuperType);   // 0x005911a0
            ArrayClass2<CXMLDataPtr>* p = &Get(c58, currentIndex).Items;
            SetSize(p, 0);
            ++currentIndex;
        }
    }
    CXMLSOMDocument** docAddr = &xmlDocument;
    CXMLSOMDocument* doc = xmlDocument;
    int itemIndex = 0;
    {
        while (itemIndex < t->ElementTypes.Count) {
            ArrayClass2<CXMLDataPtr>* items = &Get(c58, itemIndex).Items;
            CXMLSOMElementType* elementData = &Get5c(t, itemIndex);
            if (!doc->CursorFind(CXStr("Schema"))) {   // 0x0058bed0; 0x0062ace0
                return 0;
            }
            int count = 0;
            int newCount;
            while (doc->CursorNextSibling()) {           // 0x0058bdd0
                CXMLSOMNode* co = getSlot(doc)->Node.Node;
                if (co->NodeType == 0) {
                    co = getSlot(doc)->Node.Node;
                    CXStr currentElement = co->Name;
                    if (currentElement.operator==(elementData->Name)) {
                        newCount = count + 1;
                        SetSize(items, newCount);
                        CXMLDataPtr* dataPtr = &Get(items, count);
                        CXMLData* vo = AllocPtr(*dataPtr, itemIndex, 0);     // slot 1
                        if (vo != 0) {
                        vo->ReadFromXMLSOM(*xmlDocument);                    // slot 4
                        char hasLen = ((CXStr_t_5aa2c0*)&doc->GetErrorMsg())->Length() > 0;   // 0x0058e300
                        if (hasLen) {
                            hasSchema = 1;
                            if (schemaString.rep && ((CXStrRep*)schemaString.rep)->length > 0) {
                                schemaString.AddCr();
                            }
                            schemaString += doc->GetErrorMsg();   // 0x0058e300; CXStr::operator+=(const CXStr&) 0x005770d0
                            if (doc->ErrorMsg.rep) doc->ErrorMsg.FreeRep(doc->ErrorMsg.rep);
                            doc->ErrorMsg.rep = 0;
                        }
                        vo->ClassIdx = itemIndex;
                        vo->ClassName = elementData->Name;   // CXStr::operator=(const CXStr&) 0x00576140
                        vo->ItemIdx = count;
                        vo->ItemName = doc->GetAttrValueStr(CXStr("item"));   // 0x0058c030; CXStr::operator= 0x00576140; 0x0062acbc
                        {
                            CXMLData* ud = dataPtr->Data;
                            CXStr elementName = ud->ClassName;
                            elementName += (char)0x3a;   // CXStr::operator+=(char) 0x00577430
                            CXMLData* ud2 = dataPtr->Data;
                            elementName += ud2->ItemName;   // CXStr::operator+=(const CXStr&) 0x005770d0
                            this->ItemHash.Insert(elementName, CXMLDataPtr(*dataPtr));   // 0x005aaf40
                            this->AddToSuperType(elementData->SuperType, CXMLDataPtr(dataPtr));   // 0x005a9e60
                            dataPtr->IsLeaf = 1;
                            count = newCount;
                        }
                        } else {
                            doc->SetErrorMsgAtCursor(CXStr("Rebuild Generated .cpp .h"));   // 0x0058e810; 0x0062b5e0
                            return 0;
                        }
                    }
                }
            }
            ++itemIndex;
        }
    }
    IndexAll();                                       // slot 10
    if (hasSchema) {
        xmlDocument->SetErrorMsg(schemaString);       // 0x0058e2a0
    }
    return (char)(hasSchema == 0);
}
#pragma optimize("", on)
