#include "CCharacterCreation.h"
#include "EQMisc.h"

// 0x00525a7e ProcessNewUICharacterCreationKeys
// PPC ProcessNewUICharacterCreationKeys__Fi (in this function's slot, before ProcessNewUICharacterSelectKeys 0x00525a91); Mac
// has no such name. Ours was ProcessCharacterCreationKeys (C name), and the label and file name CCharacterCreation_DoBackButton2.
extern "C" void __cdecl ProcessNewUICharacterCreationKeys(int keyCode) {   // 0x00525a7e
    switch (keyCode) {
    case 1:
        g_pCharacterCreation->DoBackButton();   // 0x0063d63c; 0x0040b2e4
        break;
    }
}
