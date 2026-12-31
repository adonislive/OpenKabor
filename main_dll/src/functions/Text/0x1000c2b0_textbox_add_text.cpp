#include "Text.h"

// 0x1000c2b0 -- adds text to a text box and starts a new line wherever one is full. In the text <w> means the color of the letter w, and <#rrggbb>
// any color. Tabs and line breaks are left out; the callers cut the text at line breaks before. flags are TEXTADD_ words.
// Mistakes of the DLL: when a word moves to the next line, the loop reads next from the node it has just freed; and it goes back by the word's
// characters only, so with a color code inside the word the next line begins too late and characters are lost
void __cdecl textbox_add_text(UITextBox *box, const wchar_t *text, int flags)
{
    const wchar_t *at;
    UITextLine *line;
    UITextRun *run;
    wchar_t *to;
    int x;
    int width;
    int runLength;
    wchar_t *space;
    UITextRun *spaceRun;
    int sinceSpace;
    wchar_t code;
    int color;
    wchar_t character;
    HDC dc;
    SIZE size;
    LinkedListNode *node;
    UITextRun *old;
    int i;

    width = box->right - box->left - 4;
    color = 0;
    space = 0;
    spaceRun = 0;
    sinceSpace = 0;
    line = 0;
    run = 0;
    code = text_get_color_code(box->color);
    at = text;
    while (*at != 0) {
        if (!(flags & TEXTADD_NO_COLORS)) {
            if (at[0] == L'<' && at[2] == L'>') {
                at++;
                code = *at;
                at += 2;
                run = 0;
                color = 0;
                if (*at == 0)                   // the loop asks this anyway; here and below the DLL does too
                    break;
                continue;
            }
            if (at[0] == L'<' && at[1] == L'#' && at[8] == L'>') {
                if (hex_digit_value(at[2]) < 16 && hex_digit_value(at[3]) < 16 && hex_digit_value(at[4]) < 16
                    && hex_digit_value(at[5]) < 16 && hex_digit_value(at[6]) < 16 && hex_digit_value(at[7]) < 16) {
                    unsigned char red = (hex_digit_value(at[2]) << 4) + hex_digit_value(at[3]);
                    unsigned char green = (hex_digit_value(at[4]) << 4) + hex_digit_value(at[5]);
                    unsigned char blue = (hex_digit_value(at[6]) << 4) + hex_digit_value(at[7]);
                    color = RGB(red, green, blue);
                    code = 0;
                    run = 0;
                }
                at += 9;
                if (*at == 0)
                    break;
                continue;
            }
        }
        if (line == 0) {
            space = 0;
            x = 0;
            sinceSpace = 0;
            line = textbox_add_line(box);
            if (!(flags & TEXTADD_NO_DRAW))
                textbox_make_room(box);
        }
        if (run == 0) {
            runLength = 0;
            if (code != 0) {
                run = textline_add_run_code(line, code);
            } else {
                run = textline_add_run_color(line, color);
            }
            to = run->text;
        }
        box->parent->surface->GetDC(&dc);
        SelectObject(dc, line->font);
        GetTextExtentPoint32W(dc, at, 1, &size);
        box->parent->surface->ReleaseDC(dc);
        x += size.cx;
        if (x > width) {
            if (space != 0) {
                for (i = 0; i < sinceSpace; i++) {
                    if (text >= at)
                        at = 0;
                    else
                        at--;
                }
                if (spaceRun != run) {
                    for (node = line->runs.first; node->data != spaceRun; node = node->next)
                        ;
                    for (node = node->next; node != 0; node = node->next) {   // Mistake of the DLL: node is freed
                        old = (UITextRun *)removeLinkedListNode(&line->runs, node);
                        free(old->text);
                        free(old);
                    }
                }
                *space = 0;
                if (!(flags & TEXTADD_NO_DRAW))
                    textbox_draw_line(box, line->number);
            }
            line = 0;
            run = 0;
        } else {
            runLength++;
            run->width += size.cx;
            sinceSpace++;
            character = *at;
            if (character != L'\n' && character != L'\r' && character != L'\t') {
                *to = character;
                if (character == L' ') {
                    space = to;
                    spaceRun = run;
                    sinceSpace = 0;
                }
                to++;
            }
            at++;
            if (runLength == 0x9f)          // the run is full: 159 characters and the 0
                run = 0;
        }
    }
    if (line != 0 && !(flags & TEXTADD_NO_DRAW))
        textbox_draw_line(box, line->number);
}
