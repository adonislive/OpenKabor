// Keyboard.h -- reading the keyboard with DirectInput 8 (0x10033ec0..0x10034351). The key tables have MMOBUGS's names for the same three
// tables in eqgame.exe (its CDIMap reads the same Keyboard.txt); all other names are ours.
#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <windows.h>
#include <dinput.h>

// UIKeyEvent.flags
#define KEYFLAG_LEFT_ALT 1
#define KEYFLAG_RIGHT_ALT 2
#define KEYFLAG_LEFT_SHIFT 4
#define KEYFLAG_RIGHT_SHIFT 8
#define KEYFLAG_SHIFT 0x0c              // either Shift key
#define KEYFLAG_RELEASED 0x80           // the key goes up; without it, down

struct UIKeyEvent {
    unsigned char key;                  // +0x00: a DIK_ number
    unsigned char flags;                // +0x01: KEYFLAG_; for a key that goes up, the Alt and Shift keys held when it went down
};

struct UIKeyboard {                           // 0x108 bytes (our name); the only one is keyboard (0x1007fe58)
#ifdef DEFINES_GLOBAL_OBJECTS                 // set by DllMain_data.cpp only: if every file saw these two, the code of
    UIKeyboard() { device = 0; held = 0; }    // 0x100044f0 and 0x1001fc80 would change. Expanded at 0x100234b0
    ~UIKeyboard() { close(); }                // expanded at 0x100234d0
#endif
    int open(HINSTANCE instance, HWND window);
    void close();
    bool getKeyEvent(UIKeyEvent *event);
    char getCharacter(const UIKeyEvent *event);

    unsigned char held;                 // +0x00: the Alt and Shift keys that are down now, KEYFLAG_
    IDirectInputDevice8W *device;       // +0x04: the keyboard
    unsigned char heldAtPress[256];     // +0x08: for each key, what held was when it went down
};

extern IDirectInput8W *directInput;     // 0x10295ab4: DirectInput itself, which makes the device
extern char mKeymapArray[256];          // 0x10059a08: the character of each key, 0 for none; Keyboard.txt replaces all three tables
extern char mKeymapShiftArray[256];     // 0x10059b08: with Shift
extern char mKeymapAltArray[256];       // 0x10295ab8: with the right Alt key; empty unless Keyboard.txt has a third table

#endif
