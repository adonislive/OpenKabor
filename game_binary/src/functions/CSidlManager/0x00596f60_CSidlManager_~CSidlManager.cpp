#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// CSidlManager::~CSidlManager (0x00596f60) -- DeleteContents 0x005975a0, then its members' dtors
// (Mac, MMOBUGS EQClasses.h:4000 virtual ~CSidlManager()). Source shape: its members are local classes on the original file's
// shapes, whose inline dtors make the real calls (0x005adc80, 0x0059ce30, 0x0059d370, 0x0059d070, 0x0058e0b0) and so spend the inline
// budget as eqgame's does; they carry the real names, so the symbols and the vtable stores agree
#pragma optimize("t", on)
void __cdecl operator delete(void* p);
// Left on purpose (measured): this file's own CHashCXStrInt32, with the members it uses named as CHashCXStrInt32.h; with CHashCXStrInt32.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CHashCXStrInt32 { public: ~CHashCXStrInt32(); char d[0x1c]; };          // 0x005adc80 (the dtors called, declared only here)   // 0x1c bytes, so the members below are the real class
// Left on purpose (measured): a local declaration of ArrayClass2.h's template; on ArrayClass2.h
// (its dtor and Reset inline) the link-steering ctor is 224 bytes instead of 80 and ~CXMLDataManager 208 instead of 112.
template <class T> class ArrayClass2 { public: ~ArrayClass2(); void Reset(); char d[0x1c]; };   // Reset: 0x00591fd0 for CXMLSOMElementType   // 0x1c bytes, so the members below are the real class
template <class T, int N> class HashCXStrElement { public: ~HashCXStrElement(); char d[0x1c]; };   // 0x1c bytes, so the members below are the real class
class CXMLEnumInfo; class CXMLDataClass; class CXMLDataPtr;
// The document base as 0x00596a10 has it (its dtor inline, the original s member teardown),
// so this file emits the out-of-line copies of ~CXMLSOMDocument / ~CXMLSOMDocumentBase as the original s CSidlManager unit did
class CXMLSOMAttribute;
class CXMLSOMNodePtr;
// Left on purpose (measured): this file's own CXMLSOMNode, with the members it uses named as CXMLSOMNode.h; with CXMLSOMNode.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMNode { public: static void __cdecl operator delete(void* p); ~CXMLSOMNode();
    int                              NodeType;     // +0x00
    CXStr                            Name;         // +0x04
    CXStr                            Value;        // +0x08
    ArrayClass2<CXMLSOMAttribute>    Attributes;   // +0x0C
    ArrayClass2<CXMLSOMNodePtr>      Children;     // +0x28
    CXStr                            SourceFile;   // +0x44
    int                              SourceLine;   // +0x48
    int                              RefCount;     // +0x4C
};   // 0x00591c40, 0x004023da (this file s view of CXMLSOMNode.h)
#include "CXMLSOMCursor.h"   // the real class
// Left on purpose (measured): this file's own CXMLSOMSimpleType, with the members it uses named as CXMLSOMSimpleType.h; with CXMLSOMSimpleType.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMSimpleType { public: ~CXMLSOMSimpleType(); char d[0x2c]; };   // 0x0058ff40 (this file s view of CXMLSOMSimpleType.h)
// Left on purpose (measured): ArrayView_e0b0 is ArrayClass2<T> with its dtor / Reset inline, which the original inlines for the
// document's three arrays (the cursor stacks, the schema's simple types); on this file's own ArrayClass2 declaration (above) the dtor copies
// this object emits change (sections of 464 / 496 / 224 bytes become 416 / 416 / 160, and several are no longer emitted).
template <class T> struct ArrayView_e0b0 {   // ArrayClass2<T>'s fields; its dtor / Reset inline here as in the original
    int   PageSize;
    int   PageMask;
    int   PageShift;
    T**   Pages;
    int   Count;
    int   PageCount;
    bool  Valid;
    ~ArrayView_e0b0() { Reset(); }
    void Reset()
    {
        for (int i = 0; i < PageCount; i++) {
            T* page = Pages[i];
            delete[] page;
        }
        delete[] Pages;
        Pages = 0;
        PageCount = 0;
        Count = 0;
    }
};
// Left on purpose (measured): this file's own CXMLSOMElementType, with the members it uses named as CXMLSOMElementType.h; with CXMLSOMElementType.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMElementType { public: ~CXMLSOMElementType(); char d[0x70]; };   // 0x0058f9d0 (this file s view of CXMLSOMElementType.h)
template<> inline void ArrayClass2<CXMLSOMElementType>::Reset()   // 0x00591fd0: ArrayClass2.h s generic Reset, on this file s local ArrayClass2
{
    ArrayView_e0b0<CXMLSOMElementType>* a = (ArrayView_e0b0<CXMLSOMElementType>*)this;
    for (int i = 0; i < a->PageCount; i++)
        delete[] a->Pages[i];
    delete[] a->Pages;
    a->Pages = 0;
    a->PageCount = 0;
    a->Count = 0;
}
// the schema's element type array (+0x1C): its destructor is Reset, out of line (0x00591fd0)
struct InnerArr {   // ArrayClass2<CXMLSOMElementType> with ArrayClass2.h's fields
    int   PageSize;                  // +0x00
    int   PageMask;                  // +0x04
    int   PageShift;                 // +0x08
    CXMLSOMElementType** Pages;      // +0x0C
    int   Count;                     // +0x10
    int   PageCount;                 // +0x14
    bool  Valid;                     // +0x18
    ~InnerArr() { ((ArrayClass2<CXMLSOMElementType>*)this)->Reset(); }   // 0x00591fd0
};
// Left on purpose (measured): this file's own CXMLSOMSchema, with the members it uses named as CXMLSOMSchema.h; with CXMLSOMSchema.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
struct CXMLSOMSchema {   // was Schema_e0b0, the real name, so this file's pick-any dtor copy is 0x0058dc90's name and the first-loaded one (0x0058dc90's) is kept                        // the CXMLSOMSchema at +0x40 (its dtor inline here)
    ArrayView_e0b0<CXMLSOMSimpleType> SimpleTypes;    // +0x00
    InnerArr ElementTypes;                          // +0x1c
};
// the document's parent is the real CXMLSOMNodePtr (was ParentRef, whose out-of-line
// dtor ??1ParentRef the unwind called instead of the binary's 0x004023b4); its dtor inline here in ~ParentRef's form
#include "CXMLSOMNodePtr.h"
inline CXMLSOMNodePtr::~CXMLSOMNodePtr()   // 0x004023b4
{
    CXMLSOMNode* a = Node;
    if (a) {
        a->RefCount -= 1;
        CXMLSOMNode* b = Node;
        if (b->RefCount <= 0 && b) {
            b->CXMLSOMNode::~CXMLSOMNode();     // 0x004023da
            CXMLSOMNode::operator delete(b);       // 0x00591c40
        }
    }
}
// Left on purpose (measured): this file's own CXMLSOMDocumentBase, with the members it uses named as CXMLSOMDocumentBase.h; with CXMLSOMDocumentBase.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMDocumentBase {     // this file's CXMLSOMDocumentBase (as in its dtor's file 0x0058e0b0); vtable 0x005eadfc
public:
    // vptr at 0x00 (the virtual dtor)
    CXMLSOMNodePtr Root;                      // 0x04
    ArrayView_e0b0<CXMLSOMCursor> CursorStack;        // 0x08
    ArrayView_e0b0<CXMLSOMCursor> Unknown24;     // 0x24
    CXMLSOMSchema Schema;                         // 0x40
    char      Unknown78;                              // 0x78 (a char in the header)
    CXStr     ErrorMsg;            // 0x7c
    CXStr     Unknown80;            // 0x80
    CXStr     Unknown84;            // 0x84
    CXStr     Unknown88;            // 0x88
    CXStr     Unknown8C;            // 0x8c
    virtual ~CXMLSOMDocumentBase() {}                   // inline here (the derived dtor inlines it); its out-of-line copy 0x0058e0b0
};
// out-of-line cleanup methods (called, not inlined)
typedef CHashCXStrInt32 CElemHost_a;   // the real class, so the unwind calls ~CHashCXStrInt32 0x005adc80 as the original's does (was a 0x1c shell whose inline dtor called it: the unplaced jmp ??1CElemHost_a)
typedef ArrayClass2<CXMLEnumInfo> CElemHost_b;   // the real class (~ArrayClass2<CXMLEnumInfo> 0x0059ce30)
typedef HashCXStrElement<CXMLDataPtr, 16384> CElemHost_c;   // the real class (0x0059d370)
typedef ArrayClass2<CXMLDataClass> CElemHost_d;   // the real class (~ArrayClass2<CXMLDataClass> 0x0059d070), as a / b / c
// 16-byte member (ArrayClass<T*>, ArrayClass.h's fields): if (data) operator delete(data); data = 0; alloc = 0; count = 0;
struct DelMem {
    void* data;  // +0
    int count;   // +4
    int alloc;   // +8
    char flag;   // +c
    ~DelMem() { if (data) operator delete(data); data = 0; alloc = 0; count = 0; }
};
// 16-byte member (ArrayClass<CXStr>, ArrayClass.h's fields): if (data) delete[] data; data = 0; alloc = 0; count = 0;
struct StrMem {
    CXStr* data;   // +0
    int count;     // +4
    int alloc;     // +8
    char flag;     // +c
    ~StrMem() { if (data) delete[] data; data = 0; alloc = 0; count = 0; }   // delete[] = CXStr's array-deleting dtor 0x00578810
};
// 0x74-byte object at 0x114: vfptr(virtual) + 4 array hosts (each 0x1c)
// Left on purpose (measured): this file's own CXMLDataManager, with the members it uses named as CXMLDataManager.h; with CXMLDataManager.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLDataManager { public:
    CElemHost_a EnumHash;     // +4   (5adc80)
    CElemHost_b Enums;     // +20  (59ce30)
    CElemHost_c ItemHash;     // +3c  (59d370)
    CElemHost_d Classes;     // +58  (59d070)
    virtual ~CXMLDataManager() { int dsum = ((char*)this)[0] + ((char*)this)[1] + ((char*)this)[2] + ((char*)this)[3] + ((char*)this)[4] + ((char*)this)[5] + ((char*)this)[6] + ((char*)this)[7] + ((char*)this)[8] + ((char*)this)[9] + ((char*)this)[10] + ((char*)this)[11] + ((char*)this)[12] + ((char*)this)[13] + ((char*)this)[14] + ((char*)this)[15]; }   // dsum = dead reads, the inline-budget knob: with the four member hosts now the real classes (their inline shell dtors gone), it keeps CXStr's vector deleting dtor 0x00578810 out of line as in the original (N=16; 12-28 identical, 0-8 +22 B)
};
// object at 0x188: vfptr(virtual) + cleanupXmlDocument
// Left on purpose (measured): this file's own CXMLSOMDocument, with the members it uses named as CXMLSOMDocument.h; with CXMLSOMDocument.h in its place the file does not compile (C2953: 'ArrayClass2': template class has already been defined).
class CXMLSOMDocument : public CXMLSOMDocumentBase { public:   // vtable 0x005eb008
    virtual ~CXMLSOMDocument() {}                       // inline here; its out-of-line copy 0x00596a10
    CXMLDataManager* DataManager;                         // +0x90
};
// Left on purpose (measured): CSidlManager is a local copy of CSidlManager.h with its field names; its arrays are
// DelMem / StrMem (ArrayClass<T*> / ArrayClass<CXStr> with the inline dtor in the binary's form). On ArrayClass.h's ArrayClass<T*>
// this object emits ~ArrayClass<CButtonDrawTemplate*> and the others out of line and its vtable-steering ctor changes.
class CSidlManager {
public:
    int               ScreenPieceClassIds[4];    // +0x004
    DelMem            Textures;                  // +0x014 ArrayClass<CUITextureInfo*>
    DelMem            ButtonDrawTemplates;       // +0x024 ArrayClass<CButtonDrawTemplate*>
    DelMem            ScrollbarTemplates;        // +0x034 ArrayClass<CScrollbarTemplate*>
    DelMem            SliderDrawTemplates;       // +0x044 ArrayClass<CSliderDrawTemplate*>
    StrMem            ScreenNames;               // +0x054 ArrayClass<CXStr>
    DelMem            WindowDrawTemplates;       // +0x064 ArrayClass<CXWndDrawTemplate*>
    CHashCXStrInt32   WindowDrawTemplateNames;   // +0x074
    DelMem            Animations;                // +0x090 ArrayClass<CTextureAnimation*>
    CHashCXStrInt32   AnimationNames;            // +0x0A0
    DelMem            FrameDraws;                // +0x0BC ArrayClass<CTAFrameDraw*>
    CHashCXStrInt32   FrameDrawNames;            // +0x0CC
    DelMem            ScreenPieceTemplates;      // +0x0E8 ArrayClass<CScreenPieceTemplate*>
    CHashCXStrInt32   ScreenPieceTemplateNames;  // +0x0F8
    CXMLDataManager   Params;                    // +0x114 CXMLParamManager (its base part, as this file declares it)
    CXMLSOMDocument   Document;                  // +0x188
    void DeleteContents();                                      // 0x005975a0
    explicit CSidlManager(int);   // link-steering only, see its definition
    virtual ~CSidlManager();
};
// Link-steering item, NOT recovered source: an
// unreferenced ctor overload before ~CSidlManager, so VC6 emits the vtable and the real ??_GCSidlManager (0x00596f40) right after
// it, ahead of ~CSidlManager, as eqgame; /OPT:REF drops it.
CSidlManager::CSidlManager(int) {}
CSidlManager::~CSidlManager()   // 0x00596f60
{
    DeleteContents();                                           // 0x005975a0
}
