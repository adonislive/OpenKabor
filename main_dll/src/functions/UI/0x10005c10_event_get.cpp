#include <ctype.h>
#include <string.h>
#include "UI.h"

// 0x10005c10 -- every screen and dialog calls it in its loop: brings the screen up to date, handles the messages of Windows and the keys, and returns the
// oldest waiting event, or 0. The caller frees it. Without an input field in focus the keys become UIEVENT_KEY. With one they edit its text and a held
// key repeats; Escape, and Up and Down where there is no line to go to, still become UIEVENT_KEY. Tab and Enter don't repeat, and the dialog moves the
// focus: Tab makes the events UIEVENT_NEXT_FIELD and UIEVENT_KEY, Enter makes UIEVENT_CLICK; with Shift both make only UIEVENT_PREVIOUS_FIELD. The cases
// are DirectInput's key codes
UIEvent * __cdecl event_get()
{
    MSG message;
    UIKeyEvent event;
    LinkedListNode *node;
    UIInputField *field;
    int key, i, length;

    scrollbar_repeat();
    gfx_update();
    for (;;) {
        while (PeekMessageA(&message, 0, 0, 0, PM_NOREMOVE)) {
            if (GetMessageA(&message, 0, 0, 0) > 0) {
                TranslateMessage(&message);
                DispatchMessageA(&message);
            }
        }
        if (keyboard.getKeyEvent(&event))   // 0x1007fe58
            keyIsHeld = 0;   // 0x1005e178
        else if (keyIsHeld != 0 && keyRepeatTime < timeGetTime()) {   // 0x1005e178, 0x1005e150
            keyRepeatTime = timeGetTime() + keyRepeatInterval;   // 0x1005e150, 0x10055dfc
            event = heldKey;   // 0x1005e154
        }
        else
            break;
        if (focusedField != 0) {   // 0x1005e1bc
            if (event.flags & KEYFLAG_RELEASED)
                continue;
            if (keyIsHeld == 0) {   // 0x1005e178
                keyIsHeld = 1;   // 0x1005e178
                heldKey = event;   // 0x1005e154
                keyRepeatTime = timeGetTime() + keyRepeatDelay;   // 0x1005e150, 0x10055df8
            }
            switch (event.key) {
            case DIK_ESCAPE:
                event_post(UIEVENT_KEY, (void *)UIKEY_ESCAPE, 0, 0);
                break;
            case DIK_LEFT:
                if (focusedField->cursor > 0) {   // 0x1005e1bc
                    focusedField->cursor--;   // 0x1005e1bc
                    element_draw(focusedField);   // 0x1005e1bc
                }
                break;
            case DIK_RIGHT:
                if (focusedField->cursor < (int)wcslen(focusedField->text)) {   // 0x1005e1bc
                    focusedField->cursor++;   // 0x1005e1bc
                    element_draw(focusedField);   // 0x1005e1bc
                }
                break;
            case DIK_HOME:
                if (focusedField->cursor > 0) {   // 0x1005e1bc
                    focusedField->cursor = 0;   // 0x1005e1bc
                    element_draw(focusedField);   // 0x1005e1bc
                }
                break;
            case DIK_END:
                if (focusedField->cursor < (int)wcslen(focusedField->text)) {   // 0x1005e1bc
                    focusedField->cursor = wcslen(focusedField->text);   // 0x1005e1bc
                    element_draw(focusedField);   // 0x1005e1bc
                }
                break;
            case DIK_DELETE:
                length = wcslen(focusedField->text);   // 0x1005e1bc
                if (focusedField->cursor < length) {   // 0x1005e1bc
                    for (i = focusedField->cursor; i < length + 1; i++) {   // 0x1005e1bc
                        focusedField->text[i] = focusedField->text[i + 1];   // 0x1005e1bc
                        if (focusedField->maskedText != 0)   // 0x1005e1bc
                            focusedField->maskedText[i] = focusedField->maskedText[i + 1];   // 0x1005e1bc
                    }
                    element_draw(focusedField);   // 0x1005e1bc
                }
                break;
            case DIK_UP:
                if (focusedField->type == UIELEMENT_INPUT_LINES && focusedField->caretLine > 0) {   // 0x1005e1bc
                    int column = focusedField->cursor - focusedField->lineStarts[focusedField->caretLine];   // 0x1005e1bc
                    int width = focusedField->lineStarts[focusedField->caretLine + 1] - focusedField->lineStarts[focusedField->caretLine];   // 0x1005e1bc

                    focusedField->caretLine--;   // 0x1005e1bc
                    if (width > 0)
                        column = (focusedField->lineStarts[focusedField->caretLine + 1] - focusedField->lineStarts[focusedField->caretLine]) *   // 0x1005e1bc
                            ((double)column / width);
                    focusedField->cursor = focusedField->lineStarts[focusedField->caretLine] + column;   // 0x1005e1bc
                    if (focusedField->cursor < 0)   // 0x1005e1bc
                        focusedField->cursor = 0;   // 0x1005e1bc
                    element_draw(focusedField);   // 0x1005e1bc
                }
                else
                    event_post(UIEVENT_KEY, (void *)UIKEY_UP, 0, 0);
                break;
            case DIK_DOWN:
                if (focusedField->type == UIELEMENT_INPUT_LINES && focusedField->caretLine < 0x14 &&   // 0x1005e1bc
                    focusedField->lineStarts[focusedField->caretLine + 1] != 0) {   // 0x1005e1bc
                    int column = focusedField->cursor - focusedField->lineStarts[focusedField->caretLine];   // 0x1005e1bc
                    int width = focusedField->lineStarts[focusedField->caretLine + 1] - focusedField->lineStarts[focusedField->caretLine];   // 0x1005e1bc
                    int next;

                    focusedField->caretLine++;   // 0x1005e1bc
                    next = focusedField->lineStarts[focusedField->caretLine + 1] - focusedField->lineStarts[focusedField->caretLine];   // 0x1005e1bc
                    if (next > 0)
                        column = (double)column / width * next;
                    focusedField->cursor = focusedField->lineStarts[focusedField->caretLine] + column;   // 0x1005e1bc
                    if (focusedField->cursor > (int)wcslen(focusedField->text))   // 0x1005e1bc
                        focusedField->cursor = wcslen(focusedField->text);   // 0x1005e1bc
                    element_draw(focusedField);   // 0x1005e1bc
                }
                else
                    event_post(UIEVENT_KEY, (void *)UIKEY_DOWN, 0, 0);
                break;
            default:
                key = keyboard.getCharacter(&event);   // 0x1007fe58
                if (key != 0) {
                    switch (key) {
                    case UIKEY_BACKSPACE:
                        if (focusedField->cursor > 0) {   // 0x1005e1bc
                            length = wcslen(focusedField->text);   // 0x1005e1bc
                            for (i = focusedField->cursor - 1; i < length + 1; i++) {   // 0x1005e1bc
                                focusedField->text[i] = focusedField->text[i + 1];   // 0x1005e1bc
                                if (focusedField->maskedText != 0)   // 0x1005e1bc
                                    focusedField->maskedText[i] = focusedField->maskedText[i + 1];   // 0x1005e1bc
                            }
                            focusedField->cursor--;   // 0x1005e1bc
                            element_draw(focusedField);   // 0x1005e1bc
                        }
                        break;
                    case UIKEY_TAB:
                    case UIKEY_ENTER:
                        keyIsHeld = 0;   // 0x1005e178
                        for (node = ((UISurface *)surfaces.last->data)->children.first; node != 0; node = node->next) {   // 0x1005e188
                            if (focusedField == node->data)   // 0x1005e1bc
                                break;
                        }
                        focusedField = 0;   // 0x1005e1bc
                        for (; node != 0; node = node->next) {   // begins at the field itself, so the focus stays there
                            field = (UIInputField *)node->data;
                            if (field->type == UIELEMENT_INPUT || field->type == UIELEMENT_INPUT_LINES) {
                                field->caretShown = 1;
                                field->caretTime = timeGetTime();
                                focusedField = field;   // 0x1005e1bc
                                element_draw(field);
                                break;
                            }
                        }
                        if (!(event.flags & KEYFLAG_SHIFT)) {
                            if (key == UIKEY_TAB) {
                                event_post(UIEVENT_NEXT_FIELD, focusedField, 0, 0);   // 0x1005e1bc
                                event_post(UIEVENT_KEY, (void *)UIKEY_TAB, 0, 0);
                            }
                            else
                                event_post(UIEVENT_CLICK, focusedField, 0, 0);   // 0x1005e1bc
                        }
                        else
                            event_post(UIEVENT_PREVIOUS_FIELD, focusedField, 0, 0);   // 0x1005e1bc
                        break;
                    default:
                        if (isprint(key)) {
                            length = wcslen(focusedField->text);   // 0x1005e1bc
                            if (length < focusedField->size - 2) {   // 0x1005e1bc
                                for (i = length + 1; i > focusedField->cursor; i--) {   // 0x1005e1bc
                                    focusedField->text[i] = focusedField->text[i - 1];   // 0x1005e1bc
                                    if (focusedField->maskedText != 0)   // 0x1005e1bc
                                        focusedField->maskedText[i] = focusedField->maskedText[i - 1];   // 0x1005e1bc
                                }
                                focusedField->text[focusedField->cursor] = key;   // 0x1005e1bc
                                if (focusedField->maskedText != 0)   // 0x1005e1bc
                                    focusedField->maskedText[focusedField->cursor] = L'*';   // 0x1005e1bc
                                focusedField->cursor++;   // 0x1005e1bc
                                element_draw(focusedField);   // 0x1005e1bc
                            }
                        }
                        break;
                    }
                }
                break;
            }
        }
        else {
            if (event.flags & KEYFLAG_RELEASED)
                continue;
            switch (event.key) {
            case DIK_ESCAPE:
                key = UIKEY_ESCAPE;
                break;
            case DIK_LEFT:
                key = UIKEY_LEFT;
                break;
            case DIK_RIGHT:
                key = UIKEY_RIGHT;
                break;
            case DIK_UP:
                key = UIKEY_UP;
                break;
            case DIK_DOWN:
                key = UIKEY_DOWN;
                break;
            case DIK_HOME:
                key = UIKEY_HOME;
                break;
            case DIK_END:
                key = UIKEY_END;
                break;
            case DIK_DELETE:
                key = UIKEY_DELETE;
                break;
            case DIK_PRIOR:
                key = UIKEY_PAGE_UP;
                break;
            case DIK_NEXT:
                key = UIKEY_PAGE_DOWN;
                break;
            default:
                key = keyboard.getCharacter(&event);   // 0x1007fe58
                break;
            }
            if (key != 0)
                event_post(UIEVENT_KEY, (void *)key, 0, 0);
        }
    }
    if (waitingEvents.count != 0)   // 0x1005e158
        return (UIEvent *)removeLinkedListNode(&waitingEvents, waitingEvents.first);   // 0x1005e158
    return 0;
}
