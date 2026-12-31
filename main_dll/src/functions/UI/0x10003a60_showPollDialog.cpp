#include <ctype.h>
#include <string.h>
#include <stdlib.h>
#include "UI.h"
#include "SisaMsg.h"
#include "TextStyles.h"

// 0x10003a60 -- shows the server's poll and sends the choice. The message has the poll's number, its question and how many lines follow; each
// line has a number, the number of the line above it that it belongs to (0 for none), 1 when the player types an answer there, and its
// text. A line that others belong to can't be chosen. Returns true when the server ends the session; no caller looks at that.
// Mistakes of the DLL: the array fields is never freed; a question of 0x100 characters or more runs over the array text; and it measures the text at
// last, which points into a buffer of text_draw_wrapped that is gone by then
bool __cdecl showPollDialog(void *message)
{
    wchar_t text[0x100];
    unsigned int *ids;
    unsigned int *parents;
    bool *selectable;
    int *types;
    UICheckbox **checkboxes;
    UISurface **marks;
    UIInputField **fields;
    POINT *points;
    UISurface *background, *unmarked, *marked;
    UIButton *vote, *cancel;
    UIEvent *event;
    unsigned int poll, count, i, j, k, n;
    int lines, x, y, width, font;
    HDC dc;
    bool done, result;

    dialog_push();
    done = false;
    result = false;
    unpack_begin(message);
    poll = unpack_long();
    wcscpy(text, IncommingConvert(unpack_string()));
    if (wcscmp(text, emptyWideText) == 0) {   // 0x1005e12c
        dialog_pop();
        return false;
    }
    background = surface_load_cached(L"news.bmp", 0x10);
    surface_blit(screenSurface, 0, 0, background, 0, 0, 0x280, 0x1e0, 0);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txpoll.bmp"), 0, 0);   // 0x1005e1b0
    text_draw_wrapped(screenSurface, 0x3c, 0x50, 0x200, TEXTCOLOR_BLUE, text, 0xe, 0, &lines, 0, -1);   // 0x1005e1b0
    y = 0x50 + lines * 0xe + 6;
    count = unpack_long();
    ids = new unsigned int[count];
    parents = new unsigned int[count];
    selectable = new bool[count];
    types = new int[count];
    checkboxes = new UICheckbox *[count];
    marks = new UISurface *[count];
    fields = new UIInputField *[count];
    points = new POINT[count];
    unmarked = surface_load_cached(L"greybox1.bmp", 0x10);
    marked = surface_load_cached(L"chekbox2.bmp", 0x10);
    for (i = 0; i < count; i++) {
        const wchar_t *last;

        ids[i] = unpack_long();
        parents[i] = unpack_long();
        types[i] = unpack_long();
        selectable[i] = true;
        fields[i] = 0;
        x = 0x50;
        if (parents[i] != 0) {
            for (j = 0; j < count; j++) {
                if (ids[j] == parents[i]) {
                    selectable[j] = false;
                    break;
                }
            }
            x = 0x64;
        }
        points[i].x = x;
        points[i].y = y;
        last = 0;
        text_draw_wrapped(screenSurface, x, y, 0x14a, TEXTCOLOR_BLACK, IncommingConvert(unpack_string()), 0xe, 0, &lines, &last, 0xe);   // 0x1005e1b0
        y += lines * 0xe + 6;
        if (types[i] == 1) {
            SIZE size;

            background->surface->GetDC(&dc);
            font_select(dc, 0xe, 0);
            if (!GetTextExtentPoint32W(dc, last, wcslen(last), &size)) {
                size.cx = wcslen(last) * 5;
                size.cy = 0xe;
            }
            background->surface->ReleaseDC(dc);
            size.cx += 3;
            y -= 0x14;
            width = 0x244 - size.cx - x;
            input_draw_frame(x + size.cx, y, width);
            fields[i] = input_create(screenSurface, x + size.cx, y, width, size.cy, 0x101, 0, TEXTSIZE_NORMAL, TEXTCOLOR_BLACK, 0);   // 0x1005e1b0
            y += 0x14;
        }
    }
    for (i = 0; i < count; i++) {
        checkboxes[i] = 0;
        marks[i] = 0;
        // the first two branches do the same; the DLL has the call twice
        if (parents[i] != 0)
            checkboxes[i] = checkbox_create(screenSurface, points[i].x - 0x14, points[i].y, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
                0, TEXTCOLOR_DARK_BROWN, 0, TEXTSIZE_NORMAL, 0);
        else if (selectable[i])
            checkboxes[i] = checkbox_create(screenSurface, points[i].x - 0x14, points[i].y, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
                0, TEXTCOLOR_DARK_BROWN, 0, TEXTSIZE_NORMAL, 0);
        else {
            marks[i] = unmarked;
            surface_blit(screenSurface, points[i].x - 0x14, points[i].y, unmarked, 0, 0, unmarked->width, unmarked->height, 0);   // 0x1005e1b0
        }
    }
    cancel = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    vote = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[POLL_SUBMIT], 0x19, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 0x64, 0x22, eqText.strings[POLL_SKIP], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(vote, TEXTCOLOR_BLACK, eqText.strings[POLL_SUBMIT], font, 0);   // 0x1007ff60
    button_text(cancel, TEXTCOLOR_BLACK, eqText.strings[POLL_SKIP], font, 0);   // 0x1007ff60
    focusedField = 0;   // 0x1005e1bc
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!done) {
        if (SisaServerMsgLoop() == SISAMSG_QUIT) {
            result = true;
            done = true;
        }
        event = event_get();
        if (event != 0) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (vote == event->element) {
                    const wchar_t *typed;
                    bool ready = false;

                    for (i = 0; i < count; i++) {
                        if (checkboxes[i] != 0 && checkboxes[i]->checked) {
                            if (fields[i] == 0)
                                ready = true;
                            else {
                                for (typed = fields[i]->text; *typed != 0; typed++) {
                                    if (!iswspace(*typed)) {
                                        ready = true;
                                        break;
                                    }
                                }
                            }
                            break;
                        }
                    }
                    if (ready) {
                        pack_begin(SISAMSG_POLL);
                        pack_long(poll);
                        pack_long(ids[i]);
                        if (fields[i] != 0)
                            pack_string(OutgoingConvert(fields[i]->text));
                        else
                            pack_string(emptyText);   // 0x1005e130
                        sendPackedMessage();
                        gfx_update();
                        done = true;
                    }
                    else
                        showConfirmationDialog(screenSurface, eqText.strings[POLL_NO_RESPONSE_FOUND],   // 0x1005e1b0, 0x1007ff60
                                               eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1007ff60
                }
                else if (cancel == event->element) {
                    gfx_update();
                    done = true;
                }
                break;
            case UIEVENT_PRESS:
                for (n = 0; n < count; n++) {
                    if (checkboxes[n] == event->element || fields[n] == event->element) {
                        checkboxes[n]->checked = 1;
                        element_draw(checkboxes[n]);
                        if (parents[n] != 0) {
                            for (j = 0; j < count; j++) {
                                if (ids[j] == parents[n])
                                    break;
                            }
                            marks[j] = marked;
                            surface_blit(screenSurface, points[j].x - 0x14, points[j].y, marked, 0, 0,   // 0x1005e1b0
                                         marked->width, marked->height, 0);
                        }
                        if (fields[n] != 0)
                            input_focus(fields[n]);
                        else
                            focusedField = 0;   // 0x1005e1bc
                        for (j = 0; j < count; j++) {
                            if (checkboxes[j] != 0 && j != n && checkboxes[j]->checked) {
                                checkbox_set_other(checkboxes[j], checkboxes[n], 0);
                                if (parents[j] > 0 && parents[j] != parents[n]) {
                                    for (k = 0; k < count; k++) {
                                        if (ids[k] == parents[j])
                                            break;
                                    }
                                    if (marks[k] == marked) {
                                        marks[k] = unmarked;
                                        surface_blit(screenSurface, points[k].x - 0x14, points[k].y, unmarked, 0, 0,   // 0x1005e1b0
                                                     unmarked->width, unmarked->height, 0);
                                    }
                                }
                            }
                            if (fields[j] != 0 && j != n) {
                                fields[j]->caretShown = 0;
                                element_draw(fields[j]);
                            }
                        }
                    }
                }
                break;
            case UIEVENT_KEY:
                if (event->key == UIKEY_ESCAPE) {
                    gfx_update();
                    done = true;
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    if (ids != 0)
        delete[] ids;
    if (types != 0)
        delete[] types;
    if (parents != 0)
        delete[] parents;
    if (selectable != 0)
        delete[] selectable;
    if (background != 0)
        surface_release(background);
    if (marked != 0)
        surface_release(marked);
    if (unmarked != 0)
        surface_release(unmarked);
    if (checkboxes != 0) {
        for (i = 0; i < count; i++) {
            if (checkboxes[i] != 0) {
                checkbox_destroy(checkboxes[i]);
                checkboxes[i] = 0;
            }
        }
        delete[] checkboxes;
    }
    if (marks != 0) {
        for (i = 0; i < count; i++)
            marks[i] = 0;
        delete[] marks;
    }
    if (points != 0)
        delete[] points;
    if (fields != 0) {
        for (i = 0; i < count; i++) {
            if (fields[i] != 0) {
                input_destroy(fields[i]);
                fields[i] = 0;
            }
        }
    }
    if (vote != 0)
        button_destroy(vote);
    if (cancel != 0)
        button_destroy(cancel);
    cursorVisible = true;   // 0x1005e174
    dialog_pop();
    return result;
}
