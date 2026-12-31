#include "Text.h"

// 0x1000bca0 -- draws a text box: what was behind it, then as many lines from firstShown on as there is room for. When the box's color has no
// letter (0x1000ba80), text without a color code is drawn in the color of the run before it
void __cdecl textbox_draw(UITextBox *box)
{
    HDC dc;
    RECT area;
    LinkedListNode *lineNode;
    LinkedListNode *runNode;
    UITextLine *line;
    UITextRun *run;

    surface_blit(screenSurface, box->left, box->top, box->background, 0, 0, box->right - box->left, box->bottom - box->top, 0);   // 0x1005e1b0
    area.top = box->top;
    area.bottom = box->top + box->lineHeight;
    box->parent->surface->GetDC(&dc);
    SetTextColor(dc, box->color);
    SetBkMode(dc, TRANSPARENT);
    for (lineNode = box->firstShown; lineNode != 0 && area.bottom < box->bottom; lineNode = lineNode->next) {
        line = (UITextLine *)lineNode->data;
        SelectObject(dc, line->font);
        area.left = box->left;
        for (runNode = line->runs.first; runNode != 0; runNode = runNode->next) {
            run = (UITextRun *)runNode->data;
            if (run->code != 0)
                text_set_color(dc, run->code);
            else
                SetTextColor(dc, run->color);
            if (runNode->next != 0)
                area.right = min(box->right, area.left + run->width + 2);
            else
                area.right = box->right;
            ExtTextOutW(dc, area.left + 2, area.top, ETO_CLIPPED, &area, run->text, wcslen(run->text), 0);
            area.left = area.right;
        }
        area.top += box->lineHeight;
        area.bottom += box->lineHeight;
    }
    box->parent->surface->ReleaseDC(dc);
}
