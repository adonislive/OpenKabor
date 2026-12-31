#include <stdlib.h>
#include "News.h"

// 0x10026120 -- shows a text file, or the argument text when the file isn't there, until the player presses OK or Escape. The file goes into the box
// line by line while the screen is already open. Always returns false. Mistake of the DLL: the file's text isn't freed when the player closes the
// screen before the last line is in the box
bool __cdecl displayTextFile(const char *name, const wchar_t *text, const wchar_t *image)
{
    bool closed = false;
    UISurface *background = surface_load_cached(L"news.bmp", 0x10);
    surface_blit(screenSurface, 0, 0, background, 0, 0, background->width, background->height, 0);   // 0x1005e1b0
    surface_release(background);
    title_text(screenSurface, image, 0, 0);   // 0x1005e1b0
    UIButton *okButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_LARGE);   // 0x1005e1b0
    button_text(okButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_OKBUTTON], TEXTSIZE_LARGE, 0);   // 0x1007ff60
    UIScrollbar *scrollbar = scrollbar_create(screenSurface, 0x265, 0x3d, 0x10, 0x170, 0);   // 0x1005e1b0
    UITextBox *box = textbox_create(screenSurface, 0x34, 0x4a, 0x212, 0x146, 8000, TEXTCOLOR_LIGHT_BROWN, normalFont, scrollbar);   // 0x1005e1b0, 0x1005e1c0
    const wchar_t *rest = loadTextFileAsWideString(name);
    const wchar_t *fileText = rest;
    if (rest == 0)
        textbox_add_lines(box, text);
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!closed) {
        if (rest) {
            LinkedListNode *first = box->firstShown;
            rest = textbox_add_next_line(box, rest);
            box->firstShown = first;
            if (rest == 0)
                freeMemoryIfNotNull((void *)fileText);
            if (box->firstShown == 0)
                box->firstShown = box->lines.first;
            if (box->firstShown == 0)
                break;
            scrollbar->position = ((UITextLine *)box->firstShown->data)->number;
            scrollbar->count = max(1, box->lineCount - box->linesShown + 2);
            scrollbar_draw(scrollbar);
            textbox_draw(box);
        }
        UIEvent *event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    closed = true;
                }
                break;
            case UIEVENT_PRESS:
                if (event->element == scrollbar) {
                    int position = scrollbar->position;
                    LinkedListNode *node = box->lines.first;
                    for (int i = 0; i < position && node; i++)
                        node = node->next;
                    box->firstShown = node;
                    textbox_draw(box);
                }
                break;
            case UIEVENT_CLICK:
                if (event->element == okButton)
                    event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(okButton);
    textbox_destroy(box);
    scrollbar_destroy(scrollbar);
    event_clear(0);
    return false;
}
