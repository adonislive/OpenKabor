// COMPILE_FLAGS: /O2
// Registration's data. The definition makes the two start-up functions below; the numbers are the compiler's own, in the
// order it makes them, and change when another object with a constructor is defined in this file.

#include "AccountRegistration.h"
#include "PremiumInfo.h"

#pragma bss_seg(".datz$10294168")
PremiumInfo premiumInfo;                // 0x10294168 (our name): the account's standing for Legends, from SISAMSG_REQUEST_PREMIUM_INFO
#pragma bss_seg()
// 0x10030ac0 _$E2: jumps to the constructor's part
// 0x10030ad0 _$E1: the constructor

#pragma bss_seg(".datz$10292e18")
AccountRegistration accountRegistration; // 0x10292e18 (our name): what was typed in the registration forms
#pragma bss_seg()
