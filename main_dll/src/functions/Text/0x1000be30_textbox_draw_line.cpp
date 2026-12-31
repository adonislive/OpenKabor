#include "Text.h"

// 0x1000be30 -- draws one line, by its number, if it is in view and the scrollbar is at its end. Never used: all callers of 0x1000c2b0 pass
// TEXTADD_NO_DRAW
void __cdecl textbox_draw_line(UITextBox *box, int number)
{
    HDC dc;
    RECT area;
    LinkedListNode *lineNode;
    LinkedListNode *runNode;
    UITextLine *line;
    UITextRun *run;
    int first;
    int end;

    if (box->scrollbar == 0 || box->scrollbar->position >= box->scrollbar->count - 1) {
        first = ((UITextLine *)box->firstShown->data)->number;
        end = min(box->lineCount, first + box->linesShown);
        if (number >= first && number < end) {
            area.top = box->top;
            area.bottom = box->top + box->lineHeight;
            for (lineNode = box->firstShown; lineNode != 0; lineNode = lineNode->next) {
                line = (UITextLine *)lineNode->data;
                if (number == line->number) {
                    box->parent->surface->GetDC(&dc);
                    SetTextColor(dc, box->color);
                    SetBkMode(dc, TRANSPARENT);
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
                    box->parent->surface->ReleaseDC(dc);
                }
                area.top += box->lineHeight;
                area.bottom += box->lineHeight;
            }
        }
    }
}
