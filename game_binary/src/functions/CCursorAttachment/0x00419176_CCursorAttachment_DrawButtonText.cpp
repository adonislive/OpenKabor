#include "CXWnd.h"
#include "CCursorAttachment.h"
#include "CStaticAnimationTemplate.h"

// 0x00419176 CCursorAttachment_DrawButtonText
// Mac (__ZNK17CCursorAttachment14DrawButtonTextEv) and MMOBUGS's list (EQClasses.h:1414); ours: DrawCursorAttachmentBackground,
// though it draws no background. While active it draws ButtonText with ButtonFont in the animation's screen rectangle.
// Caller: Draw 0x00419163.

// (local struct CXRect: now CXRect.h)

#include "CXStr.h"

#include "CTextureFont.h"

#pragma optimize("y", off)
void CCursorAttachment::DrawButtonText()   // 0x00419176
{

    int* rep = (int*)ButtonText.rep;
    char* text;
    if (rep)
        text = (char*)rep[2];
    else
        text = 0;
    if (!text)
        return;
    if (!Activated)
        return;

    CXRect screenRect = GetClientRect();   // slot 54
    CXRect clipRect = ((CXWnd*)this)->GetClientClipRect(); // 0x00574c10

    if (Anim) {
        CStaticAnimationTemplate* obj = Anim;
        screenRect.left = obj->Rect.left;
        screenRect.top = obj->Rect.top;
        screenRect.right = obj->Rect.right;
        screenRect.bottom = obj->Rect.bottom;

        CXRect* sr = &((CXWnd*)this)->GetScreenRect(); // 0x005751c0
        int parentLeft = sr->left;
        screenRect.left += parentLeft;
        screenRect.right += parentLeft;

        sr = &((CXWnd*)this)->GetScreenRect(); // 0x005751c0
        int dt = sr->top;
        screenRect.top += dt;
        screenRect.bottom += dt;

        clipRect.left = screenRect.left;
        clipRect.top = screenRect.top;
        clipRect.right = screenRect.right;
        clipRect.bottom = screenRect.bottom;
    }

    ButtonFont->DrawWrappedText(ButtonText, *(CXRect*)&screenRect, *(CXRect*)&screenRect, 0xFFFFFFFF, 0x30, 0);   // 0x005a4a30
}
