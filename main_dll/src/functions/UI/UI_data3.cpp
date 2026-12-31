// COMPILE_FLAGS: /O2
// UI: times for the keyboard and the scroll buttons, in milliseconds.
#include "UI.h"

int g_0x10055df4 = 1;                   // 0x10055df4: no code uses it
unsigned int keyRepeatDelay = 250;      // 0x10055df8 (our name): milliseconds until a held key repeats
unsigned int keyRepeatInterval = 75;    // 0x10055dfc (our name): milliseconds between two repeats
unsigned int scrollRepeatDelay = 300;   // 0x10055e00 (our name): milliseconds until a held scroll button repeats
unsigned int scrollSecondDelay = 1000;  // 0x10055e04 (our name): milliseconds, for scrollSecondTime, which nothing reads
unsigned int g_0x10055e08 = 50;         // 0x10055e08: no code uses it
unsigned int scrollRepeatInterval = 150;   // 0x10055e0c (our name): milliseconds between two steps of a held scroll button
