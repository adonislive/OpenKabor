#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "UI.h"
#include "TextStyles.h"

// 0x100044f0 -- the dialog for one macro: edit, save and send. Returns 0 with the text to send in textToSend, 1 when there is none. With MACROFLAG_QUICK
// it takes the saved text at once, without the dialog. A reserved macro can't be saved. Enter without a focus sends the saved text, not the edited one.
// Mistake of the DLL: the button in the variable clear is never destroyed
int __cdecl showMacroDialog(const char *macro, wchar_t *textToSend, int flags)
{
    char text[0x100];
    UISurface *image;
    UITextBox *box;
    UIInputField *nameField, *textField;
    UIButton *clear, *back, *save, *send;
    UIEvent *event;
    int x, y, result;
    bool done;

    if (flags & MACROFLAG_QUICK) {
        getMacroText(macro, text);
        wcscpy(textToSend, IncommingConvert(text));
        return 0;
    }
    dialog_push();
    done = false;
    image = surface_load_cached(L"dialogmedium.bmp", 0x10);
    surface_blit(screenSurface, 0x55, 0x35, image, 0, 0, image->width, image->height, UIBLIT_TRANSPARENT);   // 0x1005e1b0
    surface_release(image);
    box = textbox_create(screenSurface, 0x82, 0x67, 0x17c, 0x54, 6, TEXTCOLOR_DARK_BROWN, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    if (isMacroReserved(macro))
        textbox_printf(box, L"(Type \"#macro %s\" at the chat prompt to access this screen directly)\n"
                            L"This is a reserved macro. You are able to edit it below and send it off, "
                            L"but you are unable to 'SAVE' it.", IncommingConvert(macro));
    else
        textbox_printf(box, L"(Type \"#macro %s\" at the chat prompt to access this screen directly)\n"
                            L"Type/edit your macro in below. Press 'SAVE' to save changes. "
                            L"Press 'SEND' to put the text below into your chat prompt. This way, you can write a macro, "
                            L"save it, personalize it (without affecting the saved text), and send it.", IncommingConvert(macro));
    text_draw(screenSurface, 0x8c, 0xad, TEXTCOLOR_DARK_BROWN, L"Macro name (20 characters)", 0xe, 0);   // 0x1005e1b0
    input_draw_frame(0x8c, 0xc0, 0xeb);
    nameField = input_create(screenSurface, 0x8e, 0xc0, 0xeb, 0xe, 0x16, 0, 0xe, TEXTCOLOR_BLACK, UIINPUT_LINES);   // 0x1005e1b0
    getMacroName(macro, text);
    input_insert(nameField, IncommingConvert(text), 1);
    text_draw(screenSurface, 0x8c, 0xd5, TEXTCOLOR_DARK_BROWN, L"Macro text", 0xe, 0);   // 0x1005e1b0
    input_draw_frame_lines(0x8c, 0xe8, 0x160, 0x46);
    textField = input_create(screenSurface, 0x8e, 0xe8, 0x160, 0x46, 0xfe, 0, 0xe, TEXTCOLOR_BLACK, UIINPUT_LINES);   // 0x1005e1b0
    getMacroText(macro, text);
    input_insert(textField, IncommingConvert(text), 1);
    clear = button_create_standard(screenSurface, 0x8c, 0x131, 0, UISTANDARD_SMALL);   // 0x1005e1b0
    back = button_create_standard(screenSurface, 0x55, 0x1ac, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_SMALL);   // 0x1005e1b0
    if (!isMacroReserved(macro))
        save = button_create_standard(screenSurface, 0x114, 0x1ac, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_SMALL);   // 0x1005e1b0
    send = button_create_standard(screenSurface, 0x22b, 0x1ac, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_SMALL);   // 0x1005e1b0
    button_text(clear, TEXTCOLOR_BLACK, L"CLEAR TEXT", 0xe, 0);
    button_text(back, TEXTCOLOR_BLACK, L"BACK", 0xe, 0);
    if (!isMacroReserved(macro))
        button_text(save, TEXTCOLOR_BLACK, L"SAVE", 0xe, 0);
    button_text(send, TEXTCOLOR_BLACK, L"SEND", 0xe, 0);
    nameField->caretShown = 0;
    textField->caretShown = 0;
    focusedField = 0;   // 0x1005e1bc
    element_draw(nameField);
    element_draw(textField);
    while (!done) {
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == back) {
                    done = true;
                    result = 1;
                }
                else if (event->element == save && !isMacroReserved(macro)) {
                    saveMacroName(macro, OutgoingConvert(nameField->text));
                    saveMacroText(macro, OutgoingConvert(textField->text));
                    x = save->area.left;
                    y = save->area.top;
                    button_destroy(save);
                    save = button_create_standard(screenSurface, x, y, 0, UISTANDARD_SMALL);   // 0x1005e1b0
                    button_text(save, TEXTCOLOR_BLACK, L"SAVED!", 0xe, 0);
                }
                else if (event->element == send) {
                    result = 0;
                    done = true;
                    wcscpy(textToSend, textField->text);
                }
                else if (event->element == clear) {
                    input_clear(textField);
                    input_focus(textField);
                }
                break;
            case UIEVENT_KEY:
                switch (event->key) {
                case UIKEY_TAB:
                    nameField->caretShown = 0;
                    textField->caretShown = 0;
                    if (focusedField == nameField)   // 0x1005e1bc
                        input_focus(textField);
                    else if (focusedField == textField)   // 0x1005e1bc
                        focusedField = 0;   // 0x1005e1bc
                    else
                        input_focus(nameField);
                    element_draw(nameField);
                    element_draw(textField);
                    break;
                case UIKEY_ENTER:
                    if (focusedField == 0) {   // 0x1005e1bc
                        done = true;
                        result = 0;
                        getMacroText(macro, text);
                        wcscpy(textToSend, IncommingConvert(text));
                    }
                    break;
                case UIKEY_ESCAPE:
                    done = true;
                    result = 1;
                    break;
                }
                break;
            }
            free(event);
        }
    }
    textbox_destroy(box);
    button_destroy(back);
    if (!isMacroReserved(macro))
        button_destroy(save);
    button_destroy(send);
    input_destroy(nameField);
    input_destroy(textField);
    dialog_pop();
    return result;
}
