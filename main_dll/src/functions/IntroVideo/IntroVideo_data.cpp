// COMPILE_FLAGS: /O2
// IntroVideo: the zero-filled variables from 0x101c0b18 to 0x101c0d1c. The section names give them their addresses. "= 0" would put a variable
// elsewhere. What the variables are for: the modules' headers.
#include "IntroVideo.h"

#pragma bss_seg(".datz$101c0b18")
char introPath[0x200];                  // 0x101c0b18 (our name): the video's path on the CD
#pragma bss_seg(".datz$101c0d18")
Smack *introVideo;                      // 0x101c0d18 (our name): the open video
#pragma bss_seg(".datz$101c0d1c")
SmackBlitter *introBlitter;             // 0x101c0d1c (our name): the Smacker library's object that draws it
#pragma bss_seg(".datz$101c0d20")
char g_0x101c0d20[0x1d4e8];             // 0x101c0d20: no code uses it
#pragma bss_seg()
