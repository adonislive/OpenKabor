#include "UI.h"
#include "Text.h"
#include <ctype.h>
#include <string.h>

// 0x10007020 -- draws one element on its surface. A rollout that is open is not only drawn: its list stays up until a row is chosen or Escape is
// pressed. An input field with several lines loses the text that no longer fits: it is cut off in the field's text too. Mistake of the DLL:
// isalnum gets wide characters, and for one above 255 it reads past the end of its table, so chance decides where such a line breaks
void __cdecl element_draw(void *drawn)
{
    UIElement *element = (UIElement *)drawn;
    HDC dc;
    RECT from;
    RECT to;
    DDBLTFX effects;
    SIZE size;
    UIInputField *field;
    IDirectDrawSurface *target;
    UISurface *source;

    if (element == 0)
        return;

    switch (element->type) {
    case UIELEMENT_BUTTON: {
        UIButton *button = (UIButton *)element;

        if (button->images[button->state] == 0)
            return;
        from.left = 0;
        from.top = 0;
        from.right = button->images[button->state]->width;
        from.bottom = button->images[button->state]->height;
        effects.dwSize = sizeof(effects);
        effects.dwROP = SRCCOPY;
        button->parent->surface->Blt(&button->area, button->images[button->state]->surface, &from, DDBLT_WAIT | DDBLT_ROP | DDBLT_KEYSRC, &effects);
        return;
    }
    case UIELEMENT_CHECKBOX: {
        UICheckbox *checkbox = (UICheckbox *)element;

        if (checkbox->checked != 0)
            checkbox->checked = 1;
        if (checkbox->images[checkbox->checked] == 0)
            return;
        from.left = 0;
        from.top = 0;
        from.right = checkbox->images[checkbox->checked]->width;
        from.bottom = checkbox->images[checkbox->checked]->height;
        to.left = checkbox->area.left;
        to.right = checkbox->area.right - checkbox->textWidth;
        to.top = checkbox->area.top;
        to.bottom = checkbox->area.bottom;
        effects.dwSize = sizeof(effects);
        effects.dwROP = SRCCOPY;
        checkbox->parent->surface->Blt(&to, checkbox->images[checkbox->checked]->surface, &from, DDBLT_WAIT | DDBLT_ROP, &effects);
        return;
    }
    case UIELEMENT_ROLLOUT: {
        UIRollout *rollout = (UIRollout *)element;

        if (rollout->open == 0 && rollout->images[rollout->open] != 0) {
            from.left = 0;
            from.top = 0;
            from.right = rollout->images[rollout->open]->width;
            from.bottom = rollout->images[rollout->open]->height;
            rollout->parent->surface->BltFast(rollout->area.left, rollout->area.top, rollout->images[rollout->open]->surface, &from,
                                              DDBLTFAST_WAIT | DDBLTFAST_SRCCOLORKEY);
            event_post(UIEVENT_MOUSE_LEAVE, rollout, rollout->area.left, rollout->area.top);
            elementUnderMouse = 0;   // 0x1005e168
        }
        rollout_draw(rollout);
        return;
    }
    case UIELEMENT_INPUT_LINES:
    case UIELEMENT_INPUT_READONLY: {
        RECT caret;
        wchar_t *text;
        int start;
        int line;
        int length;
        int over;
        int i;
        bool last;

        field = (UIInputField *)element;
        from.left = 0;
        from.top = 0;
        from.right = field->background->width;
        from.bottom = field->background->height;
        effects.dwSize = sizeof(effects);
        effects.dwROP = SRCCOPY;
        field->surface->surface->Blt(&from, field->background->surface, &from, DDBLT_WAIT | DDBLT_ROP, &effects);
        field->surface->surface->GetDC(&dc);
        field->font = (HFONT)SelectObject(dc, field->font);
        SetTextColor(dc, field->color);
        SetBkMode(dc, TRANSPARENT);
        to.left = 0;
        to.right = field->surface->width - 2;
        to.top = 0;
        to.bottom = 14;                 // a line is 14 pixels high
        start = 0;
        line = 0;
        caret.left = field->surface->width - 2;
        caret.right = field->surface->width;
        caret.top = field->surface->height - 14;
        caret.bottom = field->surface->height;
        field->caretLine = 0;
        text = field->text;
        length = wcslen(text);
        while (length != 0) {
            if (line > 0x15 || to.bottom > field->surface->height)
                break;
            if (length > 300)
                length = 300;
            last = line == 0x14 || to.bottom + 14 > field->surface->height;
            do {
                GetTextExtentPoint32W(dc, text + start, length, &size);
                over = size.cx + 2 - (to.right - to.left);
                if (over >= 0) {
                    if (over > to.right)
                        length -= length / 4;
                    else if (over > 100)
                        length -= 8;
                    else
                        length--;
                }
            } while (over >= 0);
            if (over > -50 && length > 10 && !last) {
                for (i = 1; i < 10; i++) {
                    if (!isalnum(text[start + length - i])) {
                        length += 1 - i;
                        break;
                    }
                }
            }
            ExtTextOutW(dc, to.left + 2, to.top, ETO_CLIPPED, &to, text + start, length, 0);
            field->lineStarts[line] = start;
            if (focusedField == field && start <= field->cursor && start + length >= field->cursor) {   // 0x1005e1bc
                field->caretLine = line;
                if (field->caretShown) {
                    GetTextExtentPoint32W(dc, text + start, field->cursor - start, &size);
                    caret.left = to.left + size.cx + 2;
                    caret.top = to.top;
                    caret.right = caret.left + 2;
                    caret.bottom = to.bottom;
                }
            }
            line++;
            start += length;
            length = wcslen(text + start);
            to.top += 14;
            to.bottom += 14;
        }
        field->lineStarts[line] = 0;
        if (length != 0) {
            text[start] = 0;
            if (field->cursor > (int)wcslen(text))
                field->cursor = wcslen(text);
        }
        field->font = (HFONT)SelectObject(dc, field->font);
        field->surface->surface->ReleaseDC(dc);
        if (field->caretShown) {
            if (field->cursor == 0) {
                caret.left = to.left + 2;
                caret.top = 0;
                caret.right = caret.left + 2;
                caret.bottom = 14;
            }
            effects.dwSize = sizeof(effects);
            effects.dwROP = WHITENESS;
            field->surface->surface->Blt(&caret, field->surface->surface, &caret, DDBLT_WAIT | DDBLT_ROP, &effects);
        }
        from.left = 0;
        from.top = 0;
        from.right = field->surface->width;
        from.bottom = field->surface->height;
        effects.dwSize = sizeof(effects);
        effects.dwROP = SRCCOPY;
        source = field->surface;
        target = field->parent->surface;
        break;
    }
    case UIELEMENT_INPUT: {
        LOGFONTA settings;
        wchar_t *text;
        int start;
        int x;

        field = (UIInputField *)element;
        from.left = 0;
        from.top = 0;
        from.right = field->background->width;
        from.bottom = field->background->height;
        effects.dwSize = sizeof(effects);
        effects.dwROP = SRCCOPY;
        field->surface->surface->Blt(&from, field->background->surface, &from, DDBLT_WAIT | DDBLT_ROP, &effects);
        field->surface->surface->GetDC(&dc);
        field->font = (HFONT)SelectObject(dc, field->font);
        text = field->maskedText != 0 ? field->maskedText : field->text;
        GetTextExtentPoint32W(dc, text, field->cursor, &size);
        SetTextColor(dc, field->color);
        SetBkMode(dc, TRANSPARENT);
        to.left = 0;
        to.top = 0;
        to.right = field->surface->width;
        to.bottom = field->surface->height;
        start = 0;
        while (size.cx > to.right - 10) {
            if (size.cx - to.right + 10 > 100)
                start += 10;
            else
                start++;
            GetTextExtentPoint32W(dc, text + start, field->cursor - start, &size);
        }
        if (field->flags & UIINPUT_CENTERED) {
            x = field->surface->width / 2 - size.cx / 2 + to.left;
            ExtTextOutW(dc, x, 0, ETO_CLIPPED, &to, text + start, wcslen(text + start), 0);
        }
        else
            ExtTextOutW(dc, 2, 0, ETO_CLIPPED, &to, text + start, wcslen(text + start), 0);
        field->font = (HFONT)SelectObject(dc, field->font);
        field->surface->surface->ReleaseDC(dc);
        if (field->caretShown) {
            if (field->flags & UIINPUT_CENTERED) {
                to.left = x + size.cx;
                to.right = to.left + 2;
            }
            else {
                to.left = size.cx + 2;
                to.right = size.cx + 4;
            }
            to.top = 0;
            if (fontManager->getFontSettings(field->font, &settings))   // 0x1005e1b8
                to.bottom = settings.lfHeight;
            else
                to.bottom = field->surface->height - (field->surface->height >> 3);
            effects.dwSize = sizeof(effects);
            effects.dwROP = WHITENESS;
            field->surface->surface->Blt(&to, field->surface->surface, &to, DDBLT_WAIT | DDBLT_ROP, &effects);
        }
        from.left = 0;
        from.top = 0;
        from.right = field->surface->width;
        from.bottom = field->surface->height;
        effects.dwSize = sizeof(effects);
        effects.dwROP = SRCCOPY;
        source = field->surface;
        target = field->parent->surface;
        break;
    }
    case UIELEMENT_LIST:
        listbox_draw((UIScrollableList *)element);
        return;
    case UIELEMENT_SCROLLBAR:
        scrollbar_draw((UIScrollbar *)element);
        return;
    default:
        return;
    }
    target->Blt(&field->area, source->surface, &from, DDBLT_WAIT | DDBLT_ROP, &effects);
}
