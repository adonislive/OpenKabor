// 0x00574bf0 CXWnd::SetLookLikeParent (MMOBUGS, Mac SetLookLikeParent()): takes the parent's draw template, text colour and background tint
#include "CXWnd.h"

void CXWnd::SetLookLikeParent() {   // 0x00574bf0
    if (ParentWnd) {
        DrawTemplate = ParentWnd->DrawTemplate;
        TextColor = ParentWnd->TextColor;
        BGTint = ParentWnd->BGTint;
    }
}
