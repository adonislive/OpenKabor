#include "CXStr.h"   // first, before any optimize pragma: CXStr's out-of-line ~CXStr / copy ctor take the binary's /Os forms (CXStr checklist item 15)
// Left on purpose: the definer's declaration -- 0x004a5f41 (CTAFrameDraw/0x004a5f41_CTAFrameDraw_operator=.cpp, CTAFrameDraw's copy) is still defined on Props2_impl under that link name (name_va.txt), so the call goes through it.
struct Props2_impl { Props2_impl* CopyFrom(Props2_impl* src); };   // 0x004a5f41; definer's declaration (?CopyFrom@Props2_impl@@QAEPAU1@PAU1@@Z)
// 0x0059a5a0 CSidlManager::CreateDrawTemplateFromParamWindowDrawTemplate (MMOBUGS EQClasses.h:3984 and Mac:
// CreateDrawTemplateFromParamWindowDrawTemplate(const CParamWindowDrawTemplate*) const): the window draw template: the parameter's
// name, its three buttons (0x00597220), border and titlebar (0x00599c60), both scrollbars (0x00599eb0) and the background texture
// (FindTexture 0x0059b9e0, when found); returned by value (CXWndDrawTemplate's copy constructor 0x0059aad0)

#pragma optimize("t", on)

extern "C" const char g_0x0062ffe0;  // EmptyString global

class CXStr;

// ---- CXStr: refcounted string ----

// ---- CButtonDrawTemplate, which 0x00597220 returns ----
// Left on purpose (measured): CButtonDrawTemplate is a local copy (nothrow ctor, inline operator=); on
// CButtonDrawTemplate.h this function compiles to 1168 bytes instead of its 1136.
class CButtonDrawTemplate { public:   // the definer's class (0x00597220 returns it: was struct ColorScheme)
    CXStr Name;     // +0x00
    int Normal, Pressed, Flyby, Disabled, PressedFlyby, NormalDecal, PressedDecal, FlybyDecal, DisabledDecal, PressedFlybyDecal;  // +0x04..+0x28
    CButtonDrawTemplate() throw();  // 0x00570ac0 initializeStringArray (nothrow: no EH state, state 3->7 jump)
    void operator=(const CButtonDrawTemplate& o) {
        Name = o.Name;
        Normal = o.Normal; Pressed = o.Pressed; Flyby = o.Flyby; Disabled = o.Disabled; PressedFlyby = o.PressedFlyby;
        NormalDecal = o.NormalDecal; PressedDecal = o.PressedDecal; FlybyDecal = o.FlybyDecal; DisabledDecal = o.DisabledDecal; PressedFlybyDecal = o.PressedFlybyDecal;
    }
};

// Left on purpose: the definer's declaration -- 0x00570aa0 (CUITextureInfo/0x00570aa0_CUITextureInfo_CUITextureInfo1.cpp) is still defined on ObjState_t under that link name (name_va.txt), so the call goes through it.
struct ObjState_t {   // definer's declaration (?InitTextureInfo@ObjState_t@@QAEPAU1@XZ)
    ObjState_t* InitTextureInfo();   // 0x00570aa0
};
// Left on purpose: the definer's declaration -- 0x005967c0 (CUITextureInfo/0x005967c0_CUITextureInfo_operator=.cpp) is still defined on ObjProp_t under that link name (name_va.txt), so the call goes through it.
struct ObjProp_t {   // definer's declaration (?copyObjectProperties@ObjProp_t@@QAEPAU1@PAU1@@Z)
    ObjProp_t* copyObjectProperties(ObjProp_t* src);   // 0x005967c0
};
// ---- ObjState: CUITextureInfo (0x14) ----
// Left on purpose: ObjState is a local copy of CUITextureInfo (0x14 B) whose ctor calls the out-of-line default ctor 0x00570aa0 (still on ObjState_t, see its file) and whose dtor frees the name inline; CUITextureInfo.h's inline default ctor does neither.
struct ObjState {
    char pad[0x14];
    ObjState() { ((ObjState_t*)this)->InitTextureInfo(); }   // 0x00570aa0 (was init())
    ~ObjState();
};
#pragma optimize("", on)   // the dtor takes the binary's /Os form (0x004043e4, as CXStr.h's ~CXStr 0x00402247 before the pragma)
inline ObjState::~ObjState() { if (((CXStr*)(pad + 4))->rep) ((CXStr*)(pad + 4))->FreeRep(((CXStr*)(pad + 4))->rep); ((CXStr*)(pad + 4))->rep = 0; }   // 0x004043e4's code (the CXStr at +4) -- fold line in compiler_generated.txt
#pragma optimize("t", on)

// Left on purpose (measured): CScrollbarTemplate's assignment 0x004a5eba is called through the local copy's inline
// wrapper and this declaration (dedefine.txt redirects the reference to ??4CScrollbarTemplate@@QAEAAV0@ABV0@@Z); the out-of-line
// operator= declared in the local copy makes this function 1152 bytes instead of 1136.
struct DispProp {   // CScrollbarTemplate::operator= 0x004a5eba (the reference renamed in dedefine.txt)
    DispProp* CopyFrom(DispProp* src);   // 0x004a5eba
};

// Left on purpose: DisplayProps -- its ctor 0x0059aa10 is still defined on it (see the note in CSidlManager/0x0059aa10); the local
// CScrollbarTemplate copy's ctor below calls it.
struct DisplayProps {   // the definer's class (??0DisplayProps@@QAE@XZ, 0x0059aa10: CScrollbarTemplate's initializer)
    DisplayProps();
};
// ---- CScrollbarTemplate (188 bytes) ----
// Left on purpose (measured): a local copy -- CScrollbarTemplate.h includes CButtonDrawTemplate.h (see the note on CButtonDrawTemplate).
class CScrollbarTemplate { public:   // was struct CDisplay_a5a0: the definer's class (??1CScrollbarTemplate@@QAE@XZ 0x00570b10; 0x00599eb0 returns it by value)
    char pad[0xbc];
    void copy2(const void* s);  // 0x004a5f41
    CScrollbarTemplate() { ((DisplayProps*)this)->DisplayProps::DisplayProps(); }   // 0x0059aa10
    void operator=(const CScrollbarTemplate& o) {   // CScrollbarTemplate's assignment 0x004a5eba
        (((DispProp*)this)->*(void (DispProp::*)(const void*))&DispProp::CopyFrom)(&o);   // 0x004a5eba; re-typed onto the definer's current name
    }
    ~CScrollbarTemplate();                // 0x00570b10 (out-of-line)
};

#include "CTAFrameDraw.h"   // 0x00599c60's result (ctor 0x005a4e20); was a local copy (the real header, object-equal)

inline void copy2(CTAFrameDraw& d, const CTAFrameDraw& s) { ((Props2_impl*)(((CScrollbarTemplate*)&d)))->CopyFrom((Props2_impl*)(&s)); }   // 0x004a5f41 CTAFrameDraw's assignment: the titlebar frame's copy (ButtonDsp was a second name for CTAFrameDraw's ctor 0x005a4e20)

// ---- The CXWndDrawTemplate local (returned by value) ----
// Left on purpose (measured): a local copy -- CXWndDrawTemplate.h includes CButtonDrawTemplate.h (see the note on CButtonDrawTemplate).
class CXWndDrawTemplate { public:
    CXStr Name;                         // +0x00  (CXWndDrawTemplate.h's member names)
    ObjState Background;                // +0x04
    CScrollbarTemplate VScrollbar;      // +0x18
    CScrollbarTemplate HScrollbar;      // +0xd4
    CButtonDrawTemplate CloseBox;       // +0x190
    CButtonDrawTemplate MinimizeBox;    // +0x1bc
    CButtonDrawTemplate TileBox;        // +0x1e8
    CTAFrameDraw Border;                // +0x214
    CTAFrameDraw Titlebar;              // +0x25c -> 0x2a4 bytes
    CXWndDrawTemplate()
        : Border(CXStr(&g_0x0062ffe0)),
          Titlebar(CXStr(&g_0x0062ffe0)) {}
    CXWndDrawTemplate(const CXWndDrawTemplate& src);  // 0x0059aad0 (its out-of-line copy constructor)
    ~CXWndDrawTemplate();          // 0x00570c10 (out-of-line)
};

#include "CParamWindowDrawTemplate.h"   // the parameter's class
#include "CSidlManager.h"   // the factories 0x00597220 / 0x00599c60 / 0x00599eb0 / FindTexture 0x0059b9e0 / this function (the real header, object-equal)

// 0x0059a5a0
CXWndDrawTemplate CSidlManager::CreateDrawTemplateFromParamWindowDrawTemplate(const CParamWindowDrawTemplate* p) const   // 0x0059a5a0 (was the definer's own CreateSkinDefinitionFromXMLData(int))
{
    CXWndDrawTemplate skin;

    skin.Name = p->ItemName;   // state 9

    skin.CloseBox = GetButtonDrawTemplateFromParamButtonDrawTemplate(p->CloseBox);   // 0x00597220,   // state 0xa (by value + operator=)
    skin.MinimizeBox = GetButtonDrawTemplateFromParamButtonDrawTemplate(p->MinimizeBox);   // 0x00597220,   // state 0xb (by value + operator=)
    skin.TileBox = GetButtonDrawTemplateFromParamButtonDrawTemplate(p->TileBox);   // 0x00597220,   // state 0xc (by value + operator=)
    skin.Border = CreateTAFrameDrawFromSidlFrame(&p->Border);   // 0x00599c60,   // state 0xd (by value, memberwise op=)
    copy2(skin.Titlebar, CreateTAFrameDrawFromSidlFrame(&p->Titlebar));   // 0x00599c60,   // state 0xe (by value, op= = copy2)
    skin.HScrollbar = GetScrollbarTemplateFromParamScrollbarTemplate(p->HSBTemplate);   // 0x00599eb0, state 0xf (by value + operator=)
    skin.VScrollbar = GetScrollbarTemplateFromParamScrollbarTemplate(p->VSBTemplate);   // 0x00599eb0, state 0x10 (by value + operator=)

    void* os = FindTexture((unsigned int)p->Background);   // 0x0059b9e0 (was GetObjStateFromXMLId)
    if (os != 0)
        ((ObjProp_t*)&skin.Background)->copyObjectProperties((ObjProp_t*)os);   // 0x005967c0 (was ObjState::copy)

    return skin;
}
