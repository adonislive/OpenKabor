
// 0x0046a2e4 EQ_Overlay_AddImage
// Mac (__ZN10EQ_Overlay8AddImageEsP14T3D_tagOVERLAYP7tagRECT) and PPC (AddImage__10EQ_OverlayFsP14T3D_tagOVERLAYP7tagRECT)
// name it; ours: RegisterOverlayElement, labelled OverlayElement_RegisterOverlayElement. It puts image overlayIndex of the
// given overlay, with its rect, into the image table at 0x0079541c (a new EQ_Image 0x0044fc41, or Update 0x0044fcb7 on
// the one there). Callers: the DefineImages of the old UI's overlays, and EQ_Main::DefineImages 0x00485ba1.
extern "C" int g_0x0079541c;

#include "EQ_Image.h"
struct RECT { int left, top, right, bottom; };

struct OverlayElementInfo {
    RECT rect;
    int imageId;
};

struct OverlayElement {
    int field_0x00;
    RECT rect;
    OverlayElement(OverlayElementInfo* info);
};

extern "C" __declspec(dllimport) int __stdcall CopyRect(RECT* dst, const RECT* src);

#include "EQ_Overlay.h"
void EQ_Overlay::AddImage(short overlayIndex, int imageId, int* rectPtr)   // 0x0046a2e4
{
    OverlayElementInfo info;
    CopyRect(&info.rect, (RECT*)rectPtr);
    info.imageId = imageId;

    OverlayElement** elements = (OverlayElement**)&g_0x0079541c;
    int index = (int)overlayIndex;

    if (elements[index]) {
        ((EQ_Image*)(elements[index]))->Update((EQ_Istruct*)&info); // 0x0044fcb7 (was UpdateOverlayElementPosition(void*))
    } else {
        elements[index] = (OverlayElement*)new EQ_Image((EQ_Istruct*)&info);   // 0x0044fc41
    }
}
