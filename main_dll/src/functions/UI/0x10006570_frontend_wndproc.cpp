#include "UI.h"
#include "DllMain.h"

// 0x10006570 frontend_wndproc (our name, after eqgame.exe's EverQuest_wndproc) -- the window procedure of the DLL's window while its screens are
// shown: keeps the window in front and makes UIEvents from the mouse.
// Mistake of the DLL: after a list or rollout was pressed, pressedElement stays. Each time the button is let go, anywhere, it
// then posts UIEVENT_CLICK for that element again, until a button is pressed; a list or rollout that was destroyed is still read
LRESULT CALLBACK frontend_wndproc(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    PAINTSTRUCT paint;
    LinkedListNode *node;
    UIElement *element;
    bool over;
    RECT thumb;

    // some cases and branches repeat what another one does: joined, they compile to other code
    switch (message) {
    case WM_ACTIVATE:
        if ((wParam & 0xffff) == WA_INACTIVE) {
            SetForegroundWindow(frontendWindow);   // 0x101c06b4
            return 0;
        }
        break;
    case WM_CONTEXTMENU:
        return 0;
    case WM_KILLFOCUS:
    case WM_SYSKEYDOWN:
    case WM_SYSKEYUP:
    case WM_SYSCHAR:
    case WM_SYSCOMMAND:
        SetForegroundWindow(frontendWindow);   // 0x101c06b4
        return 0;
    case WM_NCACTIVATE:
        if (wParam == 0) {
            SetForegroundWindow(frontendWindow);   // 0x101c06b4
            return 0;
        }
        break;
    case WM_ACTIVATEAPP:
        if (wParam == 0) {
            SetForegroundWindow(frontendWindow);   // 0x101c06b4
            return 0;
        }
        break;
    case WM_DESTROY:
    case WM_CLOSE:
        return 0;
    case WM_KEYDOWN:
    case WM_KEYUP:
        if (wParam >= VK_LWIN && wParam <= VK_APPS)
            SetForegroundWindow(frontendWindow);   // 0x101c06b4
        return 0;
    case WM_PAINT:
        BeginPaint(window, &paint);
        EndPaint(window, &paint);
        return 0;
    case WM_LBUTTONDOWN:
        mousePosition.x = LOWORD(lParam);   // 0x1005e148
        mousePosition.y = HIWORD(lParam);   // 0x1005e148
        ClientToScreen(window, &mousePosition);   // 0x1005e148
        for (node = ((UISurface *)surfaces.last->data)->children.first; node != 0; node = node->next) {   // 0x1005e188
            element = (UIElement *)node->data;
            if (PtInRect(&element->area, mousePosition)) {   // 0x1005e148
                switch (element->type) {
                case UIELEMENT_BUTTON:
                    ((UIButton *)element)->state = UIBUTTON_PRESSED;
                    element_draw(element);
                    pressedElement = element;   // 0x1005e164
                    if (hotButton == element)   // 0x1005e03c
                        hotButton = 0;   // 0x1005e03c
                    event_post(UIEVENT_PRESS, element, mousePosition.x, mousePosition.y);   // 0x1005e148
                    return 0;
                case UIELEMENT_CHECKBOX:
                    ((UICheckbox *)element)->checked = !((UICheckbox *)element)->checked;
                    element_draw(element);
                    event_post(UIEVENT_PRESS, element, mousePosition.x, mousePosition.y);   // 0x1005e148
                    return 0;
                case UIELEMENT_ROLLOUT:
                    if (element == elementUnderMouse)   // 0x1005e168
                        elementUnderMouse = 0;   // 0x1005e168
                    if (((UIRollout *)element)->open == 0)
                        ((UIRollout *)element)->open = 1;
                    element_draw(element);
                    event_post(UIEVENT_PRESS, element, mousePosition.x, mousePosition.y);   // 0x1005e148
                    pressedElement = element;   // 0x1005e164
                    return 0;
                case UIELEMENT_INPUT:
                case UIELEMENT_INPUT_LINES:
                    input_focus((UIInputField *)element);
                    event_post(UIEVENT_PRESS, element, mousePosition.x, mousePosition.y);   // 0x1005e148
                    return 0;
                case UIELEMENT_LIST: {
                    UIScrollableList *list = (UIScrollableList *)element;
                    int row = (mousePosition.y - list->area.top) / ((list->flags & UILIST_SMALL_ROWS) ? 11 : 13);   // 0x1005e148
                    int count;

                    previousRow = list->selected;   // 0x1005e140
                    if (list->onClick != 0 && !list->onClick(UIEVENT_PRESS, list, mousePosition.x, mousePosition.y))   // 0x1005e148
                        return 0;
                    if (list->flags & UILIST_NO_SELECTION)
                        return 0;
                    count = 0;
                    for (node = list->items.first; node != 0; node = node->next)
                        count++;
                    if (list->first + row < count)
                        list->selected = list->first + row;
                    element_draw(list);
                    pressedElement = list;   // 0x1005e164
                    event_post(UIEVENT_PRESS, list, mousePosition.x, mousePosition.y);   // 0x1005e148
                    return 0;
                }
                case UIELEMENT_SCROLLBAR: {
                    UIScrollbar *scrollbar = (UIScrollbar *)element;

                    pressedScrollbar = scrollbar;   // 0x1005e17c
                    if (PtInRect(&scrollbar->down, mousePosition) && scrollbar->position < scrollbar->count - 1) {   // 0x1005e148
                        scrollbar->position++;
                        element_draw(scrollbar);
                        event_post(UIEVENT_PRESS, scrollbar, mousePosition.x, mousePosition.y);   // 0x1005e148
                        scrollRepeatTime = timeGetTime() + scrollRepeatDelay;   // 0x1005e13c, 0x10055e00
                        scrollSecondTime = timeGetTime() + scrollSecondDelay;   // 0x1005e138, 0x10055e04
                    }
                    else if (PtInRect(&scrollbar->up, mousePosition) && scrollbar->position > 0) {   // 0x1005e148
                        scrollbar->position--;
                        element_draw(scrollbar);
                        event_post(UIEVENT_PRESS, scrollbar, mousePosition.x, mousePosition.y);   // 0x1005e148
                        scrollRepeatTime = timeGetTime() + scrollRepeatDelay;   // 0x1005e13c, 0x10055e00
                        scrollSecondTime = timeGetTime() + scrollSecondDelay;   // 0x1005e138, 0x10055e04
                    }
                    else if (!scrollbar->dragging) {
                        thumb.top = scrollbar->thumbY;
                        thumb.bottom = thumb.top + scrollbar->thumb->height;
                        thumb.left = scrollbar->track.left;
                        thumb.right = thumb.left + scrollbar->thumb->width;
                        if (PtInRect(&thumb, mousePosition)) {   // 0x1005e148
                            scrollbar->dragging = true;
                            return 0;
                        }
                        scrollbar->thumbY = mousePosition.y - scrollbar->thumb->height / 2;   // 0x1005e148
                        scrollbar->dragging = true;
                        element_draw(scrollbar);
                        scrollbar->dragging = false;
                        event_post(UIEVENT_PRESS, scrollbar, mousePosition.x, mousePosition.y);   // 0x1005e148
                    }
                    return 0;
                }
                }
            }
        }
        return 0;
    case WM_LBUTTONUP:
        mousePosition.x = LOWORD(lParam);   // 0x1005e148
        mousePosition.y = HIWORD(lParam);   // 0x1005e148
        ClientToScreen(window, &mousePosition);   // 0x1005e148
        if (pressedScrollbar != 0)   // 0x1005e17c
            pressedScrollbar->dragging = false;   // 0x1005e17c
        pressedScrollbar = 0;   // 0x1005e17c
        if (pressedElement != 0) {   // 0x1005e164
            switch (pressedElement->type) {   // 0x1005e164
            case UIELEMENT_BUTTON: {
                UIButton *button = (UIButton *)pressedElement;   // 0x1005e164

                if (PtInRect(&pressedElement->area, mousePosition)) {   // 0x1005e164, 0x1005e148
                    if (hotButton != 0 && hotButton != button) {   // 0x1005e03c
                        hotButton->state = UIBUTTON_NORMAL;   // 0x1005e03c
                        element_draw(hotButton);   // 0x1005e03c
                    }
                    button->state = UIBUTTON_HOT;
                    element_draw(button);
                    hotButton = button;   // 0x1005e03c
                    event_post(UIEVENT_CLICK, button, mousePosition.x, mousePosition.y);   // 0x1005e148
                }
                else
                    button->state = UIBUTTON_NORMAL;
                element_draw(pressedElement);   // 0x1005e164
                pressedElement = 0;   // 0x1005e164
                break;
            }
            // the same line four times: with one for all four cases the compiler keeps pressedElement in another register
            case UIELEMENT_INPUT:
                event_post(UIEVENT_CLICK, pressedElement, mousePosition.x, mousePosition.y);   // 0x1005e164, 0x1005e148
                break;
            case UIELEMENT_LIST:
                event_post(UIEVENT_CLICK, pressedElement, mousePosition.x, mousePosition.y);   // 0x1005e164, 0x1005e148
                break;
            case UIELEMENT_ROLLOUT:
                event_post(UIEVENT_CLICK, pressedElement, mousePosition.x, mousePosition.y);   // 0x1005e164, 0x1005e148
                break;
            case UIELEMENT_INPUT_LINES:
                event_post(UIEVENT_CLICK, pressedElement, mousePosition.x, mousePosition.y);   // 0x1005e164, 0x1005e148
                break;
            }
        }
        return 0;
    case WM_RBUTTONDOWN:
        mousePosition.x = LOWORD(lParam);   // 0x1005e148
        mousePosition.y = HIWORD(lParam);   // 0x1005e148
        ClientToScreen(window, &mousePosition);   // 0x1005e148
        for (node = ((UISurface *)surfaces.last->data)->children.first; node != 0; node = node->next) {   // 0x1005e188
            element = (UIElement *)node->data;
            if (PtInRect(&element->area, mousePosition)) {   // 0x1005e148
                switch (element->type) {         // only one case, but an if compiles to other code
                case UIELEMENT_LIST: {
                    UIScrollableList *list = (UIScrollableList *)element;
                    int row = (mousePosition.y - list->area.top) / 13;   // 0x1005e148

                    if (row < list->rows && list->first + row < list->items.count &&
                        (list->onClick == 0 || list->onClick(UIEVENT_RIGHT_CLICK, list, mousePosition.x, mousePosition.y)))   // 0x1005e148
                        event_post(UIEVENT_RIGHT_CLICK, list, mousePosition.x, mousePosition.y);   // 0x1005e148
                    break;
                }
                }
            }
        }
        return 0;
    case WM_MOUSEMOVE:
        mousePosition.x = LOWORD(lParam);   // 0x1005e148
        mousePosition.y = HIWORD(lParam);   // 0x1005e148
        ClientToScreen(window, &mousePosition);   // 0x1005e148
        if (pressedScrollbar != 0 && pressedScrollbar->dragging) {   // 0x1005e17c
            pressedScrollbar->thumbY = mousePosition.y - pressedScrollbar->thumb->height / 2;   // 0x1005e17c, 0x1005e148
            scrollbar_draw(pressedScrollbar);   // 0x1005e17c
            event_post(UIEVENT_PRESS, pressedScrollbar, mousePosition.x, mousePosition.y);   // 0x1005e17c, 0x1005e148
        }
        over = false;
        for (node = ((UISurface *)surfaces.last->data)->children.first; node != 0; node = node->next) {   // 0x1005e188
            element = (UIElement *)node->data;
            if (PtInRect(&element->area, mousePosition)) {   // 0x1005e148
                over = true;
                switch (element->type) {
                case UIELEMENT_BUTTON:
                    if (elementUnderMouse != element) {   // 0x1005e168
                        if (hotButton != 0 && hotButton != element) {   // 0x1005e03c
                            hotButton->state = UIBUTTON_NORMAL;   // 0x1005e03c
                            element_draw(hotButton);   // 0x1005e03c
                        }
                        if (pressedElement == element) {   // 0x1005e164
                            ((UIButton *)element)->state = UIBUTTON_PRESSED;
                            element_draw(element);
                        }
                        else {
                            ((UIButton *)element)->state = UIBUTTON_HOT;
                            element_draw(element);
                        }
                        hotButton = (UIButton *)element;   // 0x1005e03c
                        elementUnderMouse = element;   // 0x1005e168
                        event_post(UIEVENT_MOUSE_ENTER, element, mousePosition.x, mousePosition.y);   // 0x1005e148
                    }
                    break;
                case UIELEMENT_CHECKBOX:
                    if (elementUnderMouse != element) {   // 0x1005e168
                        elementUnderMouse = element;   // 0x1005e168
                        event_post(UIEVENT_MOUSE_ENTER, element, mousePosition.x, mousePosition.y);   // 0x1005e148
                    }
                    break;
                case UIELEMENT_ROLLOUT:
                    if (elementUnderMouse != element) {   // 0x1005e168
                        elementUnderMouse = element;   // 0x1005e168
                        event_post(UIEVENT_MOUSE_ENTER, element, mousePosition.x, mousePosition.y);   // 0x1005e148
                    }
                    break;
                }
            }
        }
        if (!over && elementUnderMouse != 0) {   // 0x1005e168
            if (elementUnderMouse->type != UIELEMENT_BUTTON) {   // 0x1005e168
                event_post(UIEVENT_MOUSE_LEAVE, elementUnderMouse, mousePosition.x, mousePosition.y);   // 0x1005e168, 0x1005e148
                elementUnderMouse = 0;   // 0x1005e168
            }
            else {
                ((UIButton *)elementUnderMouse)->state = UIBUTTON_NORMAL;   // 0x1005e168
                element_draw(elementUnderMouse);   // 0x1005e168
                event_post(UIEVENT_MOUSE_LEAVE, elementUnderMouse, mousePosition.x, mousePosition.y);   // 0x1005e168, 0x1005e148
                hotButton = 0;   // 0x1005e03c
                elementUnderMouse = 0;   // 0x1005e168
            }
        }
        return 0;
    }
    return DefWindowProcA(window, message, wParam, lParam);
}
