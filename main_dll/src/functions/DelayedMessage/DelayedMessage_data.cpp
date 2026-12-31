// COMPILE_FLAGS: /O2
// DelayedMessage: the zero-filled variables from 0x10295ab8 to 0x102a5bdc. The section names give them their addresses. "= 0" would put a variable
// elsewhere. What the variables are for: the modules' headers.
#include "DelayedMessage.h"
#include "Keyboard.h"

#pragma bss_seg(".datz$10295ab8")
char mKeymapAltArray[256];              // 0x10295ab8 (MMOBUGS's name): the character of each key with the right Alt key
#pragma bss_seg(".datz$10295bb8")
char g_0x10295bb8[0x10024];             // 0x10295bb8: no code uses it
#pragma bss_seg(".datz$102a5bdc")
char versionText[0x100];                // 0x102a5bdc (our name): the version, which getVersionString returns
#pragma bss_seg()
