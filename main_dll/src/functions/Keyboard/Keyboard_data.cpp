// COMPILE_FLAGS: /O2
// Keyboard: the zero-filled variable at 0x10295ab4. The section name gives it its address; "= 0" would put it elsewhere. What it is for: the module's
// header.
#include "Keyboard.h"

#pragma bss_seg(".datz$10295ab4")
IDirectInput8W *directInput;            // 0x10295ab4 (our name): DirectInput itself
#pragma bss_seg()
