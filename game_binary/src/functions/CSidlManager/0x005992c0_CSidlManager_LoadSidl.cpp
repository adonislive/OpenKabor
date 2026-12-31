#include "CXWndManager.h"
struct DynArr_d6e0 { void ResizeDynamicArray(int requiredSize); };   // definer's declaration (?ResizeDynamicArray@DynArr_d6e0@@QAEXH@Z): eqgame's one Assure for every 4-byte-element ArrayClass (see ArrayClass/0x0059d6e0)
// 0x005992c0 CSidlManager::LoadSidl (Mac, MMOBUGS EQClasses.h:3998 LoadSidl(CXStr, CXStr, CXStr); Zeal hooks it as LoadSidl,
// ui_manager.cpp:648): empties the manager (DeleteContents 0x005975a0), reads the UI file (CXMLSOMDocumentBase::XMLRead 0x0058da10)
// and its items (CXMLDataManager::ReadFromXMLSOM 0x005aa2c0), returning if either fails; then makes the textures, animations, frame
// draws, button, scrollbar, slider and window draw templates and the screen piece templates from the items, keeps the screen names,
// and notifies every window (CXWndManager::NotifyAllWindows 0x005a0c00 with 0x1b)
#pragma optimize("t", on)

#include "Interlocked.h"


#include "CXStr.h"
#pragma inline_depth(0)
void tu_context_005992c0(const CXStr& a) { CXStr b(a); }    // earlier function of the same source file (see 0x0058d2b0)
#pragma inline_depth()

#include "CSidlManager.h"


#include "CXMLData.h"
#include "CParamTextureInfo.h"   // a texture item's Size
#include "CXSize.h"   // the texture's size (0x00599890)


// The six factories return by value (the hidden result pointer is the new'd memory). Their result classes are the real
// headers (object-equal; were local copies laid out as the unused stand-ins TexAnim / BtnDef / ColorSch / Display /
// Slider / SkinDef, which are gone).
#include "CTextureAnimation.h"     // 0x00599910's result
#include "CTAFrameDraw.h"          // 0x00599c60's result
#include "CButtonDrawTemplate.h"   // 0x00597220's result
#include "CScrollbarTemplate.h"    // 0x00599eb0's result
#include "CSliderDrawTemplate.h"   // 0x0059a330's result
#include "CXWndDrawTemplate.h"     // 0x0059a5a0's result
extern "C" CXWndManager** g_ppCXWndManager;   // 0x00809c34; CXWnd::sm_pMgr: the address of the window manager pointer

// `self` is `this` (the define below)
#define self this

void CSidlManager::LoadSidl(CXStr xmlFilePath, CXStr uiBasePath, CXStr skinPath)   // 0x005992c0
{
    // Source shape: the members are read through `this` itself (self); a this-valued local in its place changes the code
#undef self
#define self this
    CXMLParamManager* dm;
    ((CSidlManager*)(self))->DeleteContents(); // 0x005975a0
    if (!((CXMLSOMDocumentBase*)&Document)->XMLRead(xmlFilePath, uiBasePath, skinPath))   // 0x0058da10 (CXMLSOMDocumentBase.h)
        return;
    {

        dm = &self->Params;
        if (!((CXMLDataManager*)(dm))->ReadFromXMLSOM(*(CXMLSOMDocument*)(&Document)))   // 0x005aa2c0
            return;
        {
            ScreenPieceClassIds[0] = 0x13;
            ScreenPieceClassIds[1] = 0x12;
            ScreenPieceClassIds[2] = 0x11;
            ScreenPieceClassIds[3] = 0x10;
            CXMLData* x;

            // Loop A: type 4 -> a CUITextureInfo -> Textures
            int nA = ((CXMLDataManager*)(dm))->GetNumItem(4); // 0x005a9860
            for (int iA = 0; iA < nA; iA++) {
                x = ((CXMLDataManager*)dm)->GetXMLData(4, iA);   // 0x005a9720
                CUITextureInfo* e = new CUITextureInfo(x->ItemName, CXSize(((CParamTextureInfo*)x)->Size.CX, ((CParamTextureInfo*)x)->Size.CY));   // 0x00599890 (name, size)
                e->TextureSlot = -1;
                ArrayClass<CUITextureInfo*>* textures = &self->Textures;
                int cnt = textures->count;
                if (cnt < 0) continue;
                    ((DynArr_d6e0*)(textures))->ResizeDynamicArray(cnt + 1);   // 0x0059d6e0
                    if (textures->data) textures->count = cnt + 1;
                    if (textures->data) textures->data[cnt] = e;
            }

            // Loop B: type 6 -> a CTextureAnimation (CreateTextureAnimationFromSidlAnimation 0x00599910) -> AddAnimationInOrder 0x0059b600
            int nB = ((CXMLDataManager*)(dm))->GetNumItem(6); // 0x005a9860
            for (int iB = 0; iB < nB; iB++) {
                    x = ((CXMLDataManager*)dm)->GetXMLData(6, iB);   // 0x005a9720
                    ((CSidlManager*)(self))->AddAnimationInOrder(new CTextureAnimation(((const CSidlManager*)self)->CreateTextureAnimationFromSidlAnimation((const CParamUi2DAnimation*)x))); // 0x0059b600
            }

            // Loop C: type 0xa -> a CTAFrameDraw (CreateTAFrameDrawFromSidlFrame 0x00599c60) -> AddTAFrameDrawInOrder 0x0059b780
            int nC = ((CXMLDataManager*)(dm))->GetNumItem(0xa); // 0x005a9860
            for (int iC = 0; iC < nC; iC++) {
                x = ((CXMLDataManager*)dm)->GetXMLData(0xa, iC);   // 0x005a9720
                ((CSidlManager*)(self))->AddTAFrameDrawInOrder(new CTAFrameDraw(((const CSidlManager*)self)->CreateTAFrameDrawFromSidlFrame((const CParamFrameTemplate*)x))); // 0x0059b780, 0x00599c60 (was new BtnDef(self->g_0x00599c60(x)))
            }

            // Loop D: type 7 -> a CButtonDrawTemplate (GetButtonDrawTemplateFromParamButtonDrawTemplate 0x00597220) -> ButtonDrawTemplates
            int nD = ((CXMLDataManager*)(dm))->GetNumItem(7); // 0x005a9860
            int i;
            for (i = 0; i < nD; i++) {
                x = ((CXMLDataManager*)dm)->GetXMLData(7, i);   // 0x005a9720
                CButtonDrawTemplate* r = new CButtonDrawTemplate(((const CSidlManager*)self)->GetButtonDrawTemplateFromParamButtonDrawTemplate(*(const CParamButtonDrawTemplate*)x));   // 0x00597220 (was new ColorSch(self->g_0x00597220(x)))
                ArrayClass<CButtonDrawTemplate*>* pa = &self->ButtonDrawTemplates;
                int cnt = pa->count;
                if (cnt < 0) continue;
                    ((DynArr_d6e0*)(pa))->ResizeDynamicArray(cnt + 1);   // 0x0059d6e0
                    if (pa->data) pa->count = cnt + 1;
                    if (pa->data) pa->data[cnt] = r;
            }

            // Loop E: type 0xb -> a CScrollbarTemplate (GetScrollbarTemplateFromParamScrollbarTemplate 0x00599eb0) -> ScrollbarTemplates
            int nE = ((CXMLDataManager*)(dm))->GetNumItem(0xb); // 0x005a9860
            for (i = 0; i < nE; i++) {
                x = ((CXMLDataManager*)dm)->GetXMLData(0xb, i);   // 0x005a9720
                CScrollbarTemplate* r = new CScrollbarTemplate(((const CSidlManager*)self)->GetScrollbarTemplateFromParamScrollbarTemplate(*(const CParamScrollbarDrawTemplate*)x));   // 0x00599eb0 (was new Display(self->g_0x00599eb0(x)))
                ArrayClass<CScrollbarTemplate*>* pa = &self->ScrollbarTemplates;
                int cnt = pa->count;
                if (cnt < 0) continue;
                    ((DynArr_d6e0*)(pa))->ResizeDynamicArray(cnt + 1);   // 0x0059d6e0
                    if (pa->data) pa->count = cnt + 1;
                    if (pa->data) pa->data[cnt] = r;
            }

            // Loop F: type 0xd -> a CSliderDrawTemplate (GetSliderDrawTemplateFromParamSliderDrawTemplate 0x0059a330) -> SliderDrawTemplates
            int nF = ((CXMLDataManager*)(dm))->GetNumItem(0xd); // 0x005a9860
            for (i = 0; i < nF; i++) {
                x = ((CXMLDataManager*)dm)->GetXMLData(0xd, i);   // 0x005a9720
                CSliderDrawTemplate* r = new CSliderDrawTemplate(((const CSidlManager*)self)->GetSliderDrawTemplateFromParamSliderDrawTemplate(*(const CParamSliderDrawTemplate*)x));   // 0x0059a330 (was new Slider(self->g_0x0059a330(x)))
                ArrayClass<CSliderDrawTemplate*>* pa = &self->SliderDrawTemplates;
                int cnt = pa->count;
                if (cnt < 0) continue;
                    ((DynArr_d6e0*)(pa))->ResizeDynamicArray(cnt + 1);   // 0x0059d6e0
                    if (pa->data) pa->count = cnt + 1;
                    if (pa->data) pa->data[cnt] = r;
            }

            // Loop G: type 0xc -> a CXWndDrawTemplate (CreateDrawTemplateFromParamWindowDrawTemplate 0x0059a5a0) -> AddDrawTemplateInOrder 0x0059b6b0
            int nG = ((CXMLDataManager*)(dm))->GetNumItem(0xc); // 0x005a9860
            for (int iG = 0; iG < nG; iG++) {
                x = ((CXMLDataManager*)dm)->GetXMLData(0xc, iG);   // 0x005a9720
                ((CSidlManager*)(self))->AddDrawTemplateInOrder((CXWndDrawTemplate*)(new CXWndDrawTemplate(((CSidlManager*)self)->CreateDrawTemplateFromParamWindowDrawTemplate((const CParamWindowDrawTemplate*)x)))); // 0x0059b6b0, 0x0059a5a0 (was new SkinDef(self->g_0x0059a5a0(x)))
            }

            // Loop H: type 0xe -> a screen piece template (CreateScreenPieceTemplateFromParamScreenPiece 0x0059ad90) -> AddScreenPieceTemplateInOrder 0x0059b830
            int nH = ((CXMLDataManager*)(dm))->GetNumItem(0xe); // 0x005a9860
            for (int iH = 0; iH < nH; iH++) {
                x = ((CXMLDataManager*)dm)->GetXMLData(0xe, iH);   // 0x005a9720
                void* elem = ((CSidlManager*)(self))->CreateScreenPieceTemplateFromParamScreenPiece((const CParamScreenPiece*)x); // 0x0059ad90
                ((CSidlManager*)(self))->AddScreenPieceTemplateInOrder((CScreenPieceTemplate*)elem); // 0x0059b830
            }

            // Loop I: type 0x22 -> its item name -> ScreenNames
            int nI = ((CXMLDataManager*)(dm))->GetNumItem(0x22); // 0x005a9860

            for (int iI = 0; iI < nI; iI++) {
                x = ((CXMLDataManager*)dm)->GetXMLData(0x22, iI);   // 0x005a9720
                ArrayClass<CXStr>* ps = &self->ScreenNames;
                int cnt = ps->count;
                if (cnt >= 0) {
                    ps->Assure(cnt + 1);   // 0x0059d770
                    if (ps->data) ps->count = cnt + 1;
                    if (ps->data) ps->data[cnt] = x->ItemName;   // CXStr::operator=(const CXStr&) 0x00576140
                }
            }

            (*g_ppCXWndManager)->NotifyAllWindows(0, 0x1b, 0); // 0x00809c34; 0x005a0c00
        }
    }
}
