// CSidlManager::CSidlManager (0x00596850) -- its members' ctors (the arrays', the four name hashes' (out of line), the
// parameter manager's and the document's (inline)); the vtable last
// Left on purpose: this file declares its own
// CXMLParamManager / CXMLSOMSchema / CXMLSOMDocumentBase / CXMLSOMDocument / CSidlManager (CHashCXStrInt32 / CXMLDataManager /
// CXMLSOMNodePtr / CXMLSOMCursor / CXMLSOMNode / CXMLSOMSimpleType are the headers' since) with the real names (their symbols agree with the shared headers'), because the original
// inlines the document's and the schema's ctors here while the shared headers declare the schema's out of line. Its vtable
// stores also make this file emit the scalar deleting dtors 0x00596f40 (CSidlManager), 0x00596f20 (CXMLParamManager) and
// 0x005969f0 (CXMLSOMDocument), and ArrayClass2's page-size init 0x00592840 for the document's three element types
#include "CXStr.h"
#include "ArrayClass.h"
#pragma optimize("t", on)
#include "ArrayClass2.h"   // (kept-copy check): after the pragma, as in the producer 0x005b2b80, so the ~ArrayClass2<CXMLSOMCursor> copy this file emits takes the binary's form (0x005922d0, Reset inlined)
class CUITextureInfo; class CButtonDrawTemplate; class CScrollbarTemplate; class CSliderDrawTemplate; class CXWndDrawTemplate;
class CTextureAnimation; class CTAFrameDraw; class CScreenPieceTemplate; class CXMLData; class CXMLDataPtr;
class CXMLSOMNode; class CXMLSOMCursor; class CXMLSOMSimpleType; class CXMLSOMElementType;
#include "CHashCXStrInt32.h"   // the real class
#include "CXMLDataPtr.h"
#include "HashCXStrElement.h"
#include "CXMLDataManager.h"   // the real class
class CXMLParamManager : public CXMLDataManager {
public:
    virtual ~CXMLParamManager();                                // 0x00596c10
    virtual CXMLData* AllocPtr(CXMLDataPtr& ptr, int type, const CXMLData* src);   // 0x00596ed0
    virtual bool XMLDataCopy(CXMLData* dst, CXMLData* src);     // 0x00596f00
};
#include "CXMLSOMNodePtr.h"   // the real class
#include "CXMLSOMCursor.h"   // the real class
// Left on purpose (measured): this file's own CXMLSOMSchema, with the members it uses named as CXMLSOMSchema.h; with CXMLSOMSchema.h in its place the object's first code section is 400 bytes, not 416.
class CXMLSOMSchema {
public:
    ~CXMLSOMSchema();                                           // 0x0058e3d0
    ArrayClass2<CXMLSOMSimpleType>  SimpleTypes;
    ArrayClass2<CXMLSOMElementType> ElementTypes;
};
// Left on purpose (measured): this file's own CXMLSOMDocumentBase, with the members it uses named as CXMLSOMDocumentBase.h; with CXMLSOMDocumentBase.h in its place the file does not compile (C2011: 'CXMLSOMSchema': 'class' type redefinition).
class CXMLSOMDocumentBase {
public:
    virtual ~CXMLSOMDocumentBase();                             // 0x0058e0b0
    CXMLSOMNodePtr             Root;
    ArrayClass2<CXMLSOMCursor> CursorStack;
    ArrayClass2<CXMLSOMCursor> Unknown24;
    CXMLSOMSchema              Schema;
    char                        Unknown78;
    CXStr                      ErrorMsg;
    CXStr                      Unknown80;
    CXStr                      Unknown84;
    CXStr                      Unknown88;
    CXStr                      Unknown8C;
};
// Left on purpose (measured): this file's own CXMLSOMDocument, with the members it uses named as CXMLSOMDocument.h; with CXMLSOMDocument.h in its place the file does not compile (C2011: 'CXMLSOMSchema': 'class' type redefinition).
class CXMLSOMDocument : public CXMLSOMDocumentBase {
public:
    CXMLSOMDocument() { DataManager = 0; }
    virtual ~CXMLSOMDocument();                                 // 0x00596a10
    CXMLDataManager* DataManager;
};
// Left on purpose: CSidlManager -- one of this file's own classes (the note at the top): CSidlManager.h includes
// CXMLSOMDocument.h, and through CXMLSOMDocumentBase.h CXMLSOMSchema.h, which declares the schema's ctor out of line (0x0058e360);
// here it is inline, as eqgame has it.
class CSidlManager {
public:
    CSidlManager();                                             // 0x00596850
    virtual ~CSidlManager();                                    // 0x00596f60
    int                               ScreenPieceClassIds[4];
    ArrayClass<CUITextureInfo*>       Textures;
    ArrayClass<CButtonDrawTemplate*>  ButtonDrawTemplates;
    ArrayClass<CScrollbarTemplate*>   ScrollbarTemplates;
    ArrayClass<CSliderDrawTemplate*>  SliderDrawTemplates;
    ArrayClass<CXStr>                 ScreenNames;
    ArrayClass<CXWndDrawTemplate*>    WindowDrawTemplates;
    CHashCXStrInt32                   WindowDrawTemplateNames;
    ArrayClass<CTextureAnimation*>    Animations;
    CHashCXStrInt32                   AnimationNames;
    ArrayClass<CTAFrameDraw*>         FrameDraws;
    CHashCXStrInt32                   FrameDrawNames;
    ArrayClass<CScreenPieceTemplate*> ScreenPieceTemplates;
    CHashCXStrInt32                   ScreenPieceTemplateNames;
    CXMLParamManager                  Params;
    CXMLSOMDocument                   Document;
};

// (class B row 0x00596a10): the document's dtor chain inline here, as in ~CSidlManager's file (0x00596f60),
// so VC6 makes ~CXMLSOMDocument's out-of-line copy (eqgame 0x00596a10) right after this file's ??_GCXMLSOMDocument
class CXMLSOMNodePtr;
#include "CXMLSOMNode.h"   // the real class
#include "CXMLSOMSimpleType.h"   // the real class
inline CXMLSOMNodePtr::~CXMLSOMNodePtr()   // 0x004023b4
{
    CXMLSOMNode* a = Node;
    if (a) {
        a->RefCount -= 1;
        CXMLSOMNode* b = Node;
        if (b->RefCount <= 0 && b) {
            b->CXMLSOMNode::~CXMLSOMNode();     // 0x004023da
            CXMLSOMNode::operator delete(b);                    // 0x00591c40
        }
    }
}
inline CXMLSOMSchema::~CXMLSOMSchema() {}               // 0x0058e3d0
inline CXMLSOMDocumentBase::~CXMLSOMDocumentBase() {}   // 0x0058e0b0
inline CXMLSOMDocument::~CXMLSOMDocument() {}           // 0x00596a10

CSidlManager::CSidlManager()   // 0x00596850
{
}
