// COMPILE_FLAGS: /O2
// HostList's data. The definition makes the four start-up functions below; the numbers are the compiler's own, in the
// order it makes them, and change when another object with a constructor is defined in this file.
#include "HostList.h"

#pragma bss_seg(".datz$101eb1f0")
HostList host;                   // 0x101eb1f0 (the Mac client's name): the registration and login servers' addresses
#pragma bss_seg()
// 0x1002bb00 _$E4: calls the next two parts in turn
// 0x1002bb10 _$E1: the constructor
// 0x1002bb20 _$E3: registers the destructor with atexit
// 0x1002bb30 _$E2: the destructor
