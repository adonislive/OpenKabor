// COMPILE_FLAGS: /O2
// Language: the zero-filled variables from 0x1022b760 to 0x1022c94c. The section names give them their addresses. "= 0" would put a variable
// elsewhere. What the variables are for: the modules' headers.
#include "Language.h"

#pragma bss_seg(".datz$1022b760")
wchar_t localizedImageName[0x20];       // 0x1022b760 (our name): what getLocalizedImageName returns: a picture's name with the language in front
#pragma bss_seg(".datz$1022c94c")
char localizedFileName[0x20];           // 0x1022c94c (our name): the text that getLocalizedFileName returns: a file's name with the language in front
#pragma bss_seg()
