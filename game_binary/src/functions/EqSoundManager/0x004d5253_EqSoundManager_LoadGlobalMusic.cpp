#include <time.h>  // time (the real C runtime header)
#include <stdlib.h>  // srand, rand (the real C runtime header)
// 0x004d5253 EqSoundManager_LoadGlobalMusic



#include "EqSoundManager.h"
#include "MusicManager.h"
void EqSoundManager::LoadGlobalMusic()   // 0x004d5253
{
    if (Disabled == 0) {
        GlobalMidiAsset = GetAsset((char*)((int)"gl.xmi")); // 0x004d5ea6; 0x00608c04
        OpenerAsset = GetAsset((char*)((int)"opener4.xmi")); // 0x004d5ea6; 0x00608bf8
        ThemeAsset = GetAsset((char*)((int)"eqtheme.mp3")); // 0x004d5ea6; 0x00608bec
        DeathAsset = GetAsset((char*)((int)"deaththeme.mp3")); // 0x004d5ea6; 0x00608bdc
        srand(time(0));  // 0x005c664d; 0x005c71b3
        if (rand() % 2)  // 0x005c71c0
            CombatAsset = GetAsset((char*)((int)"combattheme1.mp3")); // 0x004d5ea6; 0x00608bc8
        else
            CombatAsset = GetAsset((char*)((int)"combattheme2.mp3")); // 0x004d5ea6; 0x00608bb4

        if (ThemeAsset != 0) {
            MusicMgr->Set(1, ThemeAsset, 0, 0, 0xa, 0, 0x5dc, 0x1388, 1); // 0x00550af8
            MusicMgr->Set(4, ThemeAsset, 0, 0, 0xa, 0, 0x5dc, 0x1388, 1); // 0x00550af8
        } else {
            MusicMgr->Set(1, OpenerAsset, 0, 0, 0xa, 0, 0x5dc, 0x1388, 0); // 0x00550af8
            MusicMgr->Set(4, OpenerAsset, 1, 0, 0x9, 0, 0x5dc, 0x1388, 0); // 0x00550af8
        }

        if (CombatAsset != 0) {
            MusicMgr->Set(2, CombatAsset, 0, 0, 3, 0x3e8, 0xbb8, 0xfa0, 1); // 0x00550af8
        } else {
            MusicMgr->Set(2, GlobalMidiAsset, 0, 0, 3, 0x5dc, 0xbb8, 0xfa0, 0); // 0x00550af8
        }

        if (DeathAsset != 0) {
            MusicMgr->Set(8, DeathAsset, 0, 1, 2, 0x5dc, 0x5dc, 0x9c4, 1); // 0x00550af8
        } else {
            MusicMgr->Set(8, GlobalMidiAsset, 3, 1, 2, 0x5dc, 0x5dc, 0x9c4, 0); // 0x00550af8
        }

        MusicMgr->Set(3,    GlobalMidiAsset, 0x15, 0, 5, 0x5dc, 0x9c4, 0xdac, 0); // 0x00550af8
        MusicMgr->Set(6,    GlobalMidiAsset, 0x15, 0, 5, 0x5dc, 0x9c4, 0xdac, 0); // 0x00550af8
        MusicMgr->Set(7,    GlobalMidiAsset, 0x17, 0, 5, 0x5dc, 0x9c4, 0xdac, 0); // 0x00550af8
        MusicMgr->Set(0xf,  GlobalMidiAsset, 0x13, 0, 5, 0x5dc, 0x9c4, 0xdac, 0); // 0x00550af8
        MusicMgr->Set(9,    GlobalMidiAsset, 0x14, 0, 5, 0x5dc, 0x9c4, 0xdac, 0); // 0x00550af8
        MusicMgr->Set(0xa,  GlobalMidiAsset, 7,    0, 6, 0x5dc, 0x9c4, 0xdac, 0); // 0x00550af8
        MusicMgr->Set(0xb,  GlobalMidiAsset, 8,    0, 5, 0x5dc, 0x5dc, 0x9c4, 0); // 0x00550af8
        MusicMgr->Set(0xc,  GlobalMidiAsset, 9,    0, 5, 0x5dc, 0x5dc, 0x9c4, 0); // 0x00550af8
        MusicMgr->Set(0xd,  GlobalMidiAsset, 0xa,  0, 5, 0x5dc, 0x5dc, 0x9c4, 0); // 0x00550af8
        MusicMgr->Set(0xe,  GlobalMidiAsset, 0xb,  0, 5, 0x5dc, 0x5dc, 0x9c4, 0); // 0x00550af8
        MusicMgr->Set(5,    0,   0,    0, 0, 0x640, 0x578, 0x2710, 0); // 0x00550af8
    }
}
