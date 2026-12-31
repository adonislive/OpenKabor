// COMPILE_FLAGS: /O2
// DllMain's data. The three definitions make the twelve start-up functions below; the numbers are the compiler's own, in the
// order it makes them, and change when another object with a constructor is defined in this file.
#define DEFINES_GLOBAL_OBJECTS          // shows the inline members only this file may expand
#include "Keyboard.h"
#include "LocalizedText.h"
#include "DelayedMessage.h"

#pragma bss_seg(".datz$1007fe58")
UIKeyboard keyboard;                    // 0x1007fe58 (our name): the keys pressed
// 0x100234a0 _$E4: calls the next two parts in turn
// 0x100234b0 _$E1: the constructor
// 0x100234c0 _$E3: registers the destructor with atexit
// 0x100234d0 _$E2: the destructor

#pragma bss_seg(".datz$1007ff60")
LocalizedText eqText;                   // 0x1007ff60 (our name): the game texts
// 0x100234e0 _$E9: calls the next two parts in turn
// 0x100234f0 _$E6: the constructor
// 0x10023500 _$E8: registers the destructor with atexit
// 0x10023510 _$E7: the destructor

#pragma bss_seg(".datz$101805a0")
DelayedMessage pcDelay;                 // 0x101805a0 (the Mac client's name): the server's text while the player has to wait
// 0x10023520 _$E14: calls the next two parts in turn
// 0x10023530 _$E11: the constructor
// 0x10023540 _$E13: registers the destructor with atexit
// 0x10023550 _$E12: the destructor
