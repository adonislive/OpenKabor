#include "CCharacterSelect.h"

// 0x00525a91 ProcessNewUICharacterSelectKeys
// The struct methods are declared, so the call sites load ECX (8B 0D) as member calls.

extern "C" {

}
int __cdecl ProcessMovementKeys(int keyCode, int charCode);   // definer's C++ declaration; 0x005257fa

extern "C" void __cdecl ProcessNewUICharacterSelectKeys(int key)   // 0x00525a91
{
    CCharacterSelect* cs = g_pCharacterSelect;
    if (cs->Explore) {
        switch (key) {
            case 1:
                cs->LeaveExplorationMode(); // 0x0040f445
                return;
            case 0x1c:
            case 0x9c:
                cs->EnterWorld(); // 0x0040f391
                return;
            default:
                ProcessMovementKeys(key, -1);   // 0x005257fa
                return;
        }
    }
    switch (key) {
        case 1:
            cs->Quit(); // 0x0040f3e0
            return;
        case 0x1c:
        case 0x9c:
            cs->EnterWorld(); // 0x0040f391
            return;
        case 0xc8:
            cs->SelectCharacter(0x3e9, 1); // 0x0040f56d
            return;
        case 0xd0:
            cs->SelectCharacter(0x3e8, 1); // 0x0040f56d
            return;
    }
}
