// Text.h -- drawing text, input fields and text boxes (0x1000ab50..0x1000c81a). The names are ours. The functions that UI uses too are
// declared in UI.h.
#ifndef TEXT_H
#define TEXT_H

#include "UI.h"
#include "Fonts.h"
#include "TextStyles.h"

// textbox_add_text's last argument
#define TEXTADD_NO_DRAW 1               // the new text isn't drawn, but a full box still moves on and is drawn (0x1000c190); every caller passes it
#define TEXTADD_NO_COLORS 2             // color codes are shown as text

struct UITextRun {                      // 0x10 bytes, malloc'd: a piece of a line in one color
    wchar_t code;                       // +0x00: the letter of its color (TextStyles.h), a space for no change, or 0: then color counts
    int color;                          // +0x04
    int width;                          // +0x08: in pixels
    wchar_t *text;                      // +0x0c: room for 160 characters, malloc'd
};

struct UITextLine {                     // 0x18 bytes, malloc'd
    int number;                         // +0x00: how many lines came before it, those thrown away too
    HFONT font;                         // +0x04
    int height;                         // +0x08: nothing reads it
    LinkedList runs;                    // +0x0c: of UITextRun
};

struct UITextBox {                      // 0x44 bytes, malloc'd: text in lines, which can be scrolled
    UISurface *parent;                  // +0x00: the surface it is drawn on
    int left;                           // +0x04
    int top;                            // +0x08
    int right;                          // +0x0c
    int bottom;                         // +0x10
    int maxLines;                       // +0x14: with more, the oldest is thrown away
    int lineCount;                      // +0x18: how many lines it got since it was last empty, those thrown away too
    LinkedList lines;                   // +0x1c: of UITextLine
    LinkedListNode *firstShown;         // +0x28: the uppermost line in view, a node of lines
    int linesShown;                     // +0x2c: how many lines there is room for
    UISurface *background;              // +0x30: what the screen showed behind it
    int color;                          // +0x34: of text without a color code
    HFONT font;                         // +0x38
    int lineHeight;                     // +0x3c: in pixels
    UIScrollbar *scrollbar;             // +0x40: 0 without one; at its end, new lines move the text on
};

extern FontManager *fontManager;        // 0x1005e1b8: the fonts by size and language

HFONT __cdecl font_get(int language, int height, int weight);
int __cdecl text_draw_centered(UISurface *surface, int x, int y, int color, const wchar_t *text, int font, int weight);
void __cdecl input_draw_row(int x, int y, int width);
void __cdecl input_draw_box(int x, int y, int width, int rows);
void __cdecl text_set_color(HDC dc, wchar_t code);
wchar_t __cdecl text_get_color_code(COLORREF color);
void __cdecl textbox_clear(UITextBox *box);
void __cdecl textbox_draw(UITextBox *box);
void __cdecl textbox_draw_line(UITextBox *box, int number);
void __cdecl textbox_scroll_line(UITextBox *box);
unsigned char __cdecl hex_digit_value(wchar_t digit);
UITextLine * __cdecl textbox_add_line(UITextBox *box);
void __cdecl textbox_make_room(UITextBox *box);
UITextRun * __cdecl textline_add_run(UITextLine *line);
UITextRun * __cdecl textline_add_run_code(UITextLine *line, wchar_t code);
UITextRun * __cdecl textline_add_run_color(UITextLine *line, int color);
void __cdecl textbox_add_text(UITextBox *box, const wchar_t *text, int flags);
void __cdecl textbox_add_empty_line(UITextBox *box);
void __cdecl textbox_add_plain_text(UITextBox *box, const wchar_t *text);
const wchar_t * __cdecl textbox_add_next_line(UITextBox *box, const wchar_t *text);
void __cdecl textbox_set_text(UITextBox *box, const wchar_t *text);

#endif
