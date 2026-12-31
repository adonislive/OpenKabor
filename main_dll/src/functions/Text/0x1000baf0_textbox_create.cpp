#include "Text.h"

// 0x1000baf0 -- makes an empty text box over what the screen shows there. Returns 0 without memory. Mistake of the DLL: the line height is that of the
// font dc happens to have, because font isn't selected into it
UITextBox * __cdecl textbox_create(UISurface *parent, int x, int y, int width, int height, int maxLines, int color, HFONT font, UIScrollbar *scrollbar)
{
    UITextBox *box;

    box = (UITextBox *)malloc(sizeof(UITextBox));
    if (box != 0) {
        HDC dc;
        TEXTMETRICA metrics;

        box->parent = parent;
        box->left = x;
        box->top = y;
        box->right = x + width;
        box->bottom = y + height;
        box->maxLines = maxLines;
        box->lineCount = 0;
        initializeLinkedList(&box->lines);
        box->font = font;
        parent->surface->GetDC(&dc);
        if (GetTextMetricsA(dc, &metrics))
            box->lineHeight = metrics.tmHeight;
        else
            box->lineHeight = 14;
        parent->surface->ReleaseDC(dc);
        box->firstShown = 0;
        box->linesShown = (box->bottom - box->top) / box->lineHeight;
        box->background = surface_create(width, height, 0x10);
        surface_blit(box->background, 0, 0, screenSurface, x, y, width, height, 0);   // 0x1005e1b0
        box->color = color;
        box->scrollbar = scrollbar;
    }
    return box;
}
