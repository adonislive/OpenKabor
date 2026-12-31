// UI.h -- eqmain's own interface code (0x10001000..0x10009f9b). 13 functions have the names that the DLL's own error texts give them; the comment
// in front of each says so. function_map\functions.csv says where the other names come from; most are ours. The names of the records, fields,
// globals and words are ours.
#ifndef UI_H
#define UI_H

#include "Surface.h"
#include "ItemList.h"
#include "Errors.h"
#include "Keyboard.h"
#include "Utf8.h"
#include "ConfigFile.h"

// What an element is: UIElement.type
#define UIELEMENT_BUTTON 0
#define UIELEMENT_INPUT 1               // input field with one line
#define UIELEMENT_LIST 2
#define UIELEMENT_SCROLLBAR 3
#define UIELEMENT_CHECKBOX 5
#define UIELEMENT_ROLLOUT 6             // dropdown menu; the DLL's texts call it a rollout
#define UIELEMENT_INPUT_LINES 8         // input field with several lines
#define UIELEMENT_INPUT_READONLY 9      // the same, but it never gets the keys

// What happened: UIEvent.type
#define UIEVENT_CLICK 0                 // the left button let go on a button; for a list or rollout let go anywhere; Enter in an input field
#define UIEVENT_PRESS 1                 // the left button pressed on it; also each time a scrollbar moves while the button is held
#define UIEVENT_RIGHT_CLICK 3           // the right button pressed on a row of a list; no screen looks for it
#define UIEVENT_KEY 4                   // a key; UIEvent.key has its character or a UIKEY_ word
#define UIEVENT_PREVIOUS_FIELD 6        // Tab or Enter with Shift, in the input field that the event names
#define UIEVENT_NEXT_FIELD 7            // Tab in the input field that the event names
#define UIEVENT_MOUSE_ENTER 8           // the mouse comes onto the element
#define UIEVENT_MOUSE_LEAVE 9           // the mouse leaves it

// UIEvent.key for the keys that aren't letters. The first three are the characters that the keyboard's tables give,
// event_get makes the others from the DIK_ numbers
#define UIKEY_BACKSPACE 8
#define UIKEY_TAB 9
#define UIKEY_ENTER 0x0d
#define UIKEY_ESCAPE 0x1b
#define UIKEY_DELETE 0x7f
#define UIKEY_LEFT 0x80
#define UIKEY_RIGHT 0x81
#define UIKEY_UP 0x82
#define UIKEY_DOWN 0x83
#define UIKEY_HOME 0x84
#define UIKEY_END 0x85
#define UIKEY_PAGE_UP 0x86
#define UIKEY_PAGE_DOWN 0x87

// UIInputField.flags
#define UIINPUT_CENTERED 1              // the text is centered
#define UIINPUT_READONLY 2              // it never gets the focus
#define UIINPUT_LINES 4                 // several lines
#define UIINPUT_DARK 8                  // on a darkened background; no screen makes one

// UIScrollableList.flags
#define UILIST_SMALL_ROWS 1             // rows of 11 pixels, not 13; no screen makes one
#define UILIST_NO_SELECTION 8           // a click doesn't select

// what getWindowsVersionCode returns
#define WINDOWS_95 0                    // also any that it doesn't know
#define WINDOWS_98 1
#define WINDOWS_ME 2
#define WINDOWS_NT3 3
#define WINDOWS_NT4 4
#define WINDOWS_2000 5
#define WINDOWS_XP 6

#define MACROFLAG_QUICK 1               // showMacroDialog: take the saved text without the dialog

// UIButton.state
#define UIBUTTON_NORMAL 0
#define UIBUTTON_PRESSED 1
#define UIBUTTON_HOT 2                  // the mouse is on it

// where button_create, button_create_standard and rollout_create put the element (their fourth argument); the names are ours
#define UIPLACE_CENTER_X    1           // in the middle of the screen, x is not used
#define UIPLACE_CENTER_Y    2           // the same for y
#define UIPLACE_INDENT      4           // 10 pixels right of x
#define UIPLACE_RIGHT       8           // its right edge 10 pixels left of x, or of the screen's edge when x is 0
#define UIPLACE_BOTTOM      0x10        // its lower edge 10 pixels above y, or above the screen's edge when y is 0

// which ready-made button button_create_standard makes: its last argument, the place in standardButtons. The sizes are those of the game's pictures
#define UISTANDARD_SMALL    0           // 88 by 34 pixels
#define UISTANDARD_MEDIUM   1           // 112 by 34
#define UISTANDARD_LARGE    2           // 228 by 34
#define UISTANDARD_EQ       3           // 192 by 80; no screen makes one
#define UISTANDARD_ANSWER   4           // 500 by 22: an answer of the voting screen

struct UIElement {                      // what every kind of element starts with; all are malloc'd
    int type;                           // +0x00: a UIELEMENT_ word
    int field_04;                       // +0x04: nothing in the DLL reads or writes it
    UISurface *parent;                  // +0x08: the surface it is drawn on
    RECT area;                          // +0x0c: its place there
};

struct UIButton : UIElement {           // 0x2c bytes
    int state;                          // +0x1c: a UIBUTTON_ word
    UISurface *images[3];               // +0x20: one for each state
};

struct UICheckbox : UIElement {         // 0x2c bytes
    int checked;                        // +0x1c
    int textWidth;                      // +0x20: the label's width and the gap before it
    UISurface *images[2];               // +0x24: not checked, checked
};

struct UITextBox;

struct UIInputField : UIElement {       // 0xa8 bytes; type is UIELEMENT_INPUT, _INPUT_LINES or _INPUT_READONLY
    int cursor;                         // +0x1c: the caret's place in text
    wchar_t *text;                      // +0x20
    int size;                           // +0x24: room in text, in characters; it takes at most size - 2
    UISurface *background;              // +0x28
    int borrowedBackground;             // +0x2c: 1 if background came from the caller: then input_destroy leaves it
    UISurface *surface;                 // +0x30: the field is put together here
    int caretShown;                     // +0x34
    unsigned int caretTime;             // +0x38: when that last changed; it blinks every half second
    wchar_t *maskedText;                // +0x3c: a * for each character, shown in place of text (passwords); 0 without
    HFONT font;                         // +0x40
    int field_44;                       // +0x44: set to 0, nothing reads it
    int color;                          // +0x48: of the text
    int flags;                          // +0x4c: UIINPUT_ words
    int caretLine;                      // +0x50: the line with the caret, from 0
    int lineStarts[0x15];               // +0x54: where in text each line begins
};

struct UIEvent {                        // malloc'd, freed by the dialog that gets it
    int type;                           // +0x00: a UIEVENT_ word
    int field_04;                       // +0x04: nothing in the DLL reads or writes it
    union {                             // +0x08
        UIElement *element;
        char key;                       // for UIEVENT_KEY
    };
    int x;                              // +0x0c: the mouse's place; nothing reads the two
    int y;                              // +0x10
};

struct UIScrollbar : UIElement {        // 0x74 bytes
    UISurface *background;              // +0x1c
    UISurface *up1;                     // +0x20
    UISurface *up2;                     // +0x24: at the first position
    UISurface *down1;                   // +0x28
    UISurface *down2;                   // +0x2c: at the last position
    UISurface *thumb;                   // +0x30
    RECT up;                            // +0x34
    RECT down;                          // +0x44
    RECT track;                         // +0x54: between the two buttons
    int count;                          // +0x64: how many positions there are
    int position;                       // +0x68: from 0
    int thumbY;                         // +0x6c
    bool dragging;                      // +0x70
};

struct UIListItem {                     // 0x20 bytes, malloc'd; a row or one more column of a row
    int width;                          // +0x00
    wchar_t *text;                      // +0x04
    int index;                          // +0x08: a further column's place among them, 0 for a row; nothing reads it
    int field_0c;                       // +0x0c: set to 0, nothing reads it
    int color;                          // +0x10
    LinkedList columns;                 // +0x14: the further columns
};

struct UIScrollableList : UIElement {   // 0x48 bytes
    LinkedList items;                   // +0x1c
    int flags;                          // +0x28: UILIST_ words
    int first;                          // +0x2c: first row shown
    int rows;                           // +0x30: number of rows shown
    int selected;                       // +0x34: -1 none
    int (__cdecl *onClick)(int type, UIScrollableList *list, int x, int y);  // +0x38: asked first, its answer 0 stops the click; no list has one
    int color;                          // +0x3c: nothing reads it, every row has its own color
    UISurface *background;              // +0x40
    UISurface *highlight;               // +0x44: drawn under the selected row
};

struct UIRollout : UIElement {          // 0x38 bytes
    int open;                           // +0x1c
    UISurface *images[2];               // +0x20: closed, and the frame of the open list
    short selected;                     // +0x28
    unsigned int count;                 // +0x2c: how many texts items has
    RegisterEntry *items;               // +0x30
    short rows;                         // +0x34: rows shown with a scrollbar, 0 for all of them without one
    bool pairs;                         // +0x36: the items are value and text by turns
    bool ownsItems;                     // +0x37
};

struct UIButtonImages {                 // the file names of a button's three pictures
    const wchar_t *normalImage;         // +0x00
    const wchar_t *pressedImage;        // +0x04
    const wchar_t *hotImage;            // +0x08
};

extern UIButtonImages standardButtons[];       // 0x100550e8: the pictures of the ready-made buttons, by the UISTANDARD_ words
extern wchar_t bannerLines[][0x80];            // 0x1005df10: the banner's texts; room for one; with more, banner_read writes past the end
extern int bannerWidthShown;                   // 0x1005e010: how much of the banner's text is on the screen, in pixels
extern int bannerX;                            // 0x1005e014: the left end of the banner's text
extern SIZE bannerSize;                        // 0x1005e018: the size of bannerText
extern const wchar_t *bannerText;              // 0x1005e020: the banner's text from the first character that is still shown
extern UISurface *bannerImage;                 // 0x1005e024: the banner's picture
extern UISurface *bannerOverlay;               // 0x1005e028: the picture drawn over it, in the player's language
extern UISurface *bannerTextBackground;        // 0x1005e02c: the part of the picture under the text
extern UISurface *bannerSavedScreen;           // 0x1005e030: what the screen showed under the banner
extern unsigned int bannerLineCount;           // 0x1005e034: how many texts the server sent; 0 for no banner
extern bool bannerRunning;                     // 0x1005e038: the banner's text is moving
extern UISurface *screenSurface;               // 0x1005e1b0: 640 by 480; everything is drawn here
extern UIButton *hotButton;                    // 0x1005e03c: the button drawn in its UIBUTTON_HOT state
extern UISurface *savedScreens[];              // 0x1005e040: for each open dialog, what the screen showed before
extern UIButton *savedHotButtons[];            // 0x1005e050: for each open dialog, hotButton before it
extern UIInputField *savedFocusedFields[];     // 0x1005e060: for each open dialog, focusedField before it
extern UIElement *savedPressedElements[];      // 0x1005e070: for each open dialog, pressedElement before it
extern wchar_t enteredRoomName[0x2d];          // 0x1005e080: the name entered for a new chat room or guild; it goes on to newRoomName
extern UITextBox *waitText;                    // 0x1005e0dc: the text of the dialog that showWaitDialog opens
extern UICheckbox *privateRoomCheckbox;        // 0x1005e0e0: the checkbox "Private Channel"; 0 for a guild
extern LinkedList savedElements[];             // 0x1005e0e8: for each open dialog, the screen's elements before it
extern UIInputField *roomNameField;            // 0x1005e118: the field for enteredRoomName
extern int openDialogs;                        // 0x1005e11c: how many dialogs are open, at most 3
extern UISurface *passwordFieldImage;          // 0x1005e120: password.bmp
extern UISurface *passwordFieldBackground;     // 0x1005e124: the dialog without the password field
extern UIInputField *roomPasswordField;        // 0x1005e128: the field for roomPassword; 0 while it is hidden
extern "C" char emptyText[];                   // 0x1005e130: the empty text "" (char), zlib's and rdplib's too; not a buffer, nothing writes to it
extern unsigned int scrollSecondTime;          // 0x1005e138: one second after a scroll button was pressed; nothing reads it
extern unsigned int scrollRepeatTime;          // 0x1005e13c: when a held scroll button acts again
extern int previousRow;                        // 0x1005e140: the list's selected row before the last click; nothing reads it
extern POINT mousePosition;                    // 0x1005e148: the mouse's place on the screen, from its last message
extern unsigned int keyRepeatTime;             // 0x1005e150: when the held key repeats
extern UIKeyEvent heldKey;                     // 0x1005e154: the key that is held down
extern LinkedList waitingEvents;               // 0x1005e158: the UIEvents that event_get has not returned yet
extern UIElement *pressedElement;              // 0x1005e164: the button, list or rollout that was pressed; only a button is taken out again when it is let go
extern UIElement *elementUnderMouse;           // 0x1005e168: the button, checkbox or rollout under the mouse
extern void *uiWindow;                         // 0x1005e16c: DllMain's frontendWindow; nothing reads it
extern IDirectDraw *uiDirectDraw;              // 0x1005e170: DllMain's directDraw; makes all surfaces
extern int keyIsHeld;                          // 0x1005e178: 1 while heldKey is held down
extern bool cursorVisible;                     // 0x1005e174: the mouse cursor is drawn
extern UIScrollbar *pressedScrollbar;          // 0x1005e17c: the scrollbar that the left button was pressed on
extern UISurface *cursorBackground;            // 0x1005e180: what the screen shows under the mouse cursor
extern LinkedList surfaces;                    // 0x1005e188: all surfaces; the screen is the last one
extern UISurface *cursorImage;                 // 0x1005e194: cursor.bmp
extern IDirectDrawSurface *uiPrimarySurface;   // 0x1005e1ac: DllMain's primarySurface: what the monitor shows; screenSurface is the back buffer behind it
extern int surfaceBytes;                       // 0x1005e1b4: the size of all surfaces together, in bytes; nothing uses it
extern UIInputField *focusedField;             // 0x1005e1bc: the input field that gets the keys
// the fonts in use, then the sets for Western languages, Japanese and Korean (LANGUAGE_ in Language.h, from eqfecfg.cfg)
extern HFONT normalFont;                       // 0x1005e1c0: 14 pixels high; these five are the set of the client's language
extern HFONT smallFont;                        // 0x1005e1c4: 12
extern HFONT largeFont;                        // 0x1005e1c8: 25
extern HFONT boldFont;                         // 0x1005e1cc: 20, bold
extern HFONT smallBoldFont;                    // 0x1005e1d0: 16, bold
extern HFONT normalFontWestern;                // 0x1005e1d4: Arial, 14 pixels high; for every language but the next two
extern HFONT smallFontWestern;                 // 0x1005e1d8: 12
extern HFONT largeFontWestern;                 // 0x1005e1dc: 25
extern HFONT boldFontWestern;                  // 0x1005e1e0: 20, bold
extern HFONT smallBoldFontWestern;             // 0x1005e1e4: 16, bold
extern HFONT normalFontJapanese;               // 0x1005e1e8: MS Mincho, 10 pixels high; for LANGUAGE_JAPANESE
extern HFONT smallFontJapanese;                // 0x1005e1ec: 8
extern HFONT largeFontJapanese;                // 0x1005e1f0: 21
extern HFONT boldFontJapanese;                 // 0x1005e1f4: 16, bold
extern HFONT smallBoldFontJapanese;            // 0x1005e1f8: 12, bold
extern HFONT normalFontKorean;                 // 0x1005e1fc: Batang, 14 pixels high; for LANGUAGE_KOREAN
extern HFONT smallFontKorean;                  // 0x1005e200: 12
extern HFONT largeFontKorean;                  // 0x1005e204: 25
extern HFONT boldFontKorean;                   // 0x1005e208: 20, bold
extern HFONT smallBoldFontKorean;              // 0x1005e20c: 16, bold
extern wchar_t roomPassword[];                 // 0x10061aa4: the password of a private chat room
extern unsigned int keyRepeatDelay;            // 0x10055df8: milliseconds until a held key repeats
extern unsigned int keyRepeatInterval;         // 0x10055dfc: milliseconds between two repeats
extern unsigned int scrollRepeatDelay;         // 0x10055e00: milliseconds until a held scroll button repeats
extern unsigned int scrollSecondDelay;         // 0x10055e04: milliseconds, for scrollSecondTime, which nothing reads
extern unsigned int scrollRepeatInterval;      // 0x10055e0c: milliseconds between two steps of a held scroll button
extern const wchar_t *adapterDescriptions[];   // 0x100678e8: the display adapters' descriptions
extern int chosenAdapter;                      // 0x10067968: the number of the chosen one
extern UIKeyboard keyboard;                    // 0x1007fe58: the keys pressed
#include "LocalizedText.h"

bool __cdecl banner_open(const wchar_t *name);
void __cdecl banner_close();
void __cdecl banner_read(void *message);
void __cdecl banner_start_text();
void __cdecl banner_show(const wchar_t *name);
void __cdecl banner_update();
UIButton * __cdecl button_create_standard(UISurface *parent, int x, int y, int flags, int button);
UIButton * __cdecl button_create(UISurface *parent, int x, int y, int flags, const wchar_t *normalImage, const wchar_t *pressedImage, const wchar_t *hotImage);
UIButton * __cdecl button_create_area(UISurface *parent, int x, int y, int width, int height);
void __cdecl button_destroy(UIButton *button);
void __cdecl button_text(UIButton *button, int color, const wchar_t *text, int font, int weight);
UICheckbox * __cdecl checkbox_create(UISurface *parent, int x, int y, const wchar_t *uncheckedImage, const wchar_t *checkedImage, int checked,
                                   int color, const wchar_t *text, int font, int weight);
void __cdecl checkbox_destroy(UICheckbox *checkbox);
void __cdecl checkbox_set_other(UICheckbox *first, UICheckbox *second, UICheckbox *clicked);
short __cdecl checkbox_select(UICheckbox *clicked, UICheckbox **group, short count, UICheckbox **selected);
int __cdecl getWindowsVersionCode();
void __cdecl dialog_push();
void __cdecl dialog_pop();
bool __cdecl isDriverAccepted(wchar_t *driver1, wchar_t *driver2, wchar_t *version, wchar_t *description);
bool __cdecl needsLuclinWarning(int flags);
bool __cdecl showLuclinWarningDialog(int flags);
int __cdecl showVoteDialog(UISurface *surface, const wchar_t *text, int buttons);
bool __cdecl showConfirmationDialog(UISurface *surface, const wchar_t *text, const wchar_t *yes, const wchar_t *no);
void __cdecl showRoomPasswordField();
void __cdecl hideRoomPasswordField();
bool __cdecl checkNewRoomInput();
void __cdecl requestNewRoom(bool guild);
void __cdecl showNewRoomDialog(UISurface *surface, const wchar_t *name, bool guild);
void __cdecl showRoomPasswordDialog();
bool __cdecl showTextDialog(const wchar_t *text, int unused);
bool __cdecl showChangePasswordDialog(wchar_t *password);
void __cdecl showWaitDialog(const wchar_t *text);
void __cdecl closeWaitDialog();
bool __cdecl showEndBillingDialog();
bool __cdecl showPollDialog(void *message);
bool __cdecl isMacroReserved(const char *macro);
const char * __cdecl getMacroFileName(const char *macro);
void __cdecl getMacroName(const char *macro, char *name);
void __cdecl getMacroText(const char *macro, char *text);
void __cdecl saveMacroName(const char *macro, const char *name);
void __cdecl saveMacroText(const char *macro, const char *text);
int __cdecl showMacroDialog(const char *macro, wchar_t *textToSend, int flags);
void __cdecl showMacroListDialog(wchar_t *textToSend, wchar_t *arguments);
void __cdecl showDriverWarningDialog();
DWORD __cdecl GetDXVersion();
void __cdecl setFontsByLanguage();
UISurface * __cdecl gfx_start(void *window, IDirectDraw *draw, IDirectDrawSurface *primary);
UISurface * __cdecl gfx_init();
void __cdecl gfx_end();
void __cdecl event_clear(int unused);
void __cdecl gfx_update();
UIEvent * __cdecl event_get();
void __cdecl event_post(int type, void *element, int x, int y);
void __cdecl scrollbar_repeat();
void __cdecl element_destroy_all(UISurface *surface);
void __cdecl element_destroy(void *element);
void __cdecl element_draw(void *drawn);
void __cdecl title_text(UISurface *surface, const wchar_t *name, int x, int y);
bool __cdecl intro_key_pressed();
UIScrollableList * __cdecl listbox_create(UISurface *parent, int x, int y, int width, int height, int flags, int color);
void __cdecl listbox_destroy(UIScrollableList *list);
void __cdecl listbox_draw(UIScrollableList *list);
UIListItem * __cdecl listbox_add_row(UIScrollableList *list, int width, const wchar_t *text, int index, int color);
UIListItem * __cdecl listbox_add_column(UIScrollableList *list, UIListItem *item, int width, const wchar_t *text, int color);
UIListItem * __cdecl listbox_get_row(UIScrollableList *list, int index);
void __cdecl listbox_clear(UIScrollableList *list);
void __cdecl listbox_remove_row(UIScrollableList *list, UIListItem *item);
UIListItem * __cdecl listbox_get_selected_row(UIScrollableList *list);
int __cdecl listbox_get_selected_index(UIScrollableList *list);
void __cdecl listbox_scroll_to(UIScrollableList *list, int index);
void __cdecl listbox_scroll_to_end(UIScrollableList *list);
UIRollout * __cdecl rollout_create_from_text(UISurface *parent, int x, int y, int flags, const wchar_t *selected, int count, const wchar_t *text, bool pairs);
UIRollout * __cdecl rollout_create(UISurface *parent, int x, int y, int flags, const wchar_t *selected, RegisterEntry *items, bool pairs, bool ownsItems);
void __cdecl rollout_destroy(UIRollout *rollout);
wchar_t * __cdecl rollout_get_text(UIRollout *rollout, int index);
wchar_t * __cdecl rollout_get_value(UIRollout *rollout, int index);
unsigned int __cdecl rollout_find(UIRollout *rollout, const wchar_t *text);
void __cdecl rollout_select(UIRollout *rollout, int index);
void __cdecl rollout_select_text(UIRollout *rollout, const wchar_t *text);
short __cdecl rollout_open(UIRollout *rollout);
void __cdecl rollout_draw(UIRollout *rollout);
void __cdecl rollout_set_rows(UIRollout *rollout, short rows, short selected);
short __cdecl rollout_open_scrolling(UIRollout *rollout);
void __cdecl scrollbar_draw(UIScrollbar *scrollbar);
UIScrollbar * __cdecl scrollbar_create(UISurface *parent, int x, int y, int width, int height, UISurface *background);
void __cdecl scrollbar_destroy(UIScrollbar *scrollbar);
bool __cdecl surface_fillcolor(UISurface *surface, COLORREF color);

// outside this module
UISurface * __cdecl surface_load_cached(const wchar_t *name, int bitsPerPixel);
void __cdecl surface_darken(UISurface *surface);
bool __cdecl GetRGB16(UISurface *surface, UIColorFormat *format);
unsigned short __cdecl convertRGBToPixelFormat(int red, int green, int blue);
int __cdecl text_fit_font(UISurface *surface, int width, int height, const wchar_t *text, int font, int weight);
int __cdecl font_select(HDC dc, int font, int weight);
int __cdecl text_draw(UISurface *surface, int x, int y, int color, const wchar_t *text, int font, int weight);
UIInputField * __cdecl input_create(UISurface *parent, int x, int y, int width, int height, int size, UISurface *background,
                                       int font, int color, int flags);
void __cdecl input_draw_frame_lines(int x, int y, int width, int height);
void __cdecl input_draw_frame(int x, int y, int width);
void __cdecl input_make_password(UIInputField *field);
void __cdecl input_focus(UIInputField *field);
void __cdecl input_insert(UIInputField *field, const wchar_t *text, bool redraw);
void __cdecl input_destroy(UIInputField *field);
void __cdecl input_clear(UIInputField *field);
void __cdecl text_draw_wrapped(UISurface *surface, int x, int y, int width, int color, const wchar_t *text, int font, int weight,
                               int *lines, const wchar_t **last, int lineHeight);
UITextBox * __cdecl textbox_create(UISurface *parent, int x, int y, int width, int height, int maxLines, int color, HFONT font, UIScrollbar *scrollbar);
void __cdecl textbox_destroy(UITextBox *box);
void __cdecl textbox_add_lines(UITextBox *box, const wchar_t *text);
void __cdecl textbox_printf(UITextBox *box, const wchar_t *text, ...);
short __cdecl processLoginMessages();
char * __cdecl convertWideStringToBytes(const wchar_t *from, char *to, int size);
const wchar_t * __cdecl getLocalizedImageName(const wchar_t *name);
void __cdecl sendNetworkCommand(int command);
void __cdecl sendPackedMessage();
int __cdecl SisaServerMsgLoop();
void __cdecl sendNewRoomRequest(const wchar_t *name, const wchar_t *password);
void __cdecl resetNewRoomKind();
bool __cdecl clearIfOnlySpaces(wchar_t *text);
void __cdecl pack_begin(int code);
void __cdecl pack_long(int value);
void __cdecl pack_string(const char *text);
void __cdecl unpack_begin(void *message);
unsigned int __cdecl unpack_long();
char * __cdecl unpack_string();

#endif
