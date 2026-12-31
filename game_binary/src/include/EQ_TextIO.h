// EQ_TextIO.h -- shared class header.
// One object: InitOverlays 0x00544b75 `new` (0x208 bytes, ctor argument = another overlay's handle), pointer in
// 0x007f9518. Base EQ_Overlay; the vtable overrides all four slots. Names: the Mac binary where the label matches;
// the three overrides carry the base's names (C++ needs them; the Mac lists EQ_TextIO::ProcessButton / Activate /
// Deactivate); else the label without the class prefix. Signatures: the definers'. Fields stay in each definer's
// own view.
#ifndef EQ_TEXTIO_H
#define EQ_TEXTIO_H

#include "EQ_Overlay.h"

class EQ_TextIO : public EQ_Overlay {   // vtable 0x005e79ac (4 slots)
public:
    EQ_TextIO(int);                                                // 0x00498fef
    virtual void ProcessButton(short, short);                      // slot 0: 0x0049a2c6 (was HandleTextIOCommand)
    virtual void Activate();                                       // slot 1: 0x0049992a (was InitializeTextOverlay)
    virtual void Deactivate();                                     // slot 2: 0x00499eb0 (was ResetTextIO)
    virtual ~EQ_TextIO();                                          // 0x00499282; slot 3: scalar deleting dtor 0x00499266
    void DefineImages();                                           // 0x00499341
    void MouseMove(short, short);                                  // 0x00499ec2
    void dsp_input(char*);                                         // 0x0049a6db (char*: Mac, PPC)
    void draw(char*);                                              // 0x0049a6e7
    void up_display();                                             // 0x0049b7c6
    void bottom();                                                 // 0x0049b840 (Mac's and PPC's name; ours: ResetTextBufferAndUpdateDisplay)
    void ResetChatBufferToTop();                                   // 0x0049b88e
    void ScrollTextBufferDown();                                   // 0x0049b929
    void scrollTextBufferUp();                                     // 0x0049b9a1
    void add_text(char*, short, int);                              // 0x0049ba35 (Mac's and PPC's name; ours: ProcessTextWithWordWrapping)
    void new_line(char*, int, int, short, int);                    // 0x0049bba5 (Mac's and PPC's name; ours: AddTextToChatBuffer)
    int ClearRawTextBuffer();                                      // 0x0049bc70 (our binary's and Mac's name; ours: B)
    void UpdateBufferFromRawTextLines();                           // 0x0049bca4
    int AddNewRawTextLine(char*, int);                             // 0x0049bd27 (Mac's and PPC's name; ours: ProcessTextForChatBuffer)
    int GetRawTextLine(char*, char**, int*);                       // 0x0049be12 (our binary's and PPC's name; ours: ProcessTextBufferEntry)

    short ChatTextX;                // +0x80 draw writes the chat lines at this - 5
    short ChatTextY;                // +0x82 draw writes the chat lines upward from it
    short InputAltX;                // +0x84 draw writes the input line at this - 0xF on one path
    short InputY;                   // +0x86 draw writes the input line at it
    int*  ThumbRect;                // +0x88 the scroll thumb's button rect (Activate points it at a button's rect; the scroll functions move it)
    int   Unknown08C[4];            // +0x8C unknown: only the ctor sets it (SetRect 0x1FD,0x15E,0x207,0x1C5)
    int   InputSlideRect[4];        // +0x9C draw puts one of three images here by InputSlide (the ctor sets it)
    int   ScrollUpRect[4];          // +0xAC the scroll-up arrow (button 0)
    int   ScrollDownRect[4];        // +0xBC the scroll-down arrow (button 1)
    int   ThumbDestRect[4];         // +0xCC where the thumb draws (button 2; copied from ThumbRect after every scroll)
    int   MoveHandleRect[4];        // +0xDC button 3, an 8 by 8 corner: ProcessButton action 3 moves the window
    int   ResizeHandleRect[4];      // +0xEC button 4, the opposite corner: ProcessButton action 4 resizes the window
    int   Unknown0FC[4];            // +0xFC unknown: Activate's button 5 (classic layout only); no other reader
    int   Unknown10C[4];            // +0x10C unknown: Activate's button 6 (classic layout only); no other reader
    int   ChannelRect[4];           // +0x11C draw writes the channel name (g_0x0079859c) at left + 2, top (Activate sets it)
    char  Unknown12C[0x20];         // +0x12C unknown: no access found in our code
    int   Unknown14C[4];            // +0x14C unknown: Activate's button 10 rect
    int   WindowRect[4];            // +0x15C the window from its saved position (draw sets it, same values as DestRect)
    int   CursorPos;                // +0x16C the caret in the input line
    int   CursorMax;                // +0x170 raised to CursorPos, capped at the text length
    short ThumbHeight;              // +0x174 the thumb's height (bottom = top + this)
    short ThumbMinY;                // +0x176 MouseMove clamps the thumb to it
    short ThumbMaxY;                // +0x178 MouseMove clamps the thumb to it
    short ThumbTravel;              // +0x17A ThumbMaxY - ThumbMinY: scales the line count to pixels
    short Languages[32];            // +0x17C the languages the character knows (Activate fills them; -1 = none), indexed by LanguageIndex
    char  Unknown1BC[0x24];         // +0x1BC unknown: no access found in our code
    short InputSlide;               // +0x1E0 the input line's slide-in step (RealRender_World walks it 0..3; draw draws the input at 3)
    short PressedButton;            // +0x1E2 the button held down (ProcessButton stores it while MouseDown)
    short Unknown1E4;               // +0x1E4 unknown: LMouseUp stores the mouse result; no reader
    short Unknown1E6;               // +0x1E6 unknown: only 0 is stored
    short Unknown1E8;               // +0x1E8 unknown: only the ctor stores it (-1)
    char  Unknown1EA[0x2];          // +0x1EA unknown: no access found in our code
    int   NeedsRedraw;              // +0x1EC set to have draw redo the chat window
    char  Unknown1F0;               // +0x1F0 unknown: the ctor stores 1; Activate clears it if set, its only test
    char  InputActive;              // +0x1F1 the input line is open (ProcessChat / ProcessButton test it; Deactivate clears it)
    short LanguageIndex;            // +0x1F2 the language in use, an index into Languages
    char  Unknown1F4[0x4];          // +0x1F4 unknown: no access found in our code
    int   MouseDown;                // +0x1F8 set while the mouse is down on the window (LMouseDown, before MouseUp)
    char  Unknown1FC[0x4];          // +0x1FC unknown: no access found in our code
    int   ThumbDragging;            // +0x200 the thumb is being dragged (ProcessButton sets it on button 2; MouseMove acts while set)
    int   Unknown204;               // +0x204 unknown: only the ctor stores it (0)
};                                                                 // 0x208 bytes

#define g_pTextIO g_0x007f9518         // 0x007f9518  the chat window (CEverQuest::InitOverlays news it); declared EQ_TextIO* where used

// The globals the aliases above name, declared once here for every includer (Replace local extern lists).
extern "C" EQ_TextIO* g_0x007f9518;   // g_pTextIO

#endif // EQ_TEXTIO_H
