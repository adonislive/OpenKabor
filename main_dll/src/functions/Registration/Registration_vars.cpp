// COMPILE_FLAGS: /O2
// Registration: the zero-filled variables from 0x10292dec to 0x102955ac. The section names give them their addresses. "= 0" would put a variable
// elsewhere. What the variables are for: the modules' headers.
#include "Account.h"

#pragma bss_seg(".datz$10292dec")
int g_0x10292dec;                       // 0x10292dec: 4 bytes no code uses; the variable after it stands at a multiple of 8
#pragma bss_seg(".datz$10292df0")
const wchar_t *shownPlanNames[0xa];     // 0x10292df0 (our name): the plans' names shown
#pragma bss_seg(".datz$10293490")
short planCount;                        // 0x10293490 (our name): number of plans; the last one is the game card
#pragma bss_seg(".datz$10293494")
wchar_t legendsPlanPrices[0xa][0x40];   // 0x10293494 (our name): the Legends plans' prices
#pragma bss_seg(".datz$10293994")
wchar_t planPrices[0xa][0x40];          // 0x10293994 (our name): the plans' prices
#pragma bss_seg(".datz$10293e98")
AccountBilling accountBilling;          // 0x10293e98 (our name): what was typed in the billing form
#pragma bss_seg(".datz$10294174")
wchar_t legendsPlanNames[0xa][0x80];    // 0x10294174 (our name): the Legends plans' names
#pragma bss_seg(".datz$10294b74")
wchar_t planNames[0xa][0x80];           // 0x10294b74 (our name): the plans' names
#pragma bss_seg(".datz$10295574")
int g_0x10295574;                       // 0x10295574: 4 bytes no code uses; the variable after it stands at a multiple of 8
#pragma bss_seg(".datz$10295578")
const wchar_t *shownPlanPrices[0xa];    // 0x10295578 (our name): the plans' prices shown
#pragma bss_seg(".datz$102955a0")
short legendsPlanCount;                 // 0x102955a0 (our name): number of Legends plans, always 1
#pragma bss_seg(".datz$102955a4")
int g_0x102955a4;                       // 0x102955a4: 4 bytes no code uses; the variable after it stands at a multiple of 8
#pragma bss_seg(".datz$102955a8")
RegStrings *regStrings;                 // 0x102955a8 (our name): the texts and choices of s989reg.txt
#pragma bss_seg(".datz$102955ac")
char g_0x102955ac[0x504];               // 0x102955ac: no code uses it
#pragma bss_seg()
