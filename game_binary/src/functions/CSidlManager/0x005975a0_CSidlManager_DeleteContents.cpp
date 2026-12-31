// Left on purpose: CScrollbarTemplate and CXWndDrawTemplate are declared here with only their out-of-line dtors
// (0x00570b10, 0x00570c10), which the element wrappers below call: CScrollbarTemplate.h defines that dtor inline (its two dead
// reads), and CXWndDrawTemplate.h brings CScrollbarTemplate.h in, so neither header is included here.
class CScrollbarTemplate { public: ~CScrollbarTemplate(); };   // definer's destructor (??1CScrollbarTemplate@@QAE@XZ; 0x00570b10)
class CXWndDrawTemplate { public: ~CXWndDrawTemplate(); };   // definer's destructor (??1CXWndDrawTemplate@@QAE@XZ) -- left on purpose, see above
struct CUITextureInfo { ~CUITextureInfo(); };   // left on purpose: CUITextureInfo.h keeps the destructor implicit (an explicit one there moves CTrackingWnd 0x00437f45, see CListWnd/0x00578a60), so this file declares the out-of-line ??1CUITextureInfo@@QAE@XZ (0x004043e4) it calls
struct ArrayRes_t { void clearArrayResources(); };   // 0x005705e0; definer's declaration (?clearArrayResources@ArrayRes_t@@QAEXXZ)
struct FreeArray_t { void FreeArray(); };   // 0x0059cea0; definer's declaration (?FreeArray@FreeArray_t@@QAEXXZ)
// 0x005975a0 CSidlManager::DeleteContents (Mac, MMOBUGS EQClasses.h:3997 DeleteContents()): deletes every animation, texture, button
// draw template, scrollbar template, frame draw, window draw template and screen piece template (the slider draw templates are left)
// and frees each array, empties the four name hashes (CHashCXStrInt32::Reset 0x005adec0) and frees the screen names; LoadSidl
// 0x005992c0 and ~CSidlManager 0x00596f60 call it

void __cdecl operator delete(void* p);

#pragma optimize("t", on)

#include "CXStr.h"
// Left on purpose (measured): CTextureAnimation is declared here with its virtual dtor (slot 0) only: CTextureAnimation.h includes
// CUITextureInfo.h, and with it included (alone) the file does not compile (C2011, 'CUITextureInfo' : 'struct' type redefinition) beside its own
// CUITextureInfo declaration above, which keeps that class's dtor out of line. (CScreenPieceTemplate.h is included below: it compiles to the same code.)
class CTextureAnimation { public: virtual ~CTextureAnimation(); };       // definer's declaration (CTextureAnimation.h: its virtual dtor, slot 0)

// Left on purpose (measured): ButtonDrawTemplates' and FrameDraws' elements are deleted through these wrappers, whose dtor is
// CXStr::Empty on the element's first member (its name); as plain CXStr elements the object is not the same.
struct ButtonDrawTemplateDel { ~ButtonDrawTemplateDel() { ((CXStr*)this)->Empty(); } };
struct FrameDrawDel { ~FrameDrawDel() { ((CXStr*)this)->Empty(); } };

#include "ArrayClass.h"

// The array clear DeleteContents expands for each of CSidlManager's pointer arrays (free the data, zero data / alloc / count):
// ArrayClass.h has no such member, so it is written here once, on ArrayClass<T>'s own fields.
template<class T> inline void FreePointerArray(ArrayClass<T>& a)
{
    T* p = a.data;
    if (p) operator delete(p);
    a.data = 0;
    a.alloc = 0;
    a.count = 0;
}

#include "CSidlManager.h"
#include "CScreenPieceTemplate.h"
void CSidlManager::DeleteContents()   // 0x005975a0
{
    int i;

    for (i = 0; i < Animations.count; i++) {
        CTextureAnimation* e = Animations[i];
        if (e) delete e;   // its virtual deleting dtor (slot 0)
    }
    FreePointerArray(Animations);
    AnimationNames.Reset();   // 0x005adec0

    for (i = 0; i < Textures.count; i++) {
        CUITextureInfo* e = Textures[i];
        if (e) delete e;
    }
    FreePointerArray(Textures);

    for (i = 0; i < ButtonDrawTemplates.count; i++) {
        ButtonDrawTemplateDel* e = (ButtonDrawTemplateDel*)ButtonDrawTemplates[i];   // its delete wrapper (see ButtonDrawTemplateDel)
        if (e) delete e;
    }
    FreePointerArray(ButtonDrawTemplates);

    for (i = 0; i < ScrollbarTemplates.count; i++) {
        CScrollbarTemplate* e = ScrollbarTemplates[i];
        if (e) delete e;
    }
    FreePointerArray(ScrollbarTemplates);

    for (i = 0; i < FrameDraws.count; i++) {
        FrameDrawDel* e = (FrameDrawDel*)FrameDraws[i];   // its delete wrapper (see FrameDrawDel)
        if (e) delete e;
    }
    FreePointerArray(FrameDraws);
    FrameDrawNames.Reset();   // 0x005adec0

    for (i = 0; i < WindowDrawTemplates.count; i++) {
        CXWndDrawTemplate* e = WindowDrawTemplates[i];
        if (e) delete e;
    }
    FreePointerArray(WindowDrawTemplates);
    WindowDrawTemplateNames.Reset();   // 0x005adec0

    for (i = 0; i < ScreenPieceTemplates.count; i++) {
        CScreenPieceTemplate* e = ScreenPieceTemplates[i];
        if (e) delete e;   // its virtual deleting dtor (slot 0)
    }
    ((ArrayRes_t*)&ScreenPieceTemplates)->clearArrayResources();   // 0x005705e0
    ScreenPieceTemplateNames.Reset();   // 0x005adec0

    ((FreeArray_t*)&ScreenNames)->FreeArray();   // 0x0059cea0
}