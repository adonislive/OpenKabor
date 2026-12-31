// COMPILE_FLAGS: /O2
// UI: the zero-filled variables from 0x1005df10 to 0x1005e20c. The section names give them their addresses. "= 0" would put a variable elsewhere,
// unless data_seg names the same section too; then VC6 also keeps the variables in the order of the lines, which it does not do otherwise. Variables
// that share one 4-byte word need that order, so they have both. What the variables are for: the modules' headers.
#include "UI.h"
#include "Image.h"
#include "Surface.h"
#include "Text.h"

// These four share a section, so that the first starts on a multiple of 8, as in the DLL (the SIZE asks for it).
#pragma bss_seg(".datz$1005df10")
#pragma data_seg(".datz$1005df10")
wchar_t bannerLines[1][0x80] = {0};     // 0x1005df10 (our name): the banner's texts; room for one; with more, banner_read writes past the end
int bannerWidthShown = 0;               // 0x1005e010 (our name): how much of the banner's text is on the screen, in pixels
int bannerX = 0;                        // 0x1005e014 (our name): the left end of the banner's text
SIZE bannerSize = {0};                  // 0x1005e018 (our name): the size of bannerText
#pragma data_seg()
#pragma bss_seg(".datz$1005e020")
const wchar_t *bannerText;              // 0x1005e020 (our name): the banner's text from the first character that is still shown
#pragma bss_seg(".datz$1005e024")
UISurface *bannerImage;                 // 0x1005e024 (our name): the banner's picture
#pragma bss_seg(".datz$1005e028")
UISurface *bannerOverlay;               // 0x1005e028 (our name): the picture drawn over it, in the player's language
#pragma bss_seg(".datz$1005e02c")
UISurface *bannerTextBackground;        // 0x1005e02c (our name): the part of the picture under the text
#pragma bss_seg(".datz$1005e030")
UISurface *bannerSavedScreen;           // 0x1005e030 (our name): what the screen showed under the banner
#pragma bss_seg(".datz$1005e034")
unsigned int bannerLineCount;           // 0x1005e034 (our name): how many texts the server sent; 0 for no banner
#pragma bss_seg(".datz$1005e038")
bool bannerRunning;                     // 0x1005e038 (our name): the banner's text is moving
#pragma bss_seg(".datz$1005e03c")
UIButton *hotButton;                    // 0x1005e03c (our name): the button drawn in its UIBUTTON_HOT state
#pragma bss_seg(".datz$1005e040")
UISurface *savedScreens[4];             // 0x1005e040 (our name): for each open dialog, what the screen showed before
#pragma bss_seg(".datz$1005e050")
UIButton *savedHotButtons[4];           // 0x1005e050 (our name): for each open dialog, hotButton before it
#pragma bss_seg(".datz$1005e060")
UIInputField *savedFocusedFields[4];    // 0x1005e060 (our name): for each open dialog, focusedField before it
#pragma bss_seg(".datz$1005e070")
UIElement *savedPressedElements[4];     // 0x1005e070 (our name): for each open dialog, pressedElement before it
#pragma bss_seg(".datz$1005e080")
wchar_t enteredRoomName[0x2d];          // 0x1005e080 (our name): the name entered for a new chat room or guild; it goes on to newRoomName
#pragma bss_seg(".datz$1005e0dc")
UITextBox *waitText;                    // 0x1005e0dc (our name): the text of the dialog that showWaitDialog opens
#pragma bss_seg(".datz$1005e0e0")
UICheckbox *privateRoomCheckbox;        // 0x1005e0e0 (our name): the checkbox "Private Channel"; 0 for a guild
#pragma bss_seg(".datz$1005e0e8")
LinkedList savedElements[4];            // 0x1005e0e8 (our name): for each open dialog, the screen's elements before it
#pragma bss_seg(".datz$1005e118")
UIInputField *roomNameField;            // 0x1005e118 (our name): the field for enteredRoomName
#pragma bss_seg(".datz$1005e11c")
int openDialogs;                        // 0x1005e11c (our name): how many dialogs are open, at most 3
#pragma bss_seg(".datz$1005e120")
UISurface *passwordFieldImage;          // 0x1005e120 (our name): password.bmp
#pragma bss_seg(".datz$1005e124")
UISurface *passwordFieldBackground;     // 0x1005e124 (our name): the dialog without the password field
#pragma bss_seg(".datz$1005e128")
UIInputField *roomPasswordField;        // 0x1005e128 (our name): the field for roomPassword; 0 while it is hidden
#pragma bss_seg(".datz$1005e12c")
wchar_t emptyWideText[2];               // 0x1005e12c (our name): the empty text L"" (wchar_t); not a buffer, nothing writes to it
#pragma bss_seg(".datz$1005e130")
extern "C" { char emptyText[8]; }       // 0x1005e130 (our name): the empty text "" (char), zlib's and rdplib's too; not a buffer, nothing writes to it
#pragma bss_seg(".datz$1005e138")
unsigned int scrollSecondTime;          // 0x1005e138 (our name): one second after a scroll button was pressed; nothing reads it
#pragma bss_seg(".datz$1005e13c")
unsigned int scrollRepeatTime;          // 0x1005e13c (our name): when a held scroll button acts again
#pragma bss_seg(".datz$1005e140")
int previousRow;                        // 0x1005e140 (our name): the list's selected row before the last click; nothing reads it
#pragma bss_seg(".datz$1005e148")
POINT mousePosition;                    // 0x1005e148 (our name): the mouse's place on the screen, from its last message
#pragma bss_seg(".datz$1005e150")
unsigned int keyRepeatTime;             // 0x1005e150 (our name): when the held key repeats
#pragma bss_seg(".datz$1005e154")
UIKeyEvent heldKey;                     // 0x1005e154 (our name): the key that is held down
#pragma bss_seg(".datz$1005e158")
LinkedList waitingEvents;               // 0x1005e158 (our name): the UIEvents that event_get has not returned yet
#pragma bss_seg(".datz$1005e164")
UIElement *pressedElement;              // 0x1005e164 (our name): the button, list or rollout that was pressed;
                                        // only a button is taken out again when it is let go
#pragma bss_seg(".datz$1005e168")
UIElement *elementUnderMouse;           // 0x1005e168 (our name): the button, checkbox or rollout under the mouse
#pragma bss_seg(".datz$1005e16c")
void *uiWindow;                         // 0x1005e16c (our name): DllMain's frontendWindow; nothing reads it
#pragma bss_seg(".datz$1005e170")
IDirectDraw *uiDirectDraw;              // 0x1005e170 (our name): DllMain's directDraw; makes all surfaces
#pragma bss_seg(".datz$1005e174")
bool cursorVisible;                     // 0x1005e174 (our name): the mouse cursor is drawn
#pragma bss_seg(".datz$1005e178")
int keyIsHeld;                          // 0x1005e178 (our name): 1 while heldKey is held down
#pragma bss_seg(".datz$1005e17c")
UIScrollbar *pressedScrollbar;          // 0x1005e17c (our name): the scrollbar that the left button was pressed on
#pragma bss_seg(".datz$1005e180")
UISurface *cursorBackground;            // 0x1005e180 (our name): what the screen shows under the mouse cursor
#pragma bss_seg(".datz$1005e188")
LinkedList surfaces;                    // 0x1005e188 (our name): all surfaces; the screen is the last one
#pragma bss_seg(".datz$1005e194")
UISurface *cursorImage;                 // 0x1005e194 (our name): cursor.bmp
#pragma bss_seg(".datz$1005e198")
int pixelFormat;                        // 0x1005e198 (our name): the screen's pixels, a PIXELFORMAT_ word
#pragma bss_seg(".datz$1005e1a0")
UIColorFormat colorFormat;              // 0x1005e1a0 (our name): how the screen's pixels hold a color
#pragma bss_seg(".datz$1005e1ac")
IDirectDrawSurface *uiPrimarySurface;   // 0x1005e1ac (our name): DllMain's primarySurface: what the monitor shows; screenSurface is the back buffer behind it
#pragma bss_seg(".datz$1005e1b0")
UISurface *screenSurface;               // 0x1005e1b0 (our name): 640 by 480; everything is drawn here
#pragma bss_seg(".datz$1005e1b4")
int surfaceBytes;                       // 0x1005e1b4 (our name): the size of all surfaces together, in bytes; nothing uses it
#pragma bss_seg(".datz$1005e1b8")
FontManager *fontManager;               // 0x1005e1b8 (our name): the fonts by size and language
#pragma bss_seg(".datz$1005e1bc")
UIInputField *focusedField;             // 0x1005e1bc (our name): the input field that gets the keys
#pragma bss_seg(".datz$1005e1c0")
HFONT normalFont;                       // 0x1005e1c0 (our name): 14 pixels high; these five are the set of the client's language
#pragma bss_seg(".datz$1005e1c4")
HFONT smallFont;                        // 0x1005e1c4 (our name): 12
#pragma bss_seg(".datz$1005e1c8")
HFONT largeFont;                        // 0x1005e1c8 (our name): 25
#pragma bss_seg(".datz$1005e1cc")
HFONT boldFont;                         // 0x1005e1cc (our name): 20, bold
#pragma bss_seg(".datz$1005e1d0")
HFONT smallBoldFont;                    // 0x1005e1d0 (our name): 16, bold
#pragma bss_seg(".datz$1005e1d4")
HFONT normalFontWestern;                // 0x1005e1d4 (our name): Arial, 14 pixels high; for every language but the next two
#pragma bss_seg(".datz$1005e1d8")
HFONT smallFontWestern;                 // 0x1005e1d8 (our name): 12
#pragma bss_seg(".datz$1005e1dc")
HFONT largeFontWestern;                 // 0x1005e1dc (our name): 25
#pragma bss_seg(".datz$1005e1e0")
HFONT boldFontWestern;                  // 0x1005e1e0 (our name): 20, bold
#pragma bss_seg(".datz$1005e1e4")
HFONT smallBoldFontWestern;             // 0x1005e1e4 (our name): 16, bold
#pragma bss_seg(".datz$1005e1e8")
HFONT normalFontJapanese;               // 0x1005e1e8 (our name): MS Mincho, 10 pixels high; for LANGUAGE_JAPANESE
#pragma bss_seg(".datz$1005e1ec")
HFONT smallFontJapanese;                // 0x1005e1ec (our name): 8
#pragma bss_seg(".datz$1005e1f0")
HFONT largeFontJapanese;                // 0x1005e1f0 (our name): 21
#pragma bss_seg(".datz$1005e1f4")
HFONT boldFontJapanese;                 // 0x1005e1f4 (our name): 16, bold
#pragma bss_seg(".datz$1005e1f8")
HFONT smallBoldFontJapanese;            // 0x1005e1f8 (our name): 12, bold
#pragma bss_seg(".datz$1005e1fc")
HFONT normalFontKorean;                 // 0x1005e1fc (our name): Batang, 14 pixels high; for LANGUAGE_KOREAN
#pragma bss_seg(".datz$1005e200")
HFONT smallFontKorean;                  // 0x1005e200 (our name): 12
#pragma bss_seg(".datz$1005e204")
HFONT largeFontKorean;                  // 0x1005e204 (our name): 25
#pragma bss_seg(".datz$1005e208")
HFONT boldFontKorean;                   // 0x1005e208 (our name): 20, bold
#pragma bss_seg(".datz$1005e20c")
HFONT smallBoldFontKorean;              // 0x1005e20c (our name): 16, bold
#pragma bss_seg()
