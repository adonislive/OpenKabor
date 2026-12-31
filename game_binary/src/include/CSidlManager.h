// CSidlManager.h -- shared class header.
// The SIDL (UI description) manager: loads the XML, keeps the textures, draw templates, animations, frame draws and screen
// piece templates by name. One virtual: the dtor (vtable 0x005eb004, one slot: the scalar deleting dtor 0x00596f40); `new
// 0x21c` in CXWndManager 0x0059dcf0; the instance pointer is the global 0x00809dbc. Members, signatures (return types,
// const, static) from MMOBUGS (EQClasses.h) and the Mac / PPC symbols; the data members' types from the ctor 0x00596850, the dtor
// 0x00596f60, DeleteContents 0x005975a0 and the Find* members, the arrays' element types from the PPC's ArrayClass dtors.
#ifndef CSIDLMANAGER_H
#define CSIDLMANAGER_H

#include "CXStr.h"
#include "ArrayClass.h"
#include "CHashCXStrInt32.h"
#include "CXMLParamManager.h"
#include "CXMLSOMDocument.h"

class CUITextureInfo;
class CButtonDrawTemplate;
class CScrollbarTemplate;
class CSliderDrawTemplate;
class CXWndDrawTemplate;
class CTextureAnimation;
class CTAFrameDraw;
class CScreenPieceTemplate;
class CGaugeDrawTemplate;
class CSpellGemDrawTemplate;
class CControlTemplate;
class CXWnd;
struct CXPoint;
struct CXRect;
struct CXSize;
class CParamButtonDrawTemplate;
class CParamGaugeDrawTemplate;
class CParamScrollbarDrawTemplate;
class CParamSliderDrawTemplate;
class CParamSpellGemDrawTemplate;
class CParamFrameTemplate;
class CParamUi2DAnimation;
class CParamWindowDrawTemplate;
class CParamScreenPiece;
class CParamPoint;
class CParamSize;
class CParamRGB;

class CSidlManager {                                            // vtable 0x005eb004
public:
    CSidlManager();                                             // 0x00596850
    virtual ~CSidlManager();                                    // 0x00596f60; slot 0: the scalar deleting dtor 0x00596f40

    void LoadSidl(CXStr file, CXStr dir, CXStr skin);           // 0x005992c0
    void DeleteContents();                                      // 0x005975a0
    CXWnd* CreateXWndFromTemplate(CXWnd* parent, CControlTemplate* tmpl);   // 0x0059bc40

    CButtonDrawTemplate GetButtonDrawTemplateFromParamButtonDrawTemplate(const CParamButtonDrawTemplate& p) const;    // 0x00597220
    CGaugeDrawTemplate GetGaugeDrawTemplateFromParamGaugeDrawTemplate(const CParamGaugeDrawTemplate& p) const;        // 0x005973a0
    CSpellGemDrawTemplate GetSpellGemDrawTemplateFromParamSpellGemDrawTemplate(const CParamSpellGemDrawTemplate& p) const;   // 0x005974c0
    CTextureAnimation CreateTextureAnimationFromSidlAnimation(const CParamUi2DAnimation* p) const;                 // 0x00599910
    CTAFrameDraw CreateTAFrameDrawFromSidlFrame(const CParamFrameTemplate* p) const;                                // 0x00599c60
    CScrollbarTemplate GetScrollbarTemplateFromParamScrollbarTemplate(const CParamScrollbarDrawTemplate& p) const;  // 0x00599eb0
    CSliderDrawTemplate GetSliderDrawTemplateFromParamSliderDrawTemplate(const CParamSliderDrawTemplate& p) const;  // 0x0059a330
    CXWndDrawTemplate CreateDrawTemplateFromParamWindowDrawTemplate(const CParamWindowDrawTemplate* p) const;       // 0x0059a5a0
    CScreenPieceTemplate* CreateScreenPieceTemplateFromParamScreenPiece(const CParamScreenPiece* p) const;          // 0x0059ad90

    CXStr GetParsingErrorMsg() const;                           // 0x0059b1f0
    int   GetScreenPieceEnum(CScreenPieceTemplate* tmpl) const; // 0x0059b220 (MMOBUGS: enum EStaticScreenPieceClasses; its values not modelled)
    CTextureAnimation*    FindAnimation(unsigned int id) const;             // 0x0059b270
    CTextureAnimation*    FindAnimation(CXStr name) const;                  // 0x0059b290
    CTAFrameDraw*         FindFrameDraw(unsigned int id) const;             // 0x0059b320
    CXWndDrawTemplate*    FindDrawTemplate(unsigned int id) const;          // 0x0059b340
    CXWndDrawTemplate*    FindDrawTemplate(CXStr name) const;               // 0x0059b360
    CScreenPieceTemplate* FindScreenPieceTemplate(unsigned int id) const;   // 0x0059b3f0
    CScreenPieceTemplate* FindScreenPieceTemplate(CXStr name) const;        // 0x0059b410
    CUITextureInfo*       FindTexture(CXStr name) const;                    // 0x0059b8e0
    CUITextureInfo*       FindTexture(unsigned int id) const;               // 0x0059b9e0
    CButtonDrawTemplate*  FindButtonDrawTemplate(unsigned int id) const;    // 0x0059ba50
    CSliderDrawTemplate*  FindSliderDrawTemplate(CXStr name) const;         // 0x0059bae0
    CSliderDrawTemplate*  FindSliderDrawTemplate(unsigned int id) const;    // 0x0059bbd0
    void AddAnimationInOrder(CTextureAnimation* anim);          // 0x0059b600
    void AddDrawTemplateInOrder(CXWndDrawTemplate* tmpl);       // 0x0059b6b0
    void AddTAFrameDrawInOrder(CTAFrameDraw* frame);            // 0x0059b780
    void AddScreenPieceTemplateInOrder(CScreenPieceTemplate* tmpl);   // 0x0059b830

    static CXPoint __cdecl GetPointFromParamPoint(const CParamPoint& p);                          // 0x00597180
    static CXRect __cdecl GetRectFromParamPointSize(const CParamPoint& p, const CParamSize& s);   // 0x005971a0
    static CXSize __cdecl GetSizeFromParamSize(const CParamSize& s);                              // 0x00597180 (MMOBUGS; same code as GetPointFromParamPoint: folded)
    static unsigned long __cdecl GetD3DCOLOR(const CParamRGB& rgb);                               // 0x005971f0
    static CXStr __cdecl TranslateString(CXStr s);                                                // 0x0059cbf0
protected:
    void* FindObject(const ArrayClass<void*>* arr, const CHashCXStrInt32& hash, unsigned int id) const;   // 0x0059b4a0
    void* FindObject(const ArrayClass<void*>* arr, const CHashCXStrInt32& hash, CXStr name) const;        // 0x0059b520 (PPC)
public:
    int                               ScreenPieceClassIds[4];   // +0x004 LoadSidl stores 0x13, 0x12, 0x11, 0x10 (StaticHeader, StaticFrame, StaticText, StaticAnimation); GetScreenPieceEnum returns the index
    ArrayClass<CUITextureInfo*>       Textures;               // +0x014 the textures
    ArrayClass<CButtonDrawTemplate*>  ButtonDrawTemplates;               // +0x024 the button draw templates
    ArrayClass<CScrollbarTemplate*>   ScrollbarTemplates;               // +0x034 the scrollbar templates
    ArrayClass<CSliderDrawTemplate*>  SliderDrawTemplates;               // +0x044 the slider draw templates
    ArrayClass<CXStr>                 ScreenNames;               // +0x054 LoadSidl: the item name of every XML class 0x22 (Screen) entry
    ArrayClass<CXWndDrawTemplate*>    WindowDrawTemplates;               // +0x064 the window draw templates
    CHashCXStrInt32                   WindowDrawTemplateNames;               // +0x074 their names
    ArrayClass<CTextureAnimation*>    Animations;               // +0x090 the animations
    CHashCXStrInt32                   AnimationNames;               // +0x0A0 their names
    ArrayClass<CTAFrameDraw*>         FrameDraws;               // +0x0BC the frame draws
    CHashCXStrInt32                   FrameDrawNames;               // +0x0CC their names
    ArrayClass<CScreenPieceTemplate*> ScreenPieceTemplates;               // +0x0E8 the screen piece templates
    CHashCXStrInt32                   ScreenPieceTemplateNames;               // +0x0F8 their names
    CXMLParamManager                  Params;               // +0x114 the parameters
    CXMLSOMDocument                   Document;               // +0x188 the document
};                                                              // 0x21C bytes

// The SIDL manager: the CXWndManager constructor 0x0059dcf0 news it here (MMOBUGS pinstCSidlManager at the same
// address). An alias, so the link name stays g_0x00809dbc.
#define g_pSidlManager g_0x00809dbc   // 0x00809dbc

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" CSidlManager* g_0x00809dbc;   // g_pSidlManager

#endif // CSIDLMANAGER_H
