#include <stdlib.h>
#include <string.h>
#include "News.h"
#include "SisaMsg.h"

// 0x10026340 -- shows a license, or the argument text when the file isn't there; before it readonce.txt, one time only. Returns true when the license was
// accepted. The variable accepted is the choice so far: the mouse and Tab change it, a click, Enter or space confirms it. Mistake of the DLL: a break is
// missing after UIEVENT_MOUSE_ENTER, so the event of any other element would be taken for a key; no harm, because only buttons, checkboxes and rollouts
// send it, and this screen has just its two buttons
bool __cdecl displayLicenseFile(const char *name, const wchar_t *text, const wchar_t *image)
{
    bool closed = false;
    bool accepted = false;
    char readOnce[0x10];

    GetPrivateProfileStringA("Defaults", "ReadOnce", "FALSE", readOnce, sizeof(readOnce), ".\\eqclient.ini");
    if (strcmp(readOnce, "TRUE") != 0) {
        displayTextFile(getLocalizedFileName("readonce.txt"), eqText.strings[SISATEXT_NONEWS],   // 0x1007ff60
            IncommingConvert(getLocalizedFileName("txnews2.bmp")));
        WritePrivateProfileStringA("Defaults", "ReadOnce", "TRUE", ".\\eqclient.ini");
    }
    UISurface *background = surface_load_cached(L"news.bmp", 0x10);
    surface_blit(screenSurface, 0, 0, background, 0, 0, background->width, background->height, 0);   // 0x1005e1b0
    surface_release(background);
    title_text(screenSurface, image, 0, 0);   // 0x1005e1b0
    UIButton *acceptButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    UIButton *declineButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    int font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[IDCOK_TEXT], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[IDCCANCEL_TEXT], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(acceptButton, TEXTCOLOR_BLACK, eqText.strings[IDCOK_TEXT], font, 0);   // 0x1007ff60
    button_text(declineButton, TEXTCOLOR_BLACK, eqText.strings[IDCCANCEL_TEXT], font, 0);   // 0x1007ff60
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
            if (rest == 0) {
                freeMemoryIfNotNull((void *)fileText);
                fileText = 0;
            }
            if (box->firstShown == 0)
                box->firstShown = box->lines.first;
            scrollbar->position = ((UITextLine *)box->firstShown->data)->number;
            scrollbar->count = max(1, box->lineCount - box->linesShown + 2);
            scrollbar_draw(scrollbar);
            textbox_draw(box);
        }
        if (SisaServerMsgLoop() == SISAMSG_QUIT)
            closed = true;
        if (declineButton->state != UIBUTTON_PRESSED && acceptButton->state != UIBUTTON_PRESSED) {
            if (!accepted) {
                declineButton->state = UIBUTTON_HOT;
                acceptButton->state = UIBUTTON_NORMAL;
            } else {
                declineButton->state = UIBUTTON_NORMAL;
                acceptButton->state = UIBUTTON_HOT;
            }
            element_draw(declineButton);
            element_draw(acceptButton);
        }
        UIEvent *event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == declineButton)
                    accepted = false;
                else if (event->element == acceptButton)
                    accepted = true;
                else
                    break;
                event_post(UIEVENT_KEY, (void *)UIKEY_ENTER, 0, 0);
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
            case UIEVENT_MOUSE_ENTER:
                if (event->element == declineButton) {
                    accepted = false;
                    break;
                }
                if (event->element == acceptButton) {
                    accepted = true;
                    break;
                }
                // no break here in the DLL (see above)
            case UIEVENT_KEY:
                switch ((unsigned char)event->key) {   // without the cast the bytes differ
                case UIKEY_TAB:
                    accepted = !accepted;
                    break;
                case UIKEY_ESCAPE:
                    accepted = false;
                case UIKEY_ENTER:
                case ' ':
                    gfx_update();
                    closed = true;
                    break;
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(acceptButton);
    button_destroy(declineButton);
    textbox_destroy(box);
    scrollbar_destroy(scrollbar);
    freeMemoryIfNotNull((void *)fileText);
    event_clear(0);
    return accepted;
}
