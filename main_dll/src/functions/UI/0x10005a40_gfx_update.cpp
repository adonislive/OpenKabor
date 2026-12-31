#include "UI.h"

// 0x10005a40 -- brings what was drawn to the monitor: makes the caret blink, draws the mouse cursor, flips the buffers and puts back what was
// under the cursor
void __cdecl gfx_update()
{
    LinkedListNode *node, *child;
    UISurface *surface;
    UIInputField *field;
    unsigned int now;
    RECT to, from;
    POINT mouse;
    DDBLTFX effects;

    now = timeGetTime();
    for (node = surfaces.first; node != 0; node = node->next) {   // 0x1005e188
        surface = (UISurface *)node->data;
        for (child = surface->children.first; child != 0; child = child->next) {
            field = (UIInputField *)child->data;   // any element; the next line looks at its type
            if ((field->type == UIELEMENT_INPUT || field->type == UIELEMENT_INPUT_LINES) && focusedField == field &&   // 0x1005e1bc
                now - field->caretTime > 500) {
                field->caretTime = now;
                field->caretShown = !field->caretShown;
                element_draw(field);
            }
        }
        if (surface->front != 0) {
            if (cursorVisible) {   // 0x1005e174
                GetCursorPos(&mouse);
                to.left = mouse.x;
                to.top = mouse.y;
                to.right = mouse.x + cursorImage->width;   // 0x1005e194
                to.bottom = mouse.y + cursorImage->height;   // 0x1005e194
                from.left = 0;
                from.top = 0;
                from.right = cursorImage->width;   // 0x1005e194
                from.bottom = cursorImage->height;   // 0x1005e194
                effects.dwSize = sizeof(effects);
                effects.dwROP = SRCCOPY;
                if (to.bottom >= 0x1df) {
                    to.bottom = 0x1df;
                    from.bottom = to.bottom - to.top;
                }
                if (to.right >= 0x27f) {
                    to.right = 0x27f;
                    from.right = to.right - to.left;
                }
                cursorBackground->surface->Blt(&from, surface->surface, &to, DDBLT_WAIT | DDBLT_ROP, &effects);   // 0x1005e180
                surface->surface->Blt(&to, cursorImage->surface, &from, DDBLT_WAIT | DDBLT_ROP | DDBLT_KEYSRC, &effects);   // 0x1005e194
                surface->front->Flip(0, DDFLIP_WAIT);
                surface->surface->Blt(&to, cursorBackground->surface, &from, DDBLT_WAIT | DDBLT_ROP, &effects);   // 0x1005e180
            }
            else
                surface->front->Flip(0, DDFLIP_WAIT);
        }
    }
}
