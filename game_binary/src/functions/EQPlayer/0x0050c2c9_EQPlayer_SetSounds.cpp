#include "EqSoundManager.h"
#include "EQ_Character.h"   // the constants this file now names
extern "C" char* g_0x0061b1bc;   // g_WaveNames (EqSoundManager.h) = &g_0x0061b1bc - 11: the wave-name table, indexed by sound id
extern int g_0x0061c1d0[]; // second name table (common exit)
// 0x0050c2c9 EQPlayer_SetSounds
// this=EQPlayer(esi); +0x84 SoundBank*; +0xaa race(word); +0xac gender(byte)
// SoundBank sound slots at +0x208..+0x24c (int). Preload via g_pEqSoundManager->WaveLoad (0x004d5103)


#include "EQPlayer.h"
#include "EQPMInfo.h"

#pragma optimize("y", on)
void EQPlayer::SetSounds()   // 0x0050c2c9
{
    unsigned short r = Race;
    unsigned short idx = r;
    switch (r) {
    case RACE_FREEPORT_GUARDS: case RACE_HUMAN_BEGGAR: case RACE_HIGHPASS_CITIZEN: case RACE_QEYNOS_CITIZEN: idx = 1; break;
    case RACE_NERIAK_CITIZEN: idx = 6; break;
    case RACE_ERUDITE_CITIZEN: idx = 3; break;
    case RACE_RIVERVALE_CITIZEN: idx = 0xb; break;
    case RACE_HALAS_CITIZEN: idx = 2; break;
    case RACE_GROBB_CITIZEN: idx = 9; break;
    case RACE_OGGOK_CITIZEN: idx = 0xa; break;
    case RACE_KALADIM_CITIZEN: idx = 8; break;
    case RACE_FELGUARD: idx = 5; break;
    case RACE_FAYGUARD: idx = 4; break;
    }

    if (idx < 0x14b) {
        EQPMInfo* sb = ActorInfo;
        if (Gender == GENDER_FEMALE || r == RACE_ABHORENT || r == RACE_SIREN) {
            sb = ActorInfo;
            sb->Sounds[0] = 0;
            sb = ActorInfo; sb->Sounds[1] = 0;
            sb = ActorInfo; sb->Sounds[2] = 0;
            sb = ActorInfo; sb->Sounds[3] = 0x2a;
            sb = ActorInfo; sb->Sounds[4] = 0x2b;
            sb = ActorInfo; sb->Sounds[5] = 0x2c;
            sb = ActorInfo; sb->Sounds[6] = 0x2d;
            sb = ActorInfo; sb->Sounds[7] = 0x2e;
            sb = ActorInfo; sb->Sounds[8] = 0x2f;
            sb = ActorInfo; sb->Sounds[9] = 0x30;
            sb = ActorInfo; sb->Sounds[11] = 0x31;
            sb = ActorInfo; sb->Sounds[10] = 0x32;
            sb = ActorInfo; sb->Sounds[15] = 1;
            sb = ActorInfo; sb->Sounds[16] = 2;
            sb = ActorInfo; sb->Sounds[17] = 0x62;
            sb = ActorInfo; sb->Sounds[12] = 0x82;
            sb = ActorInfo; sb->Sounds[13] = 0x81;
            sb = ActorInfo; sb->Sounds[14] = 0;
        } else {
            sb->Sounds[0] = 0;
            sb = ActorInfo; sb->Sounds[1] = 0;
            sb = ActorInfo; sb->Sounds[2] = 0;
            sb = ActorInfo;
            if (idx == 0x145) {
                sb->Sounds[3] = 0x48;
                sb = ActorInfo; sb->Sounds[4] = 0x49;
                sb = ActorInfo; sb->Sounds[5] = 0x4a;
                sb = ActorInfo; sb->Sounds[6] = 0x4b;
                sb = ActorInfo; sb->Sounds[7] = 0x4c;
                sb = ActorInfo; sb->Sounds[8] = 0x4d;
                sb = ActorInfo; sb->Sounds[9] = 0x4e;
                sb = ActorInfo; sb->Sounds[11] = 0x4f;
                sb = ActorInfo; sb->Sounds[10] = 0x50;
                sb = ActorInfo; sb->Sounds[15] = 1;
                sb = ActorInfo; sb->Sounds[16] = 2;
                sb = ActorInfo; sb->Sounds[17] = 0x62;
                sb = ActorInfo; sb->Sounds[12] = 0x82;
                sb = ActorInfo; sb->Sounds[13] = 0x81;
                sb = ActorInfo; sb->Sounds[14] = 0;
            } else {
                sb->Sounds[3] = 0x20;
                sb = ActorInfo; sb->Sounds[4] = 0x21;
                sb = ActorInfo; sb->Sounds[5] = 0x22;
                sb = ActorInfo; sb->Sounds[6] = 0x23;
                sb = ActorInfo; sb->Sounds[7] = 0x24;
                sb = ActorInfo; sb->Sounds[8] = 0x25;
                sb = ActorInfo; sb->Sounds[9] = 0x26;
                sb = ActorInfo; sb->Sounds[11] = 0x27;
                sb = ActorInfo; sb->Sounds[10] = 0x28;
                sb = ActorInfo; sb->Sounds[15] = 1;
                sb = ActorInfo; sb->Sounds[16] = 2;
                sb = ActorInfo; sb->Sounds[17] = 0x62;
                sb = ActorInfo; sb->Sounds[12] = 0x82;
                sb = ActorInfo; sb->Sounds[13] = 0x81;
                sb = ActorInfo; sb->Sounds[14] = 0;
            }
        }
    }

    if (LegalPlayerRace(idx)) { // 0x0050bd9d
        unsigned short a = idx;
        if (a == 0xb || a == 0xc) {
            EQPMInfo* sb = ActorInfo;
            if (Gender == GENDER_FEMALE) {
                sb->Sounds[0] = 0;
                sb = ActorInfo; sb->Sounds[1] = 0;
                sb = ActorInfo; sb->Sounds[2] = 0;
                sb = ActorInfo; sb->Sounds[3] = 0x3e;
                sb = ActorInfo; sb->Sounds[4] = 0x3f;
                sb = ActorInfo; sb->Sounds[5] = 0x40;
                sb = ActorInfo; sb->Sounds[6] = 0x41;
                sb = ActorInfo; sb->Sounds[7] = 0x42;
                sb = ActorInfo; sb->Sounds[8] = 0x43;
                sb = ActorInfo; sb->Sounds[9] = 0x44;
                sb = ActorInfo; sb->Sounds[11] = 0x45;
                sb = ActorInfo; sb->Sounds[10] = 0x46;
            } else {
                sb->Sounds[0] = 0;
                sb = ActorInfo; sb->Sounds[1] = 0;
                sb = ActorInfo; sb->Sounds[2] = 0;
                sb = ActorInfo; sb->Sounds[3] = 0x34;
                sb = ActorInfo; sb->Sounds[4] = 0x35;
                sb = ActorInfo; sb->Sounds[5] = 0x36;
                sb = ActorInfo; sb->Sounds[6] = 0x37;
                sb = ActorInfo; sb->Sounds[7] = 0x38;
                sb = ActorInfo; sb->Sounds[8] = 0x39;
                sb = ActorInfo; sb->Sounds[9] = 0x3a;
                sb = ActorInfo; sb->Sounds[11] = 0x3b;
                sb = ActorInfo; sb->Sounds[10] = 0x3c;
            }
            sb = ActorInfo; sb->Sounds[15] = 1;
            sb = ActorInfo; sb->Sounds[16] = 2;
            sb = ActorInfo; sb->Sounds[17] = 0x62;
            sb = ActorInfo; sb->Sounds[12] = 0x82;
            sb = ActorInfo; sb->Sounds[13] = 0x81;
            sb = ActorInfo; sb->Sounds[14] = 0;
        } else if (a == 2 || a == 9 || a == 0xa || a == 8) {
            EQPMInfo* sb = ActorInfo;
            if (Gender == GENDER_FEMALE) {
                sb->Sounds[0] = 0;
                sb = ActorInfo; sb->Sounds[1] = 0;
                sb = ActorInfo; sb->Sounds[2] = 0;
                sb = ActorInfo; sb->Sounds[3] = 0x52;
                sb = ActorInfo; sb->Sounds[4] = 0x53;
                sb = ActorInfo; sb->Sounds[5] = 0x54;
                sb = ActorInfo; sb->Sounds[6] = 0x55;
                sb = ActorInfo; sb->Sounds[7] = 0x56;
                sb = ActorInfo; sb->Sounds[8] = 0x57;
                sb = ActorInfo; sb->Sounds[9] = 0x58;
                sb = ActorInfo; sb->Sounds[11] = 0x59;
                sb = ActorInfo; sb->Sounds[10] = 0x5a;
            } else {
                sb->Sounds[0] = 0;
                sb = ActorInfo; sb->Sounds[1] = 0;
                sb = ActorInfo; sb->Sounds[2] = 0;
                sb = ActorInfo; sb->Sounds[3] = 0x48;
                sb = ActorInfo; sb->Sounds[4] = 0x49;
                sb = ActorInfo; sb->Sounds[5] = 0x4a;
                sb = ActorInfo; sb->Sounds[6] = 0x4b;
                sb = ActorInfo; sb->Sounds[7] = 0x4c;
                sb = ActorInfo; sb->Sounds[8] = 0x4d;
                sb = ActorInfo; sb->Sounds[9] = 0x4e;
                sb = ActorInfo; sb->Sounds[11] = 0x4f;
                sb = ActorInfo; sb->Sounds[10] = 0x50;
            }
            sb = ActorInfo; sb->Sounds[15] = 1;
            sb = ActorInfo; sb->Sounds[16] = 2;
            sb = ActorInfo; sb->Sounds[17] = 0x62;
            sb = ActorInfo; sb->Sounds[12] = 0x82;
            sb = ActorInfo; sb->Sounds[13] = 0x81;
            sb = ActorInfo; sb->Sounds[14] = 0;
        } else if (a == 0x80) {
            EQPMInfo* sb = ActorInfo;
            if (Gender == GENDER_FEMALE) {
                sb->Sounds[0] = 0;
                sb = ActorInfo; sb->Sounds[1] = 0;
                sb = ActorInfo; sb->Sounds[2] = 0;
                sb = ActorInfo; sb->Sounds[3] = 0x52;
                sb = ActorInfo; sb->Sounds[4] = 0;
                sb = ActorInfo; sb->Sounds[5] = 0x17d;
                sb = ActorInfo; sb->Sounds[6] = 0x17d;
                sb = ActorInfo; sb->Sounds[7] = 0x17d;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17d], 0x17d, 1); // 0x0061B784; 0x004d5103
                sb = ActorInfo; sb->Sounds[10] = 0;
                sb = ActorInfo; sb->Sounds[8] = 0x57;
                sb = ActorInfo; sb->Sounds[9] = 0x58;
                sb = ActorInfo; sb->Sounds[11] = 0x17c;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17c], 0x17c, 1); // 0x0061B780; 0x004d5103
                sb = ActorInfo; sb->Sounds[10] = 0x5a;
                sb = ActorInfo; sb->Sounds[15] = 1;
                sb = ActorInfo; sb->Sounds[16] = 2;
                sb = ActorInfo; sb->Sounds[17] = 0x62;
                sb = ActorInfo; sb->Sounds[12] = 0x81;
                sb = ActorInfo; sb->Sounds[13] = 0;
                sb = ActorInfo; sb->Sounds[14] = 0x82;
            } else {
                sb->Sounds[0] = 0;
                sb = ActorInfo; sb->Sounds[1] = 0;
                sb = ActorInfo; sb->Sounds[2] = 0;
                sb = ActorInfo; sb->Sounds[3] = 0x48;
                sb = ActorInfo; sb->Sounds[4] = 0;
                sb = ActorInfo; sb->Sounds[5] = 0x17d;
                sb = ActorInfo; sb->Sounds[6] = 0x17d;
                sb = ActorInfo; sb->Sounds[7] = 0x17d;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17d], 0x17d, 1); // 0x0061B784; 0x004d5103
                sb = ActorInfo; sb->Sounds[10] = 0;
                sb = ActorInfo; sb->Sounds[8] = 0x57;
                sb = ActorInfo; sb->Sounds[9] = 0x58;
                sb = ActorInfo; sb->Sounds[11] = 0x17c;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17c], 0x17c, 1); // 0x0061B780; 0x004d5103
                sb = ActorInfo; sb->Sounds[10] = 0x50;
                sb = ActorInfo; sb->Sounds[15] = 1;
                sb = ActorInfo; sb->Sounds[16] = 2;
                sb = ActorInfo; sb->Sounds[17] = 0x62;
                sb = ActorInfo; sb->Sounds[12] = 0x81;
                sb = ActorInfo; sb->Sounds[13] = 0;
                sb = ActorInfo; sb->Sounds[14] = 0x82;
            }
        } else if (Race == RACE_VAH_SHIR) {
            EQPMInfo* sb = ActorInfo;
            if (Gender == GENDER_MALE) {
                sb->Sounds[0] = 0;
                sb = ActorInfo; sb->Sounds[1] = 0;
                sb = ActorInfo; sb->Sounds[2] = 0;
                ActorInfo->Sounds[3] = 0x2c9; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[3]], ActorInfo->Sounds[3], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[4] = 0x2c1; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[5] = 0x2c2; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[5]], ActorInfo->Sounds[5], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[6] = 0x2c3; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[6]], ActorInfo->Sounds[6], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[7] = 0x2c4; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[7]], ActorInfo->Sounds[7], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[8] = 0x2c7; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[8]], ActorInfo->Sounds[8], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[9] = 0x2c8; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[9]], ActorInfo->Sounds[9], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[11] = 0x2c5; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[10] = 0x2c6;
            } else {
                sb->Sounds[0] = 0;
                sb = ActorInfo; sb->Sounds[1] = 0;
                sb = ActorInfo; sb->Sounds[2] = 0;
                ActorInfo->Sounds[3] = 0x2c0; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[3]], ActorInfo->Sounds[3], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[4] = 0x2b8; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[5] = 0x2b9; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[5]], ActorInfo->Sounds[5], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[6] = 0x2ba; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[6]], ActorInfo->Sounds[6], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[7] = 0x2bb; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[7]], ActorInfo->Sounds[7], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[8] = 0x2be; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[8]], ActorInfo->Sounds[8], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[9] = 0x2bf; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[9]], ActorInfo->Sounds[9], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[11] = 0x2bc; g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[10] = 0x2bd;
            }
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[10]], ActorInfo->Sounds[10], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 1;
            ActorInfo->Sounds[16] = 2;
            ActorInfo->Sounds[17] = 0x62;
            ActorInfo->Sounds[12] = 0x82;
            ActorInfo->Sounds[13] = 0x81;
            ActorInfo->Sounds[14] = 0;
        }
        if (Race == RACE_HUMAN_BEGGAR) {
            ActorInfo->Sounds[1] = 0x5b;
            ActorInfo->Sounds[2] = 0x5b;
        }
        goto L_common;
    }
    EQPMInfo* sbc;
    switch (idx) {
        case 0xd:
            ActorInfo->Sounds[0] = 0;
            if (Gender == GENDER_MALE) {
                ActorInfo->Sounds[1] = 0x8a; ActorInfo->Sounds[2] = 0x8b; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x21f; ActorInfo->Sounds[5] = 0x21f; ActorInfo->Sounds[6] = 0x21f; ActorInfo->Sounds[7] = 0x21f;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x21f], 0x21f, 1); // 0x0061BA0C; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x220; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x220], 0x220, 1); // 0x0061BA10; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x21e;
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x21e], 0x21e, 1); // 0x0061BA08; 0x004d5103
            } else {
                ActorInfo->Sounds[1] = 0xb; ActorInfo->Sounds[2] = 0xb; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x1ac; ActorInfo->Sounds[5] = 0x1ac; ActorInfo->Sounds[6] = 0x1ac; ActorInfo->Sounds[7] = 0x1ac;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ac], 0x1ac, 1); // 0x0061B840; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0xce; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xce], 0xce, 1); // 0x0061B4C8; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x1ab;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ab], 0x1ab, 1); // 0x0061B83C; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0x1ad;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ad], 0x1ad, 1); // 0x0061B844; 0x004d5103
            }
            break;
        case 0xe: case 0x85:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x3f; ActorInfo->Sounds[2] = 0x3f;
            ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x161; ActorInfo->Sounds[5] = 0x161; ActorInfo->Sounds[6] = 0x161; ActorInfo->Sounds[7] = 0x161;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x161], 0x161, 1); // 0x0061B714; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x160; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x160], 0x160, 1); // 0x0061B710; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x15f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x15f], 0x15f, 1); // 0x0061B70C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xf:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xd5; ActorInfo->Sounds[5] = 0xd5; ActorInfo->Sounds[6] = 0xd5; ActorInfo->Sounds[7] = 0xd5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xd5], 0xd5, 1); // 0x0061B4E4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xd4; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xd4], 0xd4, 1); // 0x0061B4E0; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1c8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c8], 0x1c8, 1); // 0x0061B8B0; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x10:
            if (Gender == GENDER_FEMALE) {
                ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0;
                ActorInfo->Sounds[3] = 0x2a; ActorInfo->Sounds[4] = 0x2b; ActorInfo->Sounds[5] = 0x2c; ActorInfo->Sounds[6] = 0x2d;
                ActorInfo->Sounds[7] = 0x2e; ActorInfo->Sounds[8] = 0x2f; ActorInfo->Sounds[9] = 0x30; ActorInfo->Sounds[11] = 0x31;
            } else {
                ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0;
                ActorInfo->Sounds[3] = 0x20; ActorInfo->Sounds[4] = 0x21; ActorInfo->Sounds[5] = 0x22; ActorInfo->Sounds[6] = 0x23;
                ActorInfo->Sounds[7] = 0x24; ActorInfo->Sounds[8] = 0x25; ActorInfo->Sounds[9] = 0x26; ActorInfo->Sounds[11] = 0x27;
            }
            ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 0x49; ActorInfo->Sounds[16] = 0x4a; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x82; ActorInfo->Sounds[13] = 0x81; ActorInfo->Sounds[14] = 0;
            break;
        case 0x11: case 0xa0: case 0xa4:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x28; ActorInfo->Sounds[2] = 0x28;
            ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x112; ActorInfo->Sounds[5] = 0x112; ActorInfo->Sounds[6] = 0x112; ActorInfo->Sounds[7] = 0x112;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x112], 0x112, 1); // 0x0061B5D8; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x111; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x111], 0x111, 1); // 0x0061B5D4; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x110;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x110], 0x110, 1); // 0x0061B5D0; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x12: case 0x8c:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x22; ActorInfo->Sounds[2] = 0x22;
            ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x109; ActorInfo->Sounds[5] = 0x109; ActorInfo->Sounds[6] = 0x109; ActorInfo->Sounds[7] = 0x109;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x109], 0x109, 1); // 0x0061B5B4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x108; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x108], 0x108, 1); // 0x0061B5B0; 0x004d5103
            ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x24; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x107;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x107], 0x107, 1); // 0x0061B5AC; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x15: case 0x1e:
            ActorInfo->Sounds[0] = 9;
            ActorInfo->Sounds[1] = 0xa; ActorInfo->Sounds[2] = 0xa; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xcc; ActorInfo->Sounds[5] = 0xcc; ActorInfo->Sounds[6] = 0xcc; ActorInfo->Sounds[7] = 0xcc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xcc], 0xcc, 1); // 0x0061B4C0; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xcb; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xcb], 0xcb, 1); // 0x0061B4BC; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xca;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xca], 0xca, 1); // 0x0061B4B8; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x16: case 0x81:
            ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xc9; ActorInfo->Sounds[5] = 0xc9; ActorInfo->Sounds[6] = 0xc9; ActorInfo->Sounds[7] = 0xc9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc9], 0xc9, 1); // 0x0061B4B4; 0x004d5103
            goto lbl_b4b0_95;
        case 0x17:
            if (Gender == GENDER_FEMALE) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0xd; ActorInfo->Sounds[2] = 0xd; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0xd8; ActorInfo->Sounds[5] = 0xd8; ActorInfo->Sounds[6] = 0xd8; ActorInfo->Sounds[7] = 0xd8;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xd8], 0xd8, 1); // 0x0061B4F0; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0xd7; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xd7], 0xd7, 1); // 0x0061B4EC; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0xd6;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xd6], 0xd6, 1); // 0x0061B4E8; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1cd;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1cd], 0x1cd, 1); // 0x0061B8C4; 0x004d5103
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0xe; ActorInfo->Sounds[2] = 0xe; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0xdb; ActorInfo->Sounds[5] = 0xdb; ActorInfo->Sounds[6] = 0xdb; ActorInfo->Sounds[7] = 0xdb;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xdb], 0xdb, 1); // 0x0061B4FC; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0xda; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xda], 0xda, 1); // 0x0061B4F8; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0xd9;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xd9], 0xd9, 1); // 0x0061B4F4; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1cc;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1cc], 0x1cc, 1); // 0x0061B8C0; 0x004d5103
            }
            break;
        case 0x18: case 0x69:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1af; ActorInfo->Sounds[5] = 0x1af; ActorInfo->Sounds[6] = 0x1af; ActorInfo->Sounds[7] = 0x1af;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1af], 0x1af, 1); // 0x0061B84C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1ae;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ae], 0x1ae, 1); // 0x0061B848; 0x004d5103
            ActorInfo->Sounds[10] = 0; ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1c6;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c6], 0x1c6, 1); // 0x0061B8A8; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x19:
            ActorInfo->Sounds[0] = 0x19;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xee; ActorInfo->Sounds[5] = 0xee; ActorInfo->Sounds[6] = 0xee; ActorInfo->Sounds[7] = 0xee;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xee], 0xee, 1); // 0x0061B548; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xed; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xed], 0xed, 1); // 0x0061B544; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xec;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xec], 0xec, 1); // 0x0061B540; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1ba;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ba], 0x1ba, 1); // 0x0061B878; 0x004d5103
            break;
        case 0x1a:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1a; ActorInfo->Sounds[2] = 0x1a; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xf1; ActorInfo->Sounds[5] = 0xf1; ActorInfo->Sounds[6] = 0xf1; ActorInfo->Sounds[7] = 0xf1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf1], 0xf1, 1); // 0x0061B554; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xf0; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf0], 0xf0, 1); // 0x0061B550; 0x004d5103
            ActorInfo->Sounds[15] = 0x1c; ActorInfo->Sounds[16] = 0x1b; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xef;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xef], 0xef, 1); // 0x0061B54C; 0x004d5103
            ActorInfo->Sounds[13] = 0xf2;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf2], 0xf2, 1); // 0x0061B558; 0x004d5103
            ActorInfo->Sounds[14] = 0xf3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf3], 0xf3, 1); // 0x0061B55C; 0x004d5103
            break;
        case 0x1b:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1d; ActorInfo->Sounds[2] = 0x1d; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xf6; ActorInfo->Sounds[5] = 0xf6; ActorInfo->Sounds[6] = 0xf6; ActorInfo->Sounds[7] = 0xf6;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf6], 0xf6, 1); // 0x0061B568; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xf5; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf5], 0xf5, 1); // 0x0061B564; 0x004d5103
            ActorInfo->Sounds[15] = 0x1c; ActorInfo->Sounds[16] = 0x1b; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xf4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf4], 0xf4, 1); // 0x0061B560; 0x004d5103
            ActorInfo->Sounds[13] = 0xf7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf7], 0xf7, 1); // 0x0061B56C; 0x004d5103
            ActorInfo->Sounds[14] = 0xf8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf8], 0xf8, 1); // 0x0061B570; 0x004d5103
            break;
        case 0x1c:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1e; ActorInfo->Sounds[2] = 0x1e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xfb; ActorInfo->Sounds[5] = 0xfb; ActorInfo->Sounds[6] = 0xfb; ActorInfo->Sounds[7] = 0xfb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xfb], 0xfb, 1); // 0x0061B57C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xfa; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xfa], 0xfa, 1); // 0x0061B578; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xf9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf9], 0xf9, 1); // 0x0061B574; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0xfc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xfc], 0xfc, 1); // 0x0061B580; 0x004d5103
            break;
        case 0x1d:
            ActorInfo->Sounds[0] = 0x6a;
            ActorInfo->Sounds[1] = 0x1f; ActorInfo->Sounds[2] = 0x1f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xff; ActorInfo->Sounds[5] = 0xff; ActorInfo->Sounds[6] = 0xff; ActorInfo->Sounds[7] = 0xff;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xff], 0xff, 1); // 0x0061B58C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xfe; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xfe], 0xfe, 1); // 0x0061B588; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xfd;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xfd], 0xfd, 1); // 0x0061B584; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x1f: case 0x91:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x11; ActorInfo->Sounds[2] = 0x12; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xe0; ActorInfo->Sounds[5] = 0xe0; ActorInfo->Sounds[6] = 0xe0; ActorInfo->Sounds[7] = 0xe0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe0], 0xe0, 1); // 0x0061B510; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xdf; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xdf], 0xdf, 1); // 0x0061B50C; 0x004d5103
            ActorInfo->Sounds[15] = 0x10; ActorInfo->Sounds[16] = 0x10; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xde;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xde], 0xde, 1); // 0x0061B508; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x20:
            ActorInfo->Sounds[0] = 0x44;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x16a; ActorInfo->Sounds[5] = 0x16a; ActorInfo->Sounds[6] = 0x16a; ActorInfo->Sounds[7] = 0x16a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16a], 0x16a, 1); // 0x0061B738; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x169; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x169], 0x169, 1); // 0x0061B734; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x168;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x168], 0x168, 1); // 0x0061B730; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x21:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x21; ActorInfo->Sounds[2] = 0x21; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x105; ActorInfo->Sounds[5] = 0x105; ActorInfo->Sounds[6] = 0x105; ActorInfo->Sounds[7] = 0x105;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x105], 0x105, 1); // 0x0061B5A4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x104; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x104], 0x104, 1); // 0x0061B5A0; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x103;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x103], 0x103, 1); // 0x0061B59C; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x106;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x106], 0x106, 1); // 0x0061B5A8; 0x004d5103
            break;
        case 0x22:
            ActorInfo->Sounds[0] = 4;
            ActorInfo->Sounds[1] = 5; ActorInfo->Sounds[2] = 6; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xc3; ActorInfo->Sounds[5] = 0xc3; ActorInfo->Sounds[6] = 0xc3; ActorInfo->Sounds[7] = 0xc3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc3], 0xc3, 1); // 0x0061B49C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xc2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc2], 0xc2, 1); // 0x0061B498; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xc1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc1], 0xc1, 1); // 0x0061B494; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x24:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x34; ActorInfo->Sounds[2] = 0x34; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x139; ActorInfo->Sounds[5] = 0x139; ActorInfo->Sounds[6] = 0x139; ActorInfo->Sounds[7] = 0x139;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x139], 0x139, 1); // 0x0061B674; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x138; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x138], 0x138, 1); // 0x0061B670; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x137;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x137], 0x137, 1); // 0x0061B66C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x26:
            {
            sbc = ActorInfo;
            if (Texture == 3) {
                goto lbl_b504_58;
            } else {
                sbc->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x62; ActorInfo->Sounds[2] = 0x62; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x152; ActorInfo->Sounds[5] = 0x152; ActorInfo->Sounds[6] = 0x152; ActorInfo->Sounds[7] = 0x152;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x152], 0x152, 1); // 0x0061B6D8; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x151; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x151], 0x151, 1); // 0x0061B6D4; 0x004d5103
                ActorInfo->Sounds[15] = 0x3a; ActorInfo->Sounds[16] = 0x3a; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x150;
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x150], 0x150, 1); // 0x0061B6D0; 0x004d5103
            }
            }
            break;
        case 0x27:
            if (Texture == 3) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x21; ActorInfo->Sounds[2] = 0x21; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x105; ActorInfo->Sounds[5] = 0x105; ActorInfo->Sounds[6] = 0x105; ActorInfo->Sounds[7] = 0x105;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x105], 0x105, 1); // 0x0061B5A4; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x104; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x104], 0x104, 1); // 0x0061B5A0; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x103;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x103], 0x103, 1); // 0x0061B59C; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x106;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x106], 0x106, 1); // 0x0061B5A8; 0x004d5103
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x26; ActorInfo->Sounds[2] = 0x26; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x10c; ActorInfo->Sounds[5] = 0x10c; ActorInfo->Sounds[6] = 0x10c; ActorInfo->Sounds[7] = 0x10c;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x10c], 0x10c, 1); // 0x0061B5C0; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x10b; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x10b], 0x10b, 1); // 0x0061B5BC; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x10a;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x10a], 0x10a, 1); // 0x0061B5B8; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1bb;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1bb], 0x1bb, 1); // 0x0061B87C; 0x004d5103
            }
            break;
        case 0x29:
            ActorInfo->Sounds[0] = 0x52;
            ActorInfo->Sounds[1] = 0x45; ActorInfo->Sounds[2] = 0x45; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x16d; ActorInfo->Sounds[5] = 0x16d; ActorInfo->Sounds[6] = 0x16d; ActorInfo->Sounds[7] = 0x16d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16d], 0x16d, 1); // 0x0061B744; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x16c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16c], 0x16c, 1); // 0x0061B740; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x16b;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16b], 0x16b, 1); // 0x0061B73C; 0x004d5103
            break;
        case 0x2a:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x41; ActorInfo->Sounds[2] = 0x41; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x165; ActorInfo->Sounds[5] = 0x165; ActorInfo->Sounds[6] = 0x165; ActorInfo->Sounds[7] = 0x165;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x165], 0x165, 1); // 0x0061B724; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x164; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x164], 0x164, 1); // 0x0061B720; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2;
            goto lbl_b71c_78;
        case 0x2b:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 7; ActorInfo->Sounds[2] = 7; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xc6; ActorInfo->Sounds[5] = 0xc6; ActorInfo->Sounds[6] = 0xc6; ActorInfo->Sounds[7] = 0xc6;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc6], 0xc6, 1); // 0x0061B4A8; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xc5; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc5], 0xc5, 1); // 0x0061B4A4; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xc4;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc4], 0xc4, 1); // 0x0061B4A0; 0x004d5103
            break;
        case 0x2e:
            ActorInfo->Sounds[0] = 0x6a;
            ActorInfo->Sounds[1] = 0x1f; ActorInfo->Sounds[2] = 0x1f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1a7; ActorInfo->Sounds[5] = 0x1a7; ActorInfo->Sounds[6] = 0x1a7; ActorInfo->Sounds[7] = 0x1a7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a7], 0x1a7, 1); // 0x0061B82C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1a6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a6], 0x1a6, 1); // 0x0061B828; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1a5;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a5], 0x1a5, 1); // 0x0061B824; 0x004d5103
            break;
        case 0x2f:
            ActorInfo->Sounds[0] = 0x2a;
            ActorInfo->Sounds[1] = 0x29; ActorInfo->Sounds[2] = 0x29; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x115; ActorInfo->Sounds[5] = 0x115; ActorInfo->Sounds[6] = 0x115; ActorInfo->Sounds[7] = 0x115;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x115], 0x115, 1); // 0x0061B5E4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x114; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x114], 0x114, 1); // 0x0061B5E0; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x113;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x113], 0x113, 1); // 0x0061B5DC; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1bc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1bc], 0x1bc, 1); // 0x0061B880; 0x004d5103
            break;
        case 0x30:
            if (Texture == 1) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x3e; ActorInfo->Sounds[2] = 0x3e; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x15e; ActorInfo->Sounds[5] = 0x15e; ActorInfo->Sounds[6] = 0x15e; ActorInfo->Sounds[7] = 0x15e;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x15e], 0x15e, 1); // 0x0061B708; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x15d; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x15d], 0x15d, 1); // 0x0061B704; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x15c;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x15c], 0x15c, 1); // 0x0061B700; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x2c; ActorInfo->Sounds[2] = 0x2c; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x11b; ActorInfo->Sounds[5] = 0x11b; ActorInfo->Sounds[6] = 0x11b; ActorInfo->Sounds[7] = 0x11b;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x11b], 0x11b, 1); // 0x0061B5FC; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x11a; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x11a], 0x11a, 1); // 0x0061B5F8; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x119;
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x119], 0x119, 1); // 0x0061B5F4; 0x004d5103
            }
            break;
        case 0x31: case 0x9e:
            if (Texture == 1) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x15; ActorInfo->Sounds[2] = 0x15; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0xe3; ActorInfo->Sounds[5] = 0xe3; ActorInfo->Sounds[6] = 0xe3; ActorInfo->Sounds[7] = 0xe3;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xe3], 0xe3, 1); // 0x0061B51C; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0xe2; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xe2], 0xe2, 1); // 0x0061B518; 0x004d5103
                ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x25; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0xe1;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xe1], 0xe1, 1); // 0x0061B514; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0xe5;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xe5], 0xe5, 1); // 0x0061B524; 0x004d5103
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x14; ActorInfo->Sounds[2] = 0x14; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0xe3; ActorInfo->Sounds[5] = 0xe3; ActorInfo->Sounds[6] = 0xe3; ActorInfo->Sounds[7] = 0xe3;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xe3], 0xe3, 1); // 0x0061B51C; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0xe2; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xe2], 0xe2, 1); // 0x0061B518; 0x004d5103
                ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x25; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0xe1;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xe1], 0xe1, 1); // 0x0061B514; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0xe4;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xe4], 0xe4, 1); // 0x0061B520; 0x004d5103
            }
            break;
        case 0x33:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x2e; ActorInfo->Sounds[2] = 0x2e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x121; ActorInfo->Sounds[5] = 0x121; ActorInfo->Sounds[6] = 0x121; ActorInfo->Sounds[7] = 0x121;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x121], 0x121, 1); // 0x0061B614; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x120; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x120], 0x120, 1); // 0x0061B610; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x11f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x11f], 0x11f, 1); // 0x0061B60C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1bf;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1bf], 0x1bf, 1); // 0x0061B88C; 0x004d5103
            break;
        case 0x34:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x170; ActorInfo->Sounds[5] = 0x170; ActorInfo->Sounds[6] = 0x170; ActorInfo->Sounds[7] = 0x170;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x170], 0x170, 1); // 0x0061B750; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x16f; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16f], 0x16f, 1); // 0x0061B74C; 0x004d5103
            ActorInfo->Sounds[15] = 0x46; ActorInfo->Sounds[16] = 0x46; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x16e;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16e], 0x16e, 1); // 0x0061B748; 0x004d5103
            break;
        case 0x35:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x30; ActorInfo->Sounds[2] = 0x30; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x12a; ActorInfo->Sounds[5] = 0x12a; ActorInfo->Sounds[6] = 0x12a; ActorInfo->Sounds[7] = 0x12a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x12a], 0x12a, 1); // 0x0061B638; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x129; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x129], 0x129, 1); // 0x0061B634; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x128;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x128], 0x128, 1); // 0x0061B630; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1c1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c1], 0x1c1, 1); // 0x0061B894; 0x004d5103
            break;
        case 0x36:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x31; ActorInfo->Sounds[2] = 0x31; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x12d; ActorInfo->Sounds[5] = 0x12d; ActorInfo->Sounds[6] = 0x12d; ActorInfo->Sounds[7] = 0x12d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x12d], 0x12d, 1); // 0x0061B644; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x12c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x12c], 0x12c, 1); // 0x0061B640; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x12b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x12b], 0x12b, 1); // 0x0061B63C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1ce;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ce], 0x1ce, 1); // 0x0061B8C8; 0x004d5103
            break;
        case 0x38:
            ActorInfo->Sounds[0] = 0x32;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x133; ActorInfo->Sounds[5] = 0x133; ActorInfo->Sounds[6] = 0x133; ActorInfo->Sounds[7] = 0x133;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x133], 0x133, 1); // 0x0061B65C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x132; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x132], 0x132, 1); // 0x0061B658; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x7a;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1c2;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c2], 0x1c2, 1); // 0x0061B898; 0x004d5103
            break;
        case 0x3d: case 0x94:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1c7; ActorInfo->Sounds[5] = 0x1c7; ActorInfo->Sounds[6] = 0x1c7; ActorInfo->Sounds[7] = 0x1c7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x18d], 0x1c7, 1); // 0x0061B7C4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x18d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x18d], 0x18d, 1); // 0x0061B7C4; 0x004d5103
            ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x13e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x13e], 0x13e, 1); // 0x0061B688; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x32: case 0x3f:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x2d; ActorInfo->Sounds[2] = 0x2d; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x11e; ActorInfo->Sounds[5] = 0x11e; ActorInfo->Sounds[6] = 0x11e; ActorInfo->Sounds[7] = 0x11e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x11e], 0x11e, 1); // 0x0061B608; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x11d; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x11d], 0x11d, 1); // 0x0061B604; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x11c;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x11c], 0x11c, 1); // 0x0061B600; 0x004d5103
            break;
        case 0x40: case 0xa2:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x5c; ActorInfo->Sounds[2] = 0x5c; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x158; ActorInfo->Sounds[5] = 0x158; ActorInfo->Sounds[6] = 0x158; ActorInfo->Sounds[7] = 0x158;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x158], 0x158, 1); // 0x0061B6F0; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x157; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x157], 0x157, 1); // 0x0061B6EC; 0x004d5103
            ActorInfo->Sounds[15] = 0x3c; ActorInfo->Sounds[16] = 0x3c; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x156;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x156], 0x156, 1); // 0x0061B6E8; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x1c4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c4], 0x1c4, 1); // 0x0061B8A0; 0x004d5103
            break;
        case 0x41:
            ActorInfo->Sounds[0] = 0x4b;
            ActorInfo->Sounds[1] = 0x5a; ActorInfo->Sounds[2] = 0x5a; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x17d; ActorInfo->Sounds[5] = 0x17d; ActorInfo->Sounds[6] = 0x17d; ActorInfo->Sounds[7] = 0x17d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x17d], 0x17d, 1); // 0x0061B784; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x17c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x17c], 0x17c, 1); // 0x0061B780; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x17b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x17b], 0x17b, 1); // 0x0061B77C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1b9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b9], 0x1b9, 1); // 0x0061B874; 0x004d5103
            break;
        case 0x44:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x59; ActorInfo->Sounds[2] = 0x59; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x155; ActorInfo->Sounds[5] = 0x155; ActorInfo->Sounds[6] = 0x155; ActorInfo->Sounds[7] = 0x155;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x155], 0x155, 1); // 0x0061B6E4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x154; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x154], 0x154, 1); // 0x0061B6E0; 0x004d5103
            ActorInfo->Sounds[15] = 0x3b; ActorInfo->Sounds[16] = 0x3b; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x153;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x153], 0x153, 1); // 0x0061B6DC; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x45:
            ActorInfo->Sounds[0] = 0x40;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x18f; ActorInfo->Sounds[5] = 0x18f; ActorInfo->Sounds[6] = 0x18f; ActorInfo->Sounds[7] = 0x18f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x18f], 0x18f, 1); // 0x0061B7CC; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x18e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x18e], 0x18e, 1); // 0x0061B7C8; 0x004d5103
            ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x162;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x162], 0x162, 1); // 0x0061B718; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x46:
            if (Gender == GENDER_FEMALE) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x43; ActorInfo->Sounds[2] = 0x43; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x94; ActorInfo->Sounds[5] = 0x94; ActorInfo->Sounds[6] = 0x94; ActorInfo->Sounds[7] = 0x94;
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x1b1; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b1], 0x1b1, 1); // 0x0061B854; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x1b0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b0], 0x1b0, 1); // 0x0061B850; 0x004d5103
                ActorInfo->Sounds[13] = 0x69; ActorInfo->Sounds[14] = 0x69;
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x42; ActorInfo->Sounds[2] = 0x42; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x94; ActorInfo->Sounds[5] = 0x94; ActorInfo->Sounds[6] = 0x94; ActorInfo->Sounds[7] = 0x94;
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x167; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x167], 0x167, 1); // 0x0061B72C; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x166;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x166], 0x166, 1); // 0x0061B728; 0x004d5103
                ActorInfo->Sounds[13] = 0x69; ActorInfo->Sounds[14] = 0x69;
            }
            break;
        case 0x48:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0; ActorInfo->Sounds[5] = 0; ActorInfo->Sounds[6] = 0; ActorInfo->Sounds[7] = 0;
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0; ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 0x6e; ActorInfo->Sounds[16] = 0x6e; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x4a:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x130; ActorInfo->Sounds[5] = 0x130; ActorInfo->Sounds[6] = 0x130; ActorInfo->Sounds[7] = 0x130;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x130], 0x130, 1); // 0x0061B650; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x12f; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x12f], 0x12f, 1); // 0x0061B64C; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x12e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x12e], 0x12e, 1); // 0x0061B648; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x4b:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xeb; ActorInfo->Sounds[5] = 0xeb; ActorInfo->Sounds[6] = 0xeb; ActorInfo->Sounds[7] = 0xeb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xeb], 0xeb, 1); // 0x0061B53C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xea; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xea], 0xea, 1); // 0x0061B538; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xe9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe9], 0xe9, 1); // 0x0061B534; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x4c:
            ActorInfo->Sounds[0] = 0;
            if (Texture == 3) {
                ActorInfo->Sounds[1] = 0x8c; ActorInfo->Sounds[2] = 0x8c; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x222; ActorInfo->Sounds[5] = 0x222; ActorInfo->Sounds[6] = 0x222; ActorInfo->Sounds[7] = 0x222;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x222], 0x222, 1); // 0x0061BA18; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x223; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x223], 0x223, 1); // 0x0061BA1C; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x221;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x221], 0x221, 1); // 0x0061BA14; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            } else {
                ActorInfo->Sounds[1] = 0x33; ActorInfo->Sounds[2] = 0x33; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x136; ActorInfo->Sounds[5] = 0x136; ActorInfo->Sounds[6] = 0x136; ActorInfo->Sounds[7] = 0x136;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x136], 0x136, 1); // 0x0061B668; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x135; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x135], 0x135, 1); // 0x0061B664; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x134;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x134], 0x134, 1); // 0x0061B660; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            }
            break;
        case 0x4f:
            ActorInfo->Sounds[0] = 0xc;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xd3; ActorInfo->Sounds[5] = 0xd3; ActorInfo->Sounds[6] = 0xd3; ActorInfo->Sounds[7] = 0xd3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xd3], 0xd3, 1); // 0x0061B4DC; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xd2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xd2], 0xd2, 1); // 0x0061B4D8; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xd1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xd1], 0xd1, 1); // 0x0061B4D4; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x50: case 0xa6:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x58; ActorInfo->Sounds[2] = 0x58; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x118; ActorInfo->Sounds[5] = 0x118; ActorInfo->Sounds[6] = 0x118; ActorInfo->Sounds[7] = 0x118;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x118], 0x118, 1); // 0x0061B5F0; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x117; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x117], 0x117, 1); // 0x0061B5EC; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x116;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x116], 0x116, 1); // 0x0061B5E8; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x52:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x35; ActorInfo->Sounds[2] = 0x35; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x13c; ActorInfo->Sounds[5] = 0x13c; ActorInfo->Sounds[6] = 0x13c; ActorInfo->Sounds[7] = 0x13c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x13c], 0x13c, 1); // 0x0061B680; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x13b; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x13b], 0x13b, 1); // 0x0061B67C; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x13a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x13a], 0x13a, 1); // 0x0061B678; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x13d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x13d], 0x13d, 1); // 0x0061B684; 0x004d5103
            break;
        case 0x53:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x36; ActorInfo->Sounds[2] = 0x36; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x145; ActorInfo->Sounds[5] = 0x145; ActorInfo->Sounds[6] = 0x145; ActorInfo->Sounds[7] = 0x145;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x145], 0x145, 1); // 0x0061B6A4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x144; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x144], 0x144, 1); // 0x0061B6A0; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x143;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x143], 0x143, 1); // 0x0061B69C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x146;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x146], 0x146, 1); // 0x0061B6A8; 0x004d5103
            break;
        case 0x25: case 0x54:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x60; ActorInfo->Sounds[2] = 0x60; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x149; ActorInfo->Sounds[5] = 0x149; ActorInfo->Sounds[6] = 0x149; ActorInfo->Sounds[7] = 0x149;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x149], 0x149, 1); // 0x0061B6B4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x148; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x148], 0x148, 1); // 0x0061B6B0; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x147;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x147], 0x147, 1); // 0x0061B6AC; 0x004d5103
            break;
        case 0x55:
            ActorInfo->Sounds[0] = 0x37;
            ActorInfo->Sounds[1] = 0x57; ActorInfo->Sounds[2] = 0x57; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x14c; ActorInfo->Sounds[5] = 0x14c; ActorInfo->Sounds[6] = 0x14c; ActorInfo->Sounds[7] = 0x14c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x14c], 0x14c, 1); // 0x0061B6C0; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x14b; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x14b], 0x14b, 1); // 0x0061B6BC; 0x004d5103
            goto tail_92_93;
        case 0x56:
            ActorInfo->Sounds[0] = 0x39;
            ActorInfo->Sounds[1] = 0x38; ActorInfo->Sounds[2] = 0x38; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x14f; ActorInfo->Sounds[5] = 0x14f; ActorInfo->Sounds[6] = 0x14f; ActorInfo->Sounds[7] = 0x14f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x14f], 0x14f, 1); // 0x0061B6CC; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x14e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x14e], 0x14e, 1); // 0x0061B6C8; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x14d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x14d], 0x14d, 1); // 0x0061B6C4; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1c3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c3], 0x1c3, 1); // 0x0061B89C; 0x004d5103
            break;
        case 0x57: case 0x90:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 3; ActorInfo->Sounds[2] = 3; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xc0; ActorInfo->Sounds[5] = 0xc0; ActorInfo->Sounds[6] = 0xc0; ActorInfo->Sounds[7] = 0xc0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc0], 0xc0, 1); // 0x0061B490; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xbf; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xbf], 0xbf, 1); // 0x0061B48C; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xbe;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xbe], 0xbe, 1); // 0x0061B488; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x58:
            sbc = ActorInfo;
lbl_b504_58:
            sbc->Sounds[0] = 0xf;
            ActorInfo->Sounds[1] = 0x5f; ActorInfo->Sounds[2] = 0x5f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xdd; ActorInfo->Sounds[5] = 0xdd; ActorInfo->Sounds[6] = 0xdd; ActorInfo->Sounds[7] = 0xdd;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xdd], 0xdd, 1); // 0x0061B504; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xdc; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xdc], 0xdc, 1); // 0x0061B500; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x77;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x59: case 0x9a: case 0x9d:
            ActorInfo->Sounds[0] = 0x17;
            ActorInfo->Sounds[1] = 0x18; ActorInfo->Sounds[2] = 0x18; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xe8; ActorInfo->Sounds[5] = 0xe8; ActorInfo->Sounds[6] = 0xe8; ActorInfo->Sounds[7] = 0xe8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe8], 0xe8, 1); // 0x0061B530; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xe7; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe7], 0xe7, 1); // 0x0061B52C; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xe6;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe6], 0xe6, 1); // 0x0061B528; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x1b8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b8], 0x1b8, 1); // 0x0061B870; 0x004d5103
            break;
        case 0x5b:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x20; ActorInfo->Sounds[2] = 0x20; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x102; ActorInfo->Sounds[5] = 0x102; ActorInfo->Sounds[6] = 0x102; ActorInfo->Sounds[7] = 0x102;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x102], 0x102, 1); // 0x0061B598; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x101; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x101], 0x101, 1); // 0x0061B594; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x100;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x100], 0x100, 1); // 0x0061B590; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x5f:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x4d; ActorInfo->Sounds[2] = 0x4d; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x192; ActorInfo->Sounds[5] = 0x192; ActorInfo->Sounds[6] = 0x192; ActorInfo->Sounds[7] = 0x192;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x192], 0x192, 1); // 0x0061B7D8; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x191; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x191], 0x191, 1); // 0x0061B7D4; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x190;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x190], 0x190, 1); // 0x0061B7D0; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1b7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b7], 0x1b7, 1); // 0x0061B86C; 0x004d5103
            break;
        case 0x62:
            if (Gender == GENDER_FEMALE) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x180; ActorInfo->Sounds[5] = 0x180; ActorInfo->Sounds[6] = 0x180; ActorInfo->Sounds[7] = 0x180;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x180], 0x180, 1); // 0x0061B790; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x17f; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17f], 0x17f, 1); // 0x0061B78C; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x17e;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17e], 0x17e, 1); // 0x0061B788; 0x004d5103
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x183; ActorInfo->Sounds[5] = 0x183; ActorInfo->Sounds[6] = 0x183; ActorInfo->Sounds[7] = 0x183;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x183], 0x183, 1); // 0x0061B79C; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x182; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x182], 0x182, 1); // 0x0061B798; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x181;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x181], 0x181, 1); // 0x0061B794; 0x004d5103
            }
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x64:
            if (Texture != 2) {
                ActorInfo->Sounds[0] = 0x4f;
                ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x199; ActorInfo->Sounds[5] = 0x199; ActorInfo->Sounds[6] = 0x199; ActorInfo->Sounds[7] = 0x199;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x199], 0x199, 1); // 0x0061B7F4; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x198; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x198], 0x198, 1); // 0x0061B7F0; 0x004d5103
                ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x197;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x197], 0x197, 1); // 0x0061B7EC; 0x004d5103
            } else {
                ActorInfo->Sounds[0] = 0x4f;
                ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            }
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x65:
            ActorInfo->Sounds[0] = 0;
            if (Texture == 1) {
                ActorInfo->Sounds[1] = 0x85; ActorInfo->Sounds[2] = 0x85; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x212; ActorInfo->Sounds[5] = 0x212; ActorInfo->Sounds[6] = 0x212; ActorInfo->Sounds[7] = 0x212;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x212], 0x212, 1); // 0x0061B9D8; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x213; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x213], 0x213, 1); // 0x0061B9DC; 0x004d5103
                ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x211;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x211], 0x211, 1); // 0x0061B9D4; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            } else {
                ActorInfo->Sounds[1] = 0x55; ActorInfo->Sounds[2] = 0x55; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x19c; ActorInfo->Sounds[5] = 0x19c; ActorInfo->Sounds[6] = 0x19c; ActorInfo->Sounds[7] = 0x19c;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x19c], 0x19c, 1); // 0x0061B800; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x19b; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x19b], 0x19b, 1); // 0x0061B7FC; 0x004d5103
                ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x19a;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x19a], 0x19a, 1); // 0x0061B7F8; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x19d;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x19d], 0x19d, 1); // 0x0061B804; 0x004d5103
            }
            break;
        case 0x66:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1a; ActorInfo->Sounds[2] = 0x1a; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1cb; ActorInfo->Sounds[5] = 0x1cb; ActorInfo->Sounds[6] = 0x1cb; ActorInfo->Sounds[7] = 0x1cb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1cb], 0x1cb, 1); // 0x0061B8BC; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1ca; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ca], 0x1ca, 1); // 0x0061B8B8; 0x004d5103
            ActorInfo->Sounds[15] = 0x1c; ActorInfo->Sounds[16] = 0x1b; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1c9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c9], 0x1c9, 1); // 0x0061B8B4; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x67:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x186; ActorInfo->Sounds[5] = 0x186; ActorInfo->Sounds[6] = 0x186; ActorInfo->Sounds[7] = 0x186;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x186], 0x186, 1); // 0x0061B7A8; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x185; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x185], 0x185, 1); // 0x0061B7A4; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x184;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x184], 0x184, 1); // 0x0061B7A0; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1be;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1be], 0x1be, 1); // 0x0061B888; 0x004d5103
            break;
        case 0x6b:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x2f; ActorInfo->Sounds[2] = 0x2f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x124; ActorInfo->Sounds[5] = 0x124; ActorInfo->Sounds[6] = 0x124; ActorInfo->Sounds[7] = 0x124;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x124], 0x124, 1); // 0x0061B620; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x123; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x123], 0x123, 1); // 0x0061B61C; 0x004d5103
            ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x24; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x122;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x122], 0x122, 1); // 0x0061B618; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x6d:
            ActorInfo->Sounds[0] = 0x3d;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x15b; ActorInfo->Sounds[5] = 0x15b; ActorInfo->Sounds[6] = 0x15b; ActorInfo->Sounds[7] = 0x15b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x15b], 0x15b, 1); // 0x0061B6FC; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x15a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x15a], 0x15a, 1); // 0x0061B6F8; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x159;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x159], 0x159, 1); // 0x0061B6F4; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x6e:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x5d; ActorInfo->Sounds[2] = 0x5d; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x127; ActorInfo->Sounds[5] = 0x127; ActorInfo->Sounds[6] = 0x127; ActorInfo->Sounds[7] = 0x127;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x127], 0x127, 1); // 0x0061B62C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x126; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x126], 0x126, 1); // 0x0061B628; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x125;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x125], 0x125, 1); // 0x0061B624; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1c0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c0], 0x1c0, 1); // 0x0061B890; 0x004d5103
            break;
        case 0x6f:
            ActorInfo->Sounds[0] = 0x53;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x18c; ActorInfo->Sounds[5] = 0x18c; ActorInfo->Sounds[6] = 0x18c; ActorInfo->Sounds[7] = 0x18c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x18c], 0x18c, 1); // 0x0061B7C0; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x18b; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x18b], 0x18b, 1); // 0x0061B7BC; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x18a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x18a], 0x18a, 1); // 0x0061B7B8; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1bd;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1bd], 0x1bd, 1); // 0x0061B884; 0x004d5103
            break;
        case 0x71:
            ActorInfo->Sounds[0] = 0x54;
            ActorInfo->Sounds[1] = 0x4c; ActorInfo->Sounds[2] = 0x4c; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x189; ActorInfo->Sounds[5] = 0x189; ActorInfo->Sounds[6] = 0x189; ActorInfo->Sounds[7] = 0x189;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x189], 0x189, 1); // 0x0061B7B4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x188; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x188], 0x188, 1); // 0x0061B7B0; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x187;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x187], 0x187, 1); // 0x0061B7AC; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x49: case 0x72:
            ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0; ActorInfo->Sounds[5] = 0; ActorInfo->Sounds[6] = 0; ActorInfo->Sounds[7] = 0;
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0; ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x74:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x176; ActorInfo->Sounds[5] = 0x176; ActorInfo->Sounds[6] = 0x176; ActorInfo->Sounds[7] = 0x176;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x176], 0x176, 1); // 0x0061B768; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x175; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x175], 0x175, 1); // 0x0061B764; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x174;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x174], 0x174, 1); // 0x0061B760; 0x004d5103
            break;
        case 0x75:
            ActorInfo->Sounds[0] = 0x44;
            ActorInfo->Sounds[1] = 0x63; ActorInfo->Sounds[2] = 0x63; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x16a; ActorInfo->Sounds[5] = 0x16a; ActorInfo->Sounds[6] = 0x16a; ActorInfo->Sounds[7] = 0x16a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16a], 0x16a, 1); // 0x0061B738; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x169; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x169], 0x169, 1); // 0x0061B734; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x168;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x168], 0x168, 1); // 0x0061B730; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x1cf;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1cf], 0x1cf, 1); // 0x0061B8CC; 0x004d5103
            break;
        case 0x76:
            ActorInfo->Sounds[0] = 0x44;
            ActorInfo->Sounds[1] = 0x64; ActorInfo->Sounds[2] = 0x64; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x16a; ActorInfo->Sounds[5] = 0x16a; ActorInfo->Sounds[6] = 0x16a; ActorInfo->Sounds[7] = 0x16a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16a], 0x16a, 1); // 0x0061B738; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x169; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x169], 0x169, 1); // 0x0061B734; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x168;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x168], 0x168, 1); // 0x0061B730; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1cf;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1cf], 0x1cf, 1); // 0x0061B8CC; 0x004d5103
            break;
        case 0x78:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x41; ActorInfo->Sounds[2] = 0x41; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x165; ActorInfo->Sounds[5] = 0x165; ActorInfo->Sounds[6] = 0x165; ActorInfo->Sounds[7] = 0x165;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x165], 0x165, 1); // 0x0061B724; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x164; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x164], 0x164, 1); // 0x0061B720; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2;
            if (Race == RACE_WOLF_ELEMENTAL) { ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; }
lbl_b71c_78:
            ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x163;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x163], 0x163, 1); // 0x0061B71C; 0x004d5103
            break;
        case 0x79:
            ActorInfo->Sounds[0] = 0x53;
            ActorInfo->Sounds[1] = 0x51; ActorInfo->Sounds[2] = 0x51; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1b4; ActorInfo->Sounds[5] = 0x1b4; ActorInfo->Sounds[6] = 0x1b4; ActorInfo->Sounds[7] = 0x1b4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b4], 0x1b4, 1); // 0x0061B860; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1b3; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b3], 0x1b3, 1); // 0x0061B85C; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1b2;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b2], 0x1b2, 1); // 0x0061B858; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x1b5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b5], 0x1b5, 1); // 0x0061B864; 0x004d5103
            break;
        case 0x7a:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x50; ActorInfo->Sounds[2] = 0x50; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1aa; ActorInfo->Sounds[5] = 0x1aa; ActorInfo->Sounds[6] = 0x1aa; ActorInfo->Sounds[7] = 0x1aa;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1aa], 0x1aa, 1); // 0x0061B838; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1a9; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a9], 0x1a9, 1); // 0x0061B834; 0x004d5103
            ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x25; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1a8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a8], 0x1a8, 1); // 0x0061B830; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x7b:
            ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1a0; ActorInfo->Sounds[5] = 0x1a0; ActorInfo->Sounds[6] = 0x1a0; ActorInfo->Sounds[7] = 0x1a0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a0], 0x1a0, 1); // 0x0061B810; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x19f; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x19f], 0x19f, 1); // 0x0061B80C; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x19e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x19e], 0x19e, 1); // 0x0061B808; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x1a1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a1], 0x1a1, 1); // 0x0061B814; 0x004d5103
            break;
        case 0x7c:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x5e; ActorInfo->Sounds[2] = 0x5e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x17a; ActorInfo->Sounds[5] = 0x17a; ActorInfo->Sounds[6] = 0x17a; ActorInfo->Sounds[7] = 0x17a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x17a], 0x17a, 1); // 0x0061B778; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x178; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x178], 0x178, 1); // 0x0061B770; 0x004d5103
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x179], 0x179, 1); // 0x0061B774; 0x004d5103
            ActorInfo->Sounds[15] = 0x49; ActorInfo->Sounds[16] = 0x4a; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x177;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x177], 0x177, 1); // 0x0061B76C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x7d:
            ActorInfo->Sounds[0] = 0x48;
            ActorInfo->Sounds[1] = 0x47; ActorInfo->Sounds[2] = 0x47; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x173; ActorInfo->Sounds[5] = 0x173; ActorInfo->Sounds[6] = 0x173; ActorInfo->Sounds[7] = 0x173;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x173], 0x173, 1); // 0x0061B75C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x172; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x172], 0x172, 1); // 0x0061B758; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x171;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x171], 0x171, 1); // 0x0061B754; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x7e:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x4e; ActorInfo->Sounds[2] = 0x4e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1a4; ActorInfo->Sounds[5] = 0x1a4; ActorInfo->Sounds[6] = 0x1a4; ActorInfo->Sounds[7] = 0x1a4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a4], 0x1a4, 1); // 0x0061B820; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1a3; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a3], 0x1a3, 1); // 0x0061B81C; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1a2;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1a2], 0x1a2, 1); // 0x0061B818; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x1b6;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b6], 0x1b6, 1); // 0x0061B868; 0x004d5103
            break;
        case 0x68:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1e; ActorInfo->Sounds[2] = 0x1e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xfb; ActorInfo->Sounds[5] = 0xfb; ActorInfo->Sounds[6] = 0xfb; ActorInfo->Sounds[7] = 0xfb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xfb], 0xfb, 1); // 0x0061B57C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xfa; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xfa], 0xfa, 1); // 0x0061B578; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xf9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xf9], 0xf9, 1); // 0x0061B574; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0xfc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xfc], 0xfc, 1); // 0x0061B580; 0x004d5103
            break;
        case 0x14: case 0x80: case 0x8b:
            if (Gender == GENDER_FEMALE) {
                ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0;
                ActorInfo->Sounds[3] = 0x52;
                ActorInfo->Sounds[4] = 0;
                ActorInfo->Sounds[5] = 0x17d; ActorInfo->Sounds[6] = 0x17d; ActorInfo->Sounds[7] = 0x17d;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17d], 0x17d, 1); // 0x0061B784; 0x004d5103
                ActorInfo->Sounds[10] = 0;
                ActorInfo->Sounds[8] = 0x57; ActorInfo->Sounds[9] = 0x58;
                ActorInfo->Sounds[11] = 0x17c;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17c], 0x17c, 1); // 0x0061B780; 0x004d5103
                ActorInfo->Sounds[10] = 0x5a;
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0x62;
                ActorInfo->Sounds[12] = 0x81; ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x82;
            } else {
                ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0;
                ActorInfo->Sounds[3] = 0x48;
                ActorInfo->Sounds[4] = 0;
                ActorInfo->Sounds[5] = 0x17d; ActorInfo->Sounds[6] = 0x17d; ActorInfo->Sounds[7] = 0x17d;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17d], 0x17d, 1); // 0x0061B784; 0x004d5103
                ActorInfo->Sounds[10] = 0;
                ActorInfo->Sounds[8] = 0x57; ActorInfo->Sounds[9] = 0x58;
                ActorInfo->Sounds[11] = 0x17c;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x17c], 0x17c, 1); // 0x0061B780; 0x004d5103
                ActorInfo->Sounds[10] = 0x50;
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0x62;
                ActorInfo->Sounds[12] = 0x81; ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x82;
            }
            break;
        case 0x83:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x50; ActorInfo->Sounds[2] = 0x50;
            ActorInfo->Sounds[3] = 0; ActorInfo->Sounds[4] = 0; ActorInfo->Sounds[5] = 0; ActorInfo->Sounds[6] = 0; ActorInfo->Sounds[7] = 0;
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0; ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 1; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x86:
            ActorInfo->Sounds[0] = 0x40;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x18f; ActorInfo->Sounds[5] = 0x18f; ActorInfo->Sounds[6] = 0x18f; ActorInfo->Sounds[7] = 0x18f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x18f], 0x18f, 1); // 0x0061B7CC; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0;
            ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x162;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x162], 0x162, 1); // 0x0061B718; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x87: case 0xa9:
            ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0; ActorInfo->Sounds[5] = 0; ActorInfo->Sounds[6] = 0; ActorInfo->Sounds[7] = 0;
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0; ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x24; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x28: case 0x3b: case 0x89:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x27; ActorInfo->Sounds[2] = 0x27; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x10f; ActorInfo->Sounds[5] = 0x10f; ActorInfo->Sounds[6] = 0x10f; ActorInfo->Sounds[7] = 0x10f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x10f], 0x10f, 1); // 0x0061B5CC; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x10e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x10e], 0x10e, 1); // 0x0061B5C8; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x10d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x10d], 0x10d, 1); // 0x0061B5C4; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0x1c5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c5], 0x1c5, 1); // 0x0061B8A4; 0x004d5103
            break;
        case 0x8a:
            ActorInfo->Sounds[0] = 0x52;
            ActorInfo->Sounds[1] = 0x45; ActorInfo->Sounds[2] = 0x45; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xeb; ActorInfo->Sounds[5] = 0xeb; ActorInfo->Sounds[6] = 0xeb; ActorInfo->Sounds[7] = 0xeb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xeb], 0xeb, 1); // 0x0061B53C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xea; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xea], 0xea, 1); // 0x0061B538; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xe9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe9], 0xe9, 1); // 0x0061B534; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x13: case 0xb8: case 0xc3: case 0xc4: case 0xc6:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x15; ActorInfo->Sounds[2] = 0x15; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xe3; ActorInfo->Sounds[5] = 0xe3; ActorInfo->Sounds[6] = 0xe3; ActorInfo->Sounds[7] = 0xe3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe3], 0xe3, 1); // 0x0061B51C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xe2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe2], 0xe2, 1); // 0x0061B518; 0x004d5103
            ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x25; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xe1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe1], 0xe1, 1); // 0x0061B514; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0xe5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe5], 0xe5, 1); // 0x0061B524; 0x004d5103
            break;
        case 0x39:
            if (Gender == GENDER_FEMALE) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x7c; ActorInfo->Sounds[2] = 0x7c; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x1f7; ActorInfo->Sounds[5] = 0x1f7; ActorInfo->Sounds[6] = 0x1f7; ActorInfo->Sounds[7] = 0x1f7;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f7], 0x1f7, 1); // 0x0061B96C; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x1f8; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f8], 0x1f8, 1); // 0x0061B970; 0x004d5103
                ActorInfo->Sounds[15] = 0x3a; ActorInfo->Sounds[16] = 0x3a; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x1f6;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f6], 0x1f6, 1); // 0x0061B968; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x7d; ActorInfo->Sounds[2] = 0x7d; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x1fa; ActorInfo->Sounds[5] = 0x1fa; ActorInfo->Sounds[6] = 0x1fa; ActorInfo->Sounds[7] = 0x1fa;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1fa], 0x1fa, 1); // 0x0061B978; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x1fb; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1fb], 0x1fb, 1); // 0x0061B97C; 0x004d5103
                ActorInfo->Sounds[15] = 0x3a; ActorInfo->Sounds[16] = 0x3a; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x1f9;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f9], 0x1f9, 1); // 0x0061B974; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            }
            break;
        case 0x77:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x33; ActorInfo->Sounds[2] = 0x33; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x136; ActorInfo->Sounds[5] = 0x136; ActorInfo->Sounds[6] = 0x136; ActorInfo->Sounds[7] = 0x136;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x136], 0x136, 1); // 0x0061B668; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x135; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x135], 0x135, 1); // 0x0061B664; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x134;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x134], 0x134, 1); // 0x0061B660; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x92:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x21; ActorInfo->Sounds[2] = 0x21; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x16a; ActorInfo->Sounds[5] = 0x16a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16a], 0x16a, 1); // 0x0061B738; 0x004d5103
            ActorInfo->Sounds[6] = 0x183; ActorInfo->Sounds[7] = 0x183;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x183], 0x183, 1); // 0x0061B79C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x169;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x169], 0x169, 1); // 0x0061B734; 0x004d5103
            ActorInfo->Sounds[10] = 0;
            goto tail_92_93;
        case 0x93:
            ActorInfo->Sounds[0] = 0x44;
            ActorInfo->Sounds[1] = 0x63; ActorInfo->Sounds[2] = 0x63; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x16a; ActorInfo->Sounds[5] = 0x16a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x16a], 0x16a, 1); // 0x0061B738; 0x004d5103
            ActorInfo->Sounds[6] = 0x183; ActorInfo->Sounds[7] = 0x183;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x183], 0x183, 1); // 0x0061B79C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x169; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x169], 0x169, 1); // 0x0061B734; 0x004d5103
        tail_92_93:
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x14a;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x14a], 0x14a, 1); // 0x0061B6B8; 0x004d5103
            break;
        case 0x95:
            ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xc9; ActorInfo->Sounds[5] = 0xc9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc9], 0xc9, 1); // 0x0061B4B4; 0x004d5103
            ActorInfo->Sounds[6] = 0x180; ActorInfo->Sounds[7] = 0x180;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x180], 0x180, 1); // 0x0061B790; 0x004d5103
lbl_b4b0_95:
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xc8; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc8], 0xc8, 1); // 0x0061B4B0; 0x004d5103
            ActorInfo->Sounds[15] = 8; ActorInfo->Sounds[16] = 8; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xc7;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xc7], 0xc7, 1); // 0x0061B4AC; 0x004d5103
            break;
        case 0x9c:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x34; ActorInfo->Sounds[2] = 0x8e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x228; ActorInfo->Sounds[5] = 0x228; ActorInfo->Sounds[6] = 0x228; ActorInfo->Sounds[7] = 0x228;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x228], 0x228, 1); // 0x0061BA30; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x229; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x229], 0x229, 1); // 0x0061BA34; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x227;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x227], 0x227, 1); // 0x0061BA2C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x63: case 0x9f:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x56; ActorInfo->Sounds[2] = 0x56; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x195; ActorInfo->Sounds[5] = 0x195; ActorInfo->Sounds[6] = 0x195; ActorInfo->Sounds[7] = 0x195;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x195], 0x195, 1); // 0x0061B7E4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x194; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x194], 0x194, 1); // 0x0061B7E0; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x193;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x193], 0x193, 1); // 0x0061B7DC; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x196;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x196], 0x196, 1); // 0x0061B7E8; 0x004d5103
            break;
        case 0x3c: case 0x9b: case 0xa1:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x140; ActorInfo->Sounds[5] = 0x140; ActorInfo->Sounds[6] = 0x140; ActorInfo->Sounds[7] = 0x140;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x140], 0x140, 1); // 0x0061B690; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x13f; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x13f], 0x13f, 1); // 0x0061B68C; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2;
            if (ActorInfo->ScaleFactor > 2.0f) { ActorInfo->Sounds[15] = 0x24; ActorInfo->Sounds[16] = 0x24; }   // 0x005e84e0
            ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x141;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x141], 0x141, 1); // 0x0061B694; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1d0], 0x1d0, 1); // 0x0061B8D0; 0x004d5103
            ActorInfo->Sounds[14] = 0x142;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x142], 0x142, 1); // 0x0061B698; 0x004d5103
            break;
        case 0xa3:
            ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xe8; ActorInfo->Sounds[5] = 0xe8; ActorInfo->Sounds[6] = 0xe8; ActorInfo->Sounds[7] = 0xe8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe8], 0xe8, 1); // 0x0061B530; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xe7; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe7], 0xe7, 1); // 0x0061B52C; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xe6;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe6], 0xe6, 1); // 0x0061B528; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x1b8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1b8], 0x1b8, 1); // 0x0061B870; 0x004d5103
            break;
        case 0xa5:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x14; ActorInfo->Sounds[2] = 0x14; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0xe3; ActorInfo->Sounds[5] = 0xe3; ActorInfo->Sounds[6] = 0xe3; ActorInfo->Sounds[7] = 0xe3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe3], 0xe3, 1); // 0x0061B51C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xe2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe2], 0xe2, 1); // 0x0061B518; 0x004d5103
            ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x25; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xe1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe1], 0xe1, 1); // 0x0061B514; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0xe4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xe4], 0xe4, 1); // 0x0061B520; 0x004d5103
            break;
        case 0xa7:
            ActorInfo->Sounds[0] = 0; ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x158; ActorInfo->Sounds[5] = 0x158; ActorInfo->Sounds[6] = 0x158; ActorInfo->Sounds[7] = 0x158;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x158], 0x158, 1); // 0x0061B6F0; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x157; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x157], 0x157, 1); // 0x0061B6EC; 0x004d5103
            ActorInfo->Sounds[15] = 0x3c; ActorInfo->Sounds[16] = 0x3c; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x156;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x156], 0x156, 1); // 0x0061B6E8; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x1c4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1c4], 0x1c4, 1); // 0x0061B8A0; 0x004d5103
            break;
        case 0x60:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xb; ActorInfo->Sounds[2] = 0xb; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1ac; ActorInfo->Sounds[5] = 0x1ac; ActorInfo->Sounds[6] = 0x1ac; ActorInfo->Sounds[7] = 0x1ac;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ac], 0x1ac, 1); // 0x0061B840; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0xce; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0xce], 0xce, 1); // 0x0061B4C8; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1ab;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ab], 0x1ab, 1); // 0x0061B83C; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x1ad;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ad], 0x1ad, 1); // 0x0061B844; 0x004d5103
            break;
        case 0xb5:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x6f; ActorInfo->Sounds[2] = 0x6f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1d5; ActorInfo->Sounds[5] = 0x1d5; ActorInfo->Sounds[6] = 0x1d5; ActorInfo->Sounds[7] = 0x1d5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1d5], 0x1d5, 1); // 0x0061B8E4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1d6;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1d6], 0x1d6, 1); // 0x0061B8E8; 0x004d5103
            ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1d4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1d4], 0x1d4, 1); // 0x0061B8E0; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xb2:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x70; ActorInfo->Sounds[2] = 0x70; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1d8; ActorInfo->Sounds[5] = 0x1d8; ActorInfo->Sounds[6] = 0x1d8; ActorInfo->Sounds[7] = 0x1d8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1d8], 0x1d8, 1); // 0x0061B8F0; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1d9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1d9], 0x1d9, 1); // 0x0061B8F4; 0x004d5103
            ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1d7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1d7], 0x1d7, 1); // 0x0061B8EC; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xa8:
            ActorInfo->Sounds[0] = 4;
            ActorInfo->Sounds[1] = 0x71; ActorInfo->Sounds[2] = 0x71; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1dc; ActorInfo->Sounds[5] = 0x1dc; ActorInfo->Sounds[6] = 0x1dc; ActorInfo->Sounds[7] = 0x1dc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1dc], 0x1dc, 1); // 0x0061B900; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1dd; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1dd], 0x1dd, 1); // 0x0061B904; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1da;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1da], 0x1da, 1); // 0x0061B8F8; 0x004d5103
            ActorInfo->Sounds[13] = 0x1db;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1db], 0x1db, 1); // 0x0061B8FC; 0x004d5103
            ActorInfo->Sounds[14] = 0;
            break;
        case 0xbf:
            if (Texture == 3) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x74; ActorInfo->Sounds[2] = 0x75; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0xc6; ActorInfo->Sounds[5] = 0xc6;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xc6], 0xc6, 1); // 0x0061B4A8; 0x004d5103
                ActorInfo->Sounds[6] = 0x1e5; ActorInfo->Sounds[7] = 0x1e5;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1e5], 0x1e5, 1); // 0x0061B924; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x1e6; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1e6], 0x1e6, 1); // 0x0061B928; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x1e4;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1e4], 0x1e4, 1); // 0x0061B920; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0xc4;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0xc4], 0xc4, 1); // 0x0061B4A0; 0x004d5103
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x73; ActorInfo->Sounds[2] = 0x73; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x1e2; ActorInfo->Sounds[5] = 0x1e2; ActorInfo->Sounds[6] = 0x1e2; ActorInfo->Sounds[7] = 0x1e2;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1e2], 0x1e2, 1); // 0x0061B918; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x1e3; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1e3], 0x1e3, 1); // 0x0061B91C; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x1e1;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1e1], 0x1e1, 1); // 0x0061B914; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            }
            break;
        case 0xb1:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x73; ActorInfo->Sounds[2] = 0x73; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1e2; ActorInfo->Sounds[5] = 0x1e2; ActorInfo->Sounds[6] = 0x1e2; ActorInfo->Sounds[7] = 0x1e2;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1e2], 0x1e2, 1); // 0x0061B918; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1e3; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1e3], 0x1e3, 1); // 0x0061B91C; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1e1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1e1], 0x1e1, 1); // 0x0061B914; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xb7:
            if (Gender == GENDER_FEMALE) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x78; ActorInfo->Sounds[2] = 0x79; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x1ee; ActorInfo->Sounds[5] = 0x1ee; ActorInfo->Sounds[6] = 0x1ee; ActorInfo->Sounds[7] = 0x1ee;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ee], 0x1ee, 1); // 0x0061B948; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x1ef; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ef], 0x1ef, 1); // 0x0061B94C; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x1ed;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ed], 0x1ed, 1); // 0x0061B944; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x77; ActorInfo->Sounds[2] = 0x77; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x1eb; ActorInfo->Sounds[5] = 0x1eb; ActorInfo->Sounds[6] = 0x1eb; ActorInfo->Sounds[7] = 0x1eb;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1eb], 0x1eb, 1); // 0x0061B93C; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x1ec; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ec], 0x1ec, 1); // 0x0061B940; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x1ea;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ea], 0x1ea, 1); // 0x0061B938; 0x004d5103
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            }
            break;
        case 0xaa:
            ActorInfo->Sounds[0] = 0x4f;
            ActorInfo->Sounds[1] = 0x7a; ActorInfo->Sounds[2] = 0x7a; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1f1; ActorInfo->Sounds[5] = 0x1f1; ActorInfo->Sounds[6] = 0x1f1; ActorInfo->Sounds[7] = 0x1f1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f1], 0x1f1, 1); // 0x0061B954; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1f2;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f2], 0x1f2, 1); // 0x0061B958; 0x004d5103
            ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1f0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f0], 0x1f0, 1); // 0x0061B950; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xc0:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x7b; ActorInfo->Sounds[2] = 0x7b; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1f4; ActorInfo->Sounds[5] = 0x1f4; ActorInfo->Sounds[6] = 0x1f4; ActorInfo->Sounds[7] = 0x1f4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f4], 0x1f4, 1); // 0x0061B960; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1f5; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f5], 0x1f5, 1); // 0x0061B964; 0x004d5103
            ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x25; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0xe1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1f3], 0x1f3, 1); // 0x0061B95C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xaf:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x7e; ActorInfo->Sounds[2] = 0x7e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x1fd; ActorInfo->Sounds[5] = 0x1fd; ActorInfo->Sounds[6] = 0x1fd; ActorInfo->Sounds[7] = 0x1fd;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1fd], 0x1fd, 1); // 0x0061B984; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x1fe;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1fe], 0x1fe, 1); // 0x0061B988; 0x004d5103
            ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1fc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1fc], 0x1fc, 1); // 0x0061B980; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xb6:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x7f; ActorInfo->Sounds[2] = 0x7f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x200; ActorInfo->Sounds[5] = 0x200; ActorInfo->Sounds[6] = 0x200; ActorInfo->Sounds[7] = 0x200;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x200], 0x200, 1); // 0x0061B990; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x201;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x201], 0x201, 1); // 0x0061B994; 0x004d5103
            ActorInfo->Sounds[10] = 0;
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x1ff;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1ff], 0x1ff, 1); // 0x0061B98C; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xbc:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x80; ActorInfo->Sounds[2] = 0x80; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x203; ActorInfo->Sounds[5] = 0x203; ActorInfo->Sounds[6] = 0x203; ActorInfo->Sounds[7] = 0x203;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x203], 0x203, 1); // 0x0061B99C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x204; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x204], 0x204, 1); // 0x0061B9A0; 0x004d5103
            ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x24; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x202;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x202], 0x202, 1); // 0x0061B998; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xbd:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x81; ActorInfo->Sounds[2] = 0x81; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x206; ActorInfo->Sounds[5] = 0x206; ActorInfo->Sounds[6] = 0x206; ActorInfo->Sounds[7] = 0x206;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x206], 0x206, 1); // 0x0061B9A8; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x207; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x207], 0x207, 1); // 0x0061B9AC; 0x004d5103
            ActorInfo->Sounds[15] = 0x25; ActorInfo->Sounds[16] = 0x24; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x205;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x205], 0x205, 1); // 0x0061B9A4; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xb9:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x82; ActorInfo->Sounds[2] = 0x82; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x209; ActorInfo->Sounds[5] = 0x209; ActorInfo->Sounds[6] = 0x209; ActorInfo->Sounds[7] = 0x209;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x209], 0x209, 1); // 0x0061B9B4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x20a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x20a], 0x20a, 1); // 0x0061B9B8; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x208;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x208], 0x208, 1); // 0x0061B9B0; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xab:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x93; ActorInfo->Sounds[2] = 0x93; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x237; ActorInfo->Sounds[5] = 0x237; ActorInfo->Sounds[6] = 0x237; ActorInfo->Sounds[7] = 0x237;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x237], 0x237, 1); // 0x0061BA6C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x238; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x238], 0x238, 1); // 0x0061BA70; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x236;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x236], 0x236, 1); // 0x0061BA68; 0x004d5103
            break;
        case 0xac:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x86; ActorInfo->Sounds[2] = 0x87; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x215; ActorInfo->Sounds[5] = 0x215; ActorInfo->Sounds[6] = 0x215; ActorInfo->Sounds[7] = 0x215;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x215], 0x215, 1); // 0x0061B9E4; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x216; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x216], 0x216, 1); // 0x0061B9E8; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x214;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x214], 0x214, 1); // 0x0061B9E0; 0x004d5103
            break;
        case 0xbe:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x89; ActorInfo->Sounds[2] = 0x89; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x21b; ActorInfo->Sounds[5] = 0x21b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x21b], 0x21b, 1); // 0x0061B9FC; 0x004d5103
            ActorInfo->Sounds[6] = 0x21c; ActorInfo->Sounds[7] = 0x21c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x21c], 0x21c, 1); // 0x0061BA00; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x21d; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x21d], 0x21d, 1); // 0x0061BA04; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x21a;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x21a], 0x21a, 1); // 0x0061B9F8; 0x004d5103
            break;
        case 0xb0:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x8d; ActorInfo->Sounds[2] = 0x8d; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x225; ActorInfo->Sounds[5] = 0x225; ActorInfo->Sounds[6] = 0x225; ActorInfo->Sounds[7] = 0x225;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x225], 0x225, 1); // 0x0061BA24; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x226; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x226], 0x226, 1); // 0x0061BA28; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x224;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x224], 0x224, 1); // 0x0061BA20; 0x004d5103
            break;
        case 0xae:
            ActorInfo->Sounds[0] = 0x37;
            ActorInfo->Sounds[1] = 0x8f; ActorInfo->Sounds[2] = 0x8f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x22b; ActorInfo->Sounds[5] = 0x22b; ActorInfo->Sounds[6] = 0x22b; ActorInfo->Sounds[7] = 0x22b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x22b], 0x22b, 1); // 0x0061BA3C; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x22c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x22c], 0x22c, 1); // 0x0061BA40; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x22a;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x22a], 0x22a, 1); // 0x0061BA38; 0x004d5103
            break;
        case 0xad:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x90; ActorInfo->Sounds[2] = 0x90; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x22e; ActorInfo->Sounds[5] = 0x22e; ActorInfo->Sounds[6] = 0x22e; ActorInfo->Sounds[7] = 0x22e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x22e], 0x22e, 1); // 0x0061BA48; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x22f; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x22f], 0x22f, 1); // 0x0061BA4C; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x22d;
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x22d], 0x22d, 1); // 0x0061BA44; 0x004d5103
            break;
        case 0xc2:
            ActorInfo->Sounds[0] = 0;
            if (Height > 10.0f) {   // 0x005e6f58
                ActorInfo->Sounds[1] = 0x91; ActorInfo->Sounds[2] = 0x91; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x231; ActorInfo->Sounds[5] = 0x231; ActorInfo->Sounds[6] = 0x231; ActorInfo->Sounds[7] = 0x231;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x231], 0x231, 1); // 0x0061BA54; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x232; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x232], 0x232, 1); // 0x0061BA58; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x230;
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x230], 0x230, 1); // 0x0061BA50; 0x004d5103
            } else {
                ActorInfo->Sounds[1] = 0x92; ActorInfo->Sounds[2] = 0x92; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x234; ActorInfo->Sounds[5] = 0x234; ActorInfo->Sounds[6] = 0x234; ActorInfo->Sounds[7] = 0x234;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x234], 0x234, 1); // 0x0061BA60; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x235; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x235], 0x235, 1); // 0x0061BA64; 0x004d5103
                ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x233;
                ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[0x233], 0x233, 1); // 0x0061BA5C; 0x004d5103
            }
            break;
        case 0xda:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x95; ActorInfo->Sounds[2] = 0x95; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x23a; ActorInfo->Sounds[5] = 0x23a; ActorInfo->Sounds[6] = 0x23a; ActorInfo->Sounds[7] = 0x23a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x23b; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x97; ActorInfo->Sounds[16] = 0x96; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x239;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x23c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xca:
            if (Gender == GENDER_FEMALE) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x98; ActorInfo->Sounds[2] = 0x98; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x23e; ActorInfo->Sounds[5] = 0x23e; ActorInfo->Sounds[6] = 0x23e; ActorInfo->Sounds[7] = 0x23e;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x23f; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[15] = 0x9a; ActorInfo->Sounds[16] = 0x99; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x23d;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0x240;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x9b; ActorInfo->Sounds[2] = 0x9b; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x242; ActorInfo->Sounds[5] = 0x242; ActorInfo->Sounds[6] = 0x242; ActorInfo->Sounds[7] = 0x242;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x243; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[15] = 0x9d; ActorInfo->Sounds[16] = 0x9c; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x241;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0x244;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            }
            break;
        case 0xcd:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x9e; ActorInfo->Sounds[2] = 0x9e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x246; ActorInfo->Sounds[5] = 0x246; ActorInfo->Sounds[6] = 0x246; ActorInfo->Sounds[7] = 0x246;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x247; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xa0; ActorInfo->Sounds[16] = 0x9f; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x245;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x248;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xce:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xa1; ActorInfo->Sounds[2] = 0xa1; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x24a; ActorInfo->Sounds[5] = 0x24a; ActorInfo->Sounds[6] = 0x24a; ActorInfo->Sounds[7] = 0x24a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x24b; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xa3; ActorInfo->Sounds[16] = 0xa2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x249;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xcf:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xa4; ActorInfo->Sounds[2] = 0xa4; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x24d; ActorInfo->Sounds[5] = 0x24d; ActorInfo->Sounds[6] = 0x24d; ActorInfo->Sounds[7] = 0x24d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x24e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xa6; ActorInfo->Sounds[16] = 0xa5; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x24c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xdc:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xa7; ActorInfo->Sounds[2] = 0xa7; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x250; ActorInfo->Sounds[5] = 0x250; ActorInfo->Sounds[6] = 0x250; ActorInfo->Sounds[7] = 0x250;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x251; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xa9; ActorInfo->Sounds[16] = 0xa8; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x24f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xd9:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xaa; ActorInfo->Sounds[2] = 0xaa; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x253; ActorInfo->Sounds[5] = 0x253; ActorInfo->Sounds[6] = 0x253; ActorInfo->Sounds[7] = 0x253;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x254; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xac; ActorInfo->Sounds[16] = 0xab; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x252;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x255;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xd7:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xad; ActorInfo->Sounds[2] = 0xad; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x257; ActorInfo->Sounds[5] = 0x257; ActorInfo->Sounds[6] = 0x257; ActorInfo->Sounds[7] = 0x257;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x258; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xaf; ActorInfo->Sounds[16] = 0xae; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x256;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x259;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xd6:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xb0; ActorInfo->Sounds[2] = 0xb0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x25b; ActorInfo->Sounds[5] = 0x25b; ActorInfo->Sounds[6] = 0x25b; ActorInfo->Sounds[7] = 0x25b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x25c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x25a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x25d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xcb:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xb1; ActorInfo->Sounds[2] = 0xb1; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x25f; ActorInfo->Sounds[5] = 0x25f; ActorInfo->Sounds[6] = 0x25f; ActorInfo->Sounds[7] = 0x25f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x260; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xb3; ActorInfo->Sounds[16] = 0xb2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x25e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xdb:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xb4; ActorInfo->Sounds[2] = 0xb4; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x262; ActorInfo->Sounds[5] = 0x262; ActorInfo->Sounds[6] = 0x262; ActorInfo->Sounds[7] = 0x262;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x263; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xb6; ActorInfo->Sounds[16] = 0xb5; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x261;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x264;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xd0:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xb7; ActorInfo->Sounds[2] = 0xb7; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x266; ActorInfo->Sounds[5] = 0x266; ActorInfo->Sounds[6] = 0x266; ActorInfo->Sounds[7] = 0x266;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x267; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xb9; ActorInfo->Sounds[16] = 0xb8; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x265;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x268;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xd1:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xba; ActorInfo->Sounds[2] = 0xba; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x26a; ActorInfo->Sounds[5] = 0x26a; ActorInfo->Sounds[6] = 0x26a; ActorInfo->Sounds[7] = 0x26a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x26b; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xbc; ActorInfo->Sounds[16] = 0xbb; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x269;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x26c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xdf:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xbd; ActorInfo->Sounds[2] = 0xbd; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x26e; ActorInfo->Sounds[5] = 0x26e; ActorInfo->Sounds[6] = 0x26e; ActorInfo->Sounds[7] = 0x26e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x26f; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xbf; ActorInfo->Sounds[16] = 0xbe; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x26d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xe5:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x271; ActorInfo->Sounds[5] = 0x271; ActorInfo->Sounds[6] = 0x271; ActorInfo->Sounds[7] = 0x271;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x272; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xc2; ActorInfo->Sounds[16] = 0xc1; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x270;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xe3:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xc3; ActorInfo->Sounds[2] = 0xc3; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x274; ActorInfo->Sounds[5] = 0x274; ActorInfo->Sounds[6] = 0x274; ActorInfo->Sounds[7] = 0x274;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x275; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xc5; ActorInfo->Sounds[16] = 0xc4; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x273;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xe2:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xc6; ActorInfo->Sounds[2] = 0xc6; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x277; ActorInfo->Sounds[5] = 0x277; ActorInfo->Sounds[6] = 0x277; ActorInfo->Sounds[7] = 0x277;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x278; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xc8; ActorInfo->Sounds[16] = 0xc7; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x276;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x279;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xde:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xc9; ActorInfo->Sounds[2] = 0xc9; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x27b; ActorInfo->Sounds[5] = 0x27b; ActorInfo->Sounds[6] = 0x27b; ActorInfo->Sounds[7] = 0x27b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x27c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xcb; ActorInfo->Sounds[16] = 0xca; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x27a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xe4:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xcc; ActorInfo->Sounds[2] = 0xcc; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x27e; ActorInfo->Sounds[5] = 0x27e; ActorInfo->Sounds[6] = 0x27e; ActorInfo->Sounds[7] = 0x27e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x27f; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xce; ActorInfo->Sounds[16] = 0xcd; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x27d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x280;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xe1:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xcf; ActorInfo->Sounds[2] = 0xcf; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x282; ActorInfo->Sounds[5] = 0x282; ActorInfo->Sounds[6] = 0x282; ActorInfo->Sounds[7] = 0x282;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x283; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xd1; ActorInfo->Sounds[16] = 0xd0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x281;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x284;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xe8:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xd2; ActorInfo->Sounds[2] = 0xd2; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x286; ActorInfo->Sounds[5] = 0x286; ActorInfo->Sounds[6] = 0x286; ActorInfo->Sounds[7] = 0x286;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x287; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xd4; ActorInfo->Sounds[16] = 0xd3; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x285;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xe7:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xd5; ActorInfo->Sounds[2] = 0xd5; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x289; ActorInfo->Sounds[5] = 0x289; ActorInfo->Sounds[6] = 0x289; ActorInfo->Sounds[7] = 0x289;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x28a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x288;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x28b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xd2:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xd8; ActorInfo->Sounds[2] = 0xd8; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x28d; ActorInfo->Sounds[5] = 0x28d; ActorInfo->Sounds[6] = 0x28d; ActorInfo->Sounds[7] = 0x28d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x28e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x28c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x28f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xd4:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xd6; ActorInfo->Sounds[2] = 0xd6; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x28d; ActorInfo->Sounds[5] = 0x28d; ActorInfo->Sounds[6] = 0x28d; ActorInfo->Sounds[7] = 0x28d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x28e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x28c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x28f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xd3:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xd7; ActorInfo->Sounds[2] = 0xd7; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x28d; ActorInfo->Sounds[5] = 0x28d; ActorInfo->Sounds[6] = 0x28d; ActorInfo->Sounds[7] = 0x28d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x28e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x28c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x28f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xe6:
            if (Gender == GENDER_MALE) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0xd9; ActorInfo->Sounds[2] = 0xd9; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x291; ActorInfo->Sounds[5] = 0x291; ActorInfo->Sounds[6] = 0x291; ActorInfo->Sounds[7] = 0x291;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x292; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[15] = 0xdb; ActorInfo->Sounds[16] = 0xda; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x290;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0x293;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0xdc; ActorInfo->Sounds[2] = 0xdc; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x295; ActorInfo->Sounds[5] = 0x295; ActorInfo->Sounds[6] = 0x295; ActorInfo->Sounds[7] = 0x295;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x296; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[15] = 0xde; ActorInfo->Sounds[16] = 0xdd; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x294;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0x297;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            }
            break;
        case 0xd8:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xdf; ActorInfo->Sounds[2] = 0xdf; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x17a; ActorInfo->Sounds[5] = 0x17a; ActorInfo->Sounds[6] = 0x17a; ActorInfo->Sounds[7] = 0x17a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x178; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xe1; ActorInfo->Sounds[16] = 0xe0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x298;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x299;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xea:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xe2; ActorInfo->Sounds[2] = 0xe2; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x140; ActorInfo->Sounds[5] = 0x140; ActorInfo->Sounds[6] = 0x140; ActorInfo->Sounds[7] = 0x140;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x140], 0x140, 1); // 0x0061B690; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x29a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xe4; ActorInfo->Sounds[16] = 0xe3;
            if (ActorInfo->ScaleFactor > 2.0f) { ActorInfo->Sounds[15] = 0x24; ActorInfo->Sounds[16] = 0x24; }   // 0x005e84e0
            ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x141;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x141], 0x141, 1); // 0x0061B694; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x1d0], 0x1d0, 1); // 0x0061B8D0; 0x004d5103
            ActorInfo->Sounds[14] = 0x142;
            g_pEqSoundManager->WaveLoad(g_WaveNames[0x142], 0x142, 1); // 0x0061B698; 0x004d5103
            break;
        case 0xeb:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xe5; ActorInfo->Sounds[2] = 0xe5; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x29c; ActorInfo->Sounds[5] = 0x29c; ActorInfo->Sounds[6] = 0x29c; ActorInfo->Sounds[7] = 0x29c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x29d; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xe7; ActorInfo->Sounds[16] = 0xe6; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x29b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x29e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xed:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2a0; ActorInfo->Sounds[5] = 0x2a0; ActorInfo->Sounds[6] = 0x2a0; ActorInfo->Sounds[7] = 0x2a0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2a1; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xe9; ActorInfo->Sounds[16] = 0xe8; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x29f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2a2;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xdd:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xea; ActorInfo->Sounds[2] = 0xea; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2a4; ActorInfo->Sounds[5] = 0x2a4; ActorInfo->Sounds[6] = 0x2a4; ActorInfo->Sounds[7] = 0x2a4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2a5; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xec; ActorInfo->Sounds[16] = 0xeb; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2a3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xe0:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xed; ActorInfo->Sounds[2] = 0xed; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2a7; ActorInfo->Sounds[5] = 0x2a7; ActorInfo->Sounds[6] = 0x2a7; ActorInfo->Sounds[7] = 0x2a7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2a8; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2a6;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2a9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xec:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xee; ActorInfo->Sounds[2] = 0xee; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2ac; ActorInfo->Sounds[5] = 0x2ac; ActorInfo->Sounds[6] = 0x2ac; ActorInfo->Sounds[7] = 0x2ac;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2ad; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xf0; ActorInfo->Sounds[16] = 0xef; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2aa;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0x2aa;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[13]], ActorInfo->Sounds[13], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[14] = 0x2ae;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xc9:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xf4; ActorInfo->Sounds[2] = 0xf4; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2b3; ActorInfo->Sounds[5] = 0x2b3; ActorInfo->Sounds[6] = 0x2b3; ActorInfo->Sounds[7] = 0x2b3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2b4; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xf6; ActorInfo->Sounds[16] = 0xf5; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2b2;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xd5:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xf7; ActorInfo->Sounds[2] = 0xf7; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2b6; ActorInfo->Sounds[5] = 0x2b6; ActorInfo->Sounds[6] = 0x2b6; ActorInfo->Sounds[7] = 0x2b6;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2b7; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xf9; ActorInfo->Sounds[16] = 0xf8; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2b5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xc8:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xfa; ActorInfo->Sounds[2] = 0xfa; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2cc; ActorInfo->Sounds[5] = 0x2cc; ActorInfo->Sounds[6] = 0x2cc; ActorInfo->Sounds[7] = 0x2cc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2cd; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xfc; ActorInfo->Sounds[16] = 0xfb; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2cb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xc7:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0xfd; ActorInfo->Sounds[2] = 0xfd; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2cf; ActorInfo->Sounds[5] = 0x2cf; ActorInfo->Sounds[6] = 0x2cf; ActorInfo->Sounds[7] = 0x2cf;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2d0; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0xff; ActorInfo->Sounds[16] = 0xfe; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2ce;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xf1:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x100; ActorInfo->Sounds[2] = 0x100; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2d2; ActorInfo->Sounds[5] = 0x2d2; ActorInfo->Sounds[6] = 0x2d2; ActorInfo->Sounds[7] = 0x2d2;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2d3; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2d1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0xf2:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x101; ActorInfo->Sounds[2] = 0x101; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2d5; ActorInfo->Sounds[5] = 0x2d5; ActorInfo->Sounds[6] = 0x2d5; ActorInfo->Sounds[7] = 0x2d5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2d6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2d4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2d7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xf3:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x102; ActorInfo->Sounds[2] = 0x102; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2d9; ActorInfo->Sounds[5] = 0x2d9; ActorInfo->Sounds[6] = 0x2d9; ActorInfo->Sounds[7] = 0x2d9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2da; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 1; ActorInfo->Sounds[16] = 2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2d8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2db;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x143:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x103; ActorInfo->Sounds[2] = 0x103; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2dd; ActorInfo->Sounds[5] = 0x2dd; ActorInfo->Sounds[6] = 0x2dd; ActorInfo->Sounds[7] = 0x2dd;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2de; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x105; ActorInfo->Sounds[16] = 0x104; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2dc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2df;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x123:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x106; ActorInfo->Sounds[2] = 0x106; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2e1; ActorInfo->Sounds[5] = 0x2e1; ActorInfo->Sounds[6] = 0x2e1; ActorInfo->Sounds[7] = 0x2e1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2e2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x108; ActorInfo->Sounds[16] = 0x107; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2e0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2e3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x112:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x109; ActorInfo->Sounds[2] = 0x109; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2e5; ActorInfo->Sounds[5] = 0x2e5; ActorInfo->Sounds[6] = 0x2e5; ActorInfo->Sounds[7] = 0x2e5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2e6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x10b; ActorInfo->Sounds[16] = 0x10a; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2e4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2e7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x117:
            ActorInfo->Sounds[0] = 0x10d;
            ActorInfo->Sounds[1] = 0x10c; ActorInfo->Sounds[2] = 0x10c; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2e9; ActorInfo->Sounds[5] = 0x2e9; ActorInfo->Sounds[6] = 0x2e9; ActorInfo->Sounds[7] = 0x2e9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2ea; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x10e; ActorInfo->Sounds[16] = 0x15f; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2e8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2eb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xff:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x10f; ActorInfo->Sounds[2] = 0x10f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2ed; ActorInfo->Sounds[5] = 0x2ed; ActorInfo->Sounds[6] = 0x2ed; ActorInfo->Sounds[7] = 0x2ed;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2ee; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x111; ActorInfo->Sounds[16] = 0x110; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2ec;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2ef;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x10c:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x112; ActorInfo->Sounds[2] = 0x112; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2f1; ActorInfo->Sounds[5] = 0x2f1; ActorInfo->Sounds[6] = 0x2f1; ActorInfo->Sounds[7] = 0x2f1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2f2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x114; ActorInfo->Sounds[16] = 0x113; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2f0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2f3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x10d:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x115; ActorInfo->Sounds[2] = 0x115; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2f5; ActorInfo->Sounds[5] = 0x2f5; ActorInfo->Sounds[6] = 0x2f5; ActorInfo->Sounds[7] = 0x2f5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2f6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x117; ActorInfo->Sounds[16] = 0x116; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2f4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2f7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xf9:
            ActorInfo->Sounds[0] = 0x11a;
            ActorInfo->Sounds[1] = 0x118; ActorInfo->Sounds[2] = 0x118; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2f9; ActorInfo->Sounds[5] = 0x2f9; ActorInfo->Sounds[6] = 0x2f9; ActorInfo->Sounds[7] = 0x2f9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2fa; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x11b; ActorInfo->Sounds[16] = 0x119; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2f8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2fb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xf8:
            ActorInfo->Sounds[0] = 0x11e;
            ActorInfo->Sounds[1] = 0x11c; ActorInfo->Sounds[2] = 0x11c; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x2fd; ActorInfo->Sounds[5] = 0x2fd; ActorInfo->Sounds[6] = 0x2fd; ActorInfo->Sounds[7] = 0x2fd;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x2fe; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x11f; ActorInfo->Sounds[16] = 0x11d; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x2fc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x2ff;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x12e:
            ActorInfo->Sounds[0] = 0x122;
            ActorInfo->Sounds[1] = 0x120; ActorInfo->Sounds[2] = 0x120; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x301; ActorInfo->Sounds[5] = 0x301; ActorInfo->Sounds[6] = 0x301; ActorInfo->Sounds[7] = 0x301;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x302; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x123; ActorInfo->Sounds[16] = 0x121; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x300;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x303;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x103:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x124; ActorInfo->Sounds[2] = 0x124; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x305; ActorInfo->Sounds[5] = 0x305; ActorInfo->Sounds[6] = 0x305; ActorInfo->Sounds[7] = 0x305;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x306; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x126; ActorInfo->Sounds[16] = 0x125; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x304;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x307;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x114:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x127; ActorInfo->Sounds[2] = 0x127; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x309; ActorInfo->Sounds[5] = 0x309; ActorInfo->Sounds[6] = 0x309; ActorInfo->Sounds[7] = 0x309;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x30a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x129; ActorInfo->Sounds[16] = 0x128; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x308;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x30b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xfd:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x12a; ActorInfo->Sounds[2] = 0x12a; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x30d; ActorInfo->Sounds[5] = 0x30d; ActorInfo->Sounds[6] = 0x30d; ActorInfo->Sounds[7] = 0x30d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x30e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x12c; ActorInfo->Sounds[16] = 0x12b; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x30c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x30f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x140:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x12d; ActorInfo->Sounds[2] = 0x12d; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x311; ActorInfo->Sounds[5] = 0x311; ActorInfo->Sounds[6] = 0x311; ActorInfo->Sounds[7] = 0x311;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x312; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x310;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x313;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x124:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x12e; ActorInfo->Sounds[2] = 0x12e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x315; ActorInfo->Sounds[5] = 0x315; ActorInfo->Sounds[6] = 0x315; ActorInfo->Sounds[7] = 0x315;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x316; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x130; ActorInfo->Sounds[16] = 0x12f; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x314;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x317;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x11c:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x131; ActorInfo->Sounds[2] = 0x131; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x319; ActorInfo->Sounds[5] = 0x319; ActorInfo->Sounds[6] = 0x319; ActorInfo->Sounds[7] = 0x319;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x31a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x133; ActorInfo->Sounds[16] = 0x132; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x318;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x31b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x125:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x134; ActorInfo->Sounds[2] = 0x134; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x31d; ActorInfo->Sounds[5] = 0x31d; ActorInfo->Sounds[6] = 0x31d; ActorInfo->Sounds[7] = 0x31d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x31e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x136; ActorInfo->Sounds[16] = 0x135; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x31c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x31f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x118:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x321; ActorInfo->Sounds[5] = 0x321; ActorInfo->Sounds[6] = 0x321; ActorInfo->Sounds[7] = 0x321;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x322; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x138; ActorInfo->Sounds[16] = 0x137; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x320;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x323;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x113:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x139; ActorInfo->Sounds[2] = 0x139; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x325; ActorInfo->Sounds[5] = 0x325; ActorInfo->Sounds[6] = 0x325; ActorInfo->Sounds[7] = 0x325;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x326; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x13b; ActorInfo->Sounds[16] = 0x13a; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x324;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x327;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xfb:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x13c; ActorInfo->Sounds[2] = 0x13c; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x329; ActorInfo->Sounds[5] = 0x329; ActorInfo->Sounds[6] = 0x329; ActorInfo->Sounds[7] = 0x329;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x32a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x13e; ActorInfo->Sounds[16] = 0x13d; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x328;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x32b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x12c:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x13f; ActorInfo->Sounds[2] = 0x13f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x32d; ActorInfo->Sounds[5] = 0x32d; ActorInfo->Sounds[6] = 0x32d; ActorInfo->Sounds[7] = 0x32d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x32e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x141; ActorInfo->Sounds[16] = 0x140; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x32c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x32f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x11a:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x142; ActorInfo->Sounds[2] = 0x142; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x17a; ActorInfo->Sounds[5] = 0x17a; ActorInfo->Sounds[6] = 0x17a; ActorInfo->Sounds[7] = 0x17a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x178; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x144; ActorInfo->Sounds[16] = 0x143; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x330;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x331;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x111:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x145; ActorInfo->Sounds[2] = 0x145; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x333; ActorInfo->Sounds[5] = 0x333; ActorInfo->Sounds[6] = 0x333; ActorInfo->Sounds[7] = 0x333;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x334; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x147; ActorInfo->Sounds[16] = 0x146; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x332;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x335;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x116:
            ActorInfo->Sounds[0] = 0x14a;
            ActorInfo->Sounds[1] = 0x148; ActorInfo->Sounds[2] = 0x148; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x337; ActorInfo->Sounds[5] = 0x337; ActorInfo->Sounds[6] = 0x337; ActorInfo->Sounds[7] = 0x337;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x338; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x14b; ActorInfo->Sounds[16] = 0x149; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x336;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x339;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x10a:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x14c; ActorInfo->Sounds[2] = 0x14c; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x33b; ActorInfo->Sounds[5] = 0x33b; ActorInfo->Sounds[6] = 0x33b; ActorInfo->Sounds[7] = 0x33b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x33c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x14e; ActorInfo->Sounds[16] = 0x14d; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x33a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x33d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x13b:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x14f; ActorInfo->Sounds[2] = 0x14f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x33f; ActorInfo->Sounds[5] = 0x33f; ActorInfo->Sounds[6] = 0x33f; ActorInfo->Sounds[7] = 0x33f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x340; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x151; ActorInfo->Sounds[16] = 0x150; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x33e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x341;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x10b:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x152; ActorInfo->Sounds[2] = 0x152; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x343; ActorInfo->Sounds[5] = 0x343; ActorInfo->Sounds[6] = 0x343; ActorInfo->Sounds[7] = 0x343;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x344; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x154; ActorInfo->Sounds[16] = 0x153; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x342;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x345;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x109:
            ActorInfo->Sounds[0] = 0x1ef;
            ActorInfo->Sounds[1] = 0x155; ActorInfo->Sounds[2] = 0x155; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x347; ActorInfo->Sounds[5] = 0x347; ActorInfo->Sounds[6] = 0x347; ActorInfo->Sounds[7] = 0x347;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x348; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x157; ActorInfo->Sounds[16] = 0x156; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x346;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x349;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x128:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x158; ActorInfo->Sounds[2] = 0x158; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x34b; ActorInfo->Sounds[5] = 0x34b; ActorInfo->Sounds[6] = 0x34b; ActorInfo->Sounds[7] = 0x34b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x34c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x15a; ActorInfo->Sounds[16] = 0x159; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x34a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x34d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x119:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x15b; ActorInfo->Sounds[2] = 0x15b; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x34f; ActorInfo->Sounds[5] = 0x34f; ActorInfo->Sounds[6] = 0x34f; ActorInfo->Sounds[7] = 0x34f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x350; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x15d; ActorInfo->Sounds[16] = 0x15c; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x34e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x351;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x104:
            ActorInfo->Sounds[0] = 0x160;
            ActorInfo->Sounds[1] = 0x15e; ActorInfo->Sounds[2] = 0x15e; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x353; ActorInfo->Sounds[5] = 0x353; ActorInfo->Sounds[6] = 0x353; ActorInfo->Sounds[7] = 0x353;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x354; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x161; ActorInfo->Sounds[16] = 0x15f; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x352;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x355;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x115:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x162; ActorInfo->Sounds[2] = 0x162; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x357; ActorInfo->Sounds[5] = 0x357; ActorInfo->Sounds[6] = 0x357; ActorInfo->Sounds[7] = 0x357;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x358; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x164; ActorInfo->Sounds[16] = 0x163; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x356;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x359;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x11f:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x165; ActorInfo->Sounds[2] = 0x165; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x35b; ActorInfo->Sounds[5] = 0x35b; ActorInfo->Sounds[6] = 0x35b; ActorInfo->Sounds[7] = 0x35b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x35c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x167; ActorInfo->Sounds[16] = 0x166; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x35a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x35d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x126:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x168; ActorInfo->Sounds[2] = 0x168; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x35f; ActorInfo->Sounds[5] = 0x35f; ActorInfo->Sounds[6] = 0x35f; ActorInfo->Sounds[7] = 0x35f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x360; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x16a; ActorInfo->Sounds[16] = 0x169; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x35e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x361;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x108:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x16b; ActorInfo->Sounds[2] = 0x16b; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x363; ActorInfo->Sounds[5] = 0x363; ActorInfo->Sounds[6] = 0x363; ActorInfo->Sounds[7] = 0x363;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x364; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x16e; ActorInfo->Sounds[16] = 0x16c; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x362;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x365;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x11e:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x16f; ActorInfo->Sounds[2] = 0x16f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x367; ActorInfo->Sounds[5] = 0x367; ActorInfo->Sounds[6] = 0x367; ActorInfo->Sounds[7] = 0x367;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x368; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x171; ActorInfo->Sounds[16] = 0x170; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x366;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x369;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x13c:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x172; ActorInfo->Sounds[2] = 0x172; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x36b; ActorInfo->Sounds[5] = 0x36b; ActorInfo->Sounds[6] = 0x36b; ActorInfo->Sounds[7] = 0x36b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x36c; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x174; ActorInfo->Sounds[16] = 0x173; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x36a;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x36d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x131:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x175; ActorInfo->Sounds[2] = 0x175; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x36f; ActorInfo->Sounds[5] = 0x36f; ActorInfo->Sounds[6] = 0x36f; ActorInfo->Sounds[7] = 0x36f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x370; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x177; ActorInfo->Sounds[16] = 0x176; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x36e;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x12f:
            ActorInfo->Sounds[0] = 0x179;
            ActorInfo->Sounds[1] = 0x17a; ActorInfo->Sounds[2] = 0x17a; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x372; ActorInfo->Sounds[5] = 0x372; ActorInfo->Sounds[6] = 0x372; ActorInfo->Sounds[7] = 0x372;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x373; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x17b; ActorInfo->Sounds[16] = 0x178; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x371;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0; ActorInfo->Sounds[14] = 0;
            break;
        case 0x10e:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x17c; ActorInfo->Sounds[2] = 0x17c; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x375; ActorInfo->Sounds[5] = 0x375; ActorInfo->Sounds[6] = 0x375; ActorInfo->Sounds[7] = 0x375;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x376; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x17e; ActorInfo->Sounds[16] = 0x17d; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x374;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x377;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x13d:
            ActorInfo->Sounds[0] = 0x181;
            ActorInfo->Sounds[1] = 0x17f; ActorInfo->Sounds[2] = 0x17f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x379; ActorInfo->Sounds[5] = 0x379; ActorInfo->Sounds[6] = 0x379; ActorInfo->Sounds[7] = 0x379;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x37a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x182; ActorInfo->Sounds[16] = 0x180; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x378;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x37b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x120:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x183; ActorInfo->Sounds[2] = 0x183; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x37d; ActorInfo->Sounds[5] = 0x37d; ActorInfo->Sounds[6] = 0x37d; ActorInfo->Sounds[7] = 0x37d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x37e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x185; ActorInfo->Sounds[16] = 0x184; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x37c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x37f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x12a:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x186; ActorInfo->Sounds[2] = 0x186; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x381; ActorInfo->Sounds[5] = 0x381; ActorInfo->Sounds[6] = 0x381; ActorInfo->Sounds[7] = 0x381;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x382; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x188; ActorInfo->Sounds[16] = 0x187; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x380;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x383;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x11b:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x189; ActorInfo->Sounds[2] = 0x189; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x385; ActorInfo->Sounds[5] = 0x385; ActorInfo->Sounds[6] = 0x385; ActorInfo->Sounds[7] = 0x385;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x386; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x18b; ActorInfo->Sounds[16] = 0x18a; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x384;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x387;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x138:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x18c; ActorInfo->Sounds[2] = 0x18c; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x389; ActorInfo->Sounds[5] = 0x389; ActorInfo->Sounds[6] = 0x389; ActorInfo->Sounds[7] = 0x389;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x38a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x18e; ActorInfo->Sounds[16] = 0x18d; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x388;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x38b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xfa:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x18f; ActorInfo->Sounds[2] = 0x18f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x38d; ActorInfo->Sounds[5] = 0x38d; ActorInfo->Sounds[6] = 0x38d; ActorInfo->Sounds[7] = 0x38d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x38e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x38c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x38f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x134:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x190; ActorInfo->Sounds[2] = 0x190; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x391; ActorInfo->Sounds[5] = 0x391; ActorInfo->Sounds[6] = 0x391; ActorInfo->Sounds[7] = 0x391;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x392; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x192; ActorInfo->Sounds[16] = 0x191; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x390;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x393;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x105:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x193; ActorInfo->Sounds[2] = 0x193; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x395; ActorInfo->Sounds[5] = 0x395; ActorInfo->Sounds[6] = 0x395; ActorInfo->Sounds[7] = 0x395;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x396; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x195; ActorInfo->Sounds[16] = 0x194; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x394;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x397;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x136:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x196; ActorInfo->Sounds[2] = 0x196; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x399; ActorInfo->Sounds[5] = 0x399; ActorInfo->Sounds[6] = 0x399; ActorInfo->Sounds[7] = 0x399;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x39a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x198; ActorInfo->Sounds[16] = 0x197; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x398;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x39b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x146: case 0x147:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x199; ActorInfo->Sounds[2] = 0x199; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x39d; ActorInfo->Sounds[5] = 0x39d; ActorInfo->Sounds[6] = 0x39d; ActorInfo->Sounds[7] = 0x39d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x39e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x19b; ActorInfo->Sounds[16] = 0x19a; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x39c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x39f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xfe:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x19c; ActorInfo->Sounds[2] = 0x19c; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3a1; ActorInfo->Sounds[5] = 0x3a1; ActorInfo->Sounds[6] = 0x3a1; ActorInfo->Sounds[7] = 0x3a1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3a2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x19e; ActorInfo->Sounds[16] = 0x19d; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3a0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3a3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xf7:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x19f; ActorInfo->Sounds[2] = 0x19f; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3a5; ActorInfo->Sounds[5] = 0x3a5; ActorInfo->Sounds[6] = 0x3a5; ActorInfo->Sounds[7] = 0x3a5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3a6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1a1; ActorInfo->Sounds[16] = 0x1a0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3a4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3a7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x133:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1a2; ActorInfo->Sounds[2] = 0x1a2; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3a9; ActorInfo->Sounds[5] = 0x3a9; ActorInfo->Sounds[6] = 0x3a9; ActorInfo->Sounds[7] = 0x3a9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3aa; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1a4; ActorInfo->Sounds[16] = 0x1a3; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3a8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3ab;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x132:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1a5; ActorInfo->Sounds[2] = 0x1a5; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3ad; ActorInfo->Sounds[5] = 0x3ad; ActorInfo->Sounds[6] = 0x3ad; ActorInfo->Sounds[7] = 0x3ad;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3ae; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1a7; ActorInfo->Sounds[16] = 0x1a6; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3ac;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3af;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x137:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1a8; ActorInfo->Sounds[2] = 0x1a8; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3b1; ActorInfo->Sounds[5] = 0x3b1; ActorInfo->Sounds[6] = 0x3b1; ActorInfo->Sounds[7] = 0x3b1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3b2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1aa; ActorInfo->Sounds[16] = 0x1a9; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3b0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3b3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x110:
            ActorInfo->Sounds[0] = 0x1ad;
            ActorInfo->Sounds[1] = 0x1ab; ActorInfo->Sounds[2] = 0x1ab; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3b5; ActorInfo->Sounds[5] = 0x3b5; ActorInfo->Sounds[6] = 0x3b5; ActorInfo->Sounds[7] = 0x3b5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3b6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1ae; ActorInfo->Sounds[16] = 0x1ac; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3b4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3b7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x135:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1af; ActorInfo->Sounds[2] = 0x1af; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3b9; ActorInfo->Sounds[5] = 0x3b9; ActorInfo->Sounds[6] = 0x3b9; ActorInfo->Sounds[7] = 0x3b9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3ba; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1b1; ActorInfo->Sounds[16] = 0x1b0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3b8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3bb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x122:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1b2; ActorInfo->Sounds[2] = 0x1b2; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3bd; ActorInfo->Sounds[5] = 0x3bd; ActorInfo->Sounds[6] = 0x3bd; ActorInfo->Sounds[7] = 0x3bd;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3be; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1b4; ActorInfo->Sounds[16] = 0x1b3; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3bc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3bf;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x100:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1b5; ActorInfo->Sounds[2] = 0x1b5; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3c1; ActorInfo->Sounds[5] = 0x3c1; ActorInfo->Sounds[6] = 0x3c1; ActorInfo->Sounds[7] = 0x3c1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3c2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1b7; ActorInfo->Sounds[16] = 0x1b6; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3c0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3c3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x107:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1b8; ActorInfo->Sounds[2] = 0x1b8; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3c5; ActorInfo->Sounds[5] = 0x3c5; ActorInfo->Sounds[6] = 0x3c5; ActorInfo->Sounds[7] = 0x3c5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3c6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1ba; ActorInfo->Sounds[16] = 0x1b9; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3c4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3c7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x130:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1bb; ActorInfo->Sounds[2] = 0x1bc; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3cd; ActorInfo->Sounds[5] = 0x3cd; ActorInfo->Sounds[6] = 0x3cd; ActorInfo->Sounds[7] = 0x3cd;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3ce; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1be; ActorInfo->Sounds[16] = 0x1bd; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3cc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3cf;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xf4:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1bf; ActorInfo->Sounds[2] = 0x1bf; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3d1; ActorInfo->Sounds[5] = 0x3d1; ActorInfo->Sounds[6] = 0x3d1; ActorInfo->Sounds[7] = 0x3d1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3d2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1c1; ActorInfo->Sounds[16] = 0x1c0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3d0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3d3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x101:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1c2; ActorInfo->Sounds[2] = 0x1c2; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3d5; ActorInfo->Sounds[5] = 0x3d5; ActorInfo->Sounds[6] = 0x3d5; ActorInfo->Sounds[7] = 0x3d5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3d6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3d4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3d7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x11d:
            if (Texture == 1) {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x1c6; ActorInfo->Sounds[2] = 0x1c6; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x3dd; ActorInfo->Sounds[5] = 0x3dd; ActorInfo->Sounds[6] = 0x3dd; ActorInfo->Sounds[7] = 0x3dd;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x3de; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[15] = 0x1c8; ActorInfo->Sounds[16] = 0x1c7; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x3dc;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0x3df;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            } else {
                ActorInfo->Sounds[0] = 0;
                ActorInfo->Sounds[1] = 0x1c3; ActorInfo->Sounds[2] = 0x1c3; ActorInfo->Sounds[3] = 0;
                ActorInfo->Sounds[4] = 0x3d9; ActorInfo->Sounds[5] = 0x3d9; ActorInfo->Sounds[6] = 0x3d9; ActorInfo->Sounds[7] = 0x3d9;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
                ActorInfo->Sounds[11] = 0x3da; ActorInfo->Sounds[10] = 0;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[15] = 0x1c5; ActorInfo->Sounds[16] = 0x1c4; ActorInfo->Sounds[17] = 0;
                ActorInfo->Sounds[12] = 0x3d8;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
                ActorInfo->Sounds[13] = 0;
                ActorInfo->Sounds[14] = 0x3db;
                g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            }
            break;
        case 0x144:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1c9; ActorInfo->Sounds[2] = 0x1c9; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3e1; ActorInfo->Sounds[5] = 0x3e1; ActorInfo->Sounds[6] = 0x3e1; ActorInfo->Sounds[7] = 0x3e1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3e2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1cb; ActorInfo->Sounds[16] = 0x1ca; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3e0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3e3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x129:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1cc; ActorInfo->Sounds[2] = 0x1cc; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3e5; ActorInfo->Sounds[5] = 0x3e5; ActorInfo->Sounds[6] = 0x3e5; ActorInfo->Sounds[7] = 0x3e5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3e6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1ce; ActorInfo->Sounds[16] = 0x1cd; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3e4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3e7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x13e:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1cf; ActorInfo->Sounds[2] = 0x1cf; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3e9; ActorInfo->Sounds[5] = 0x3e9; ActorInfo->Sounds[6] = 0x3e9; ActorInfo->Sounds[7] = 0x3e9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3ea; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1d1; ActorInfo->Sounds[16] = 0x1d0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3e8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3eb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x121:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1d2; ActorInfo->Sounds[2] = 0x1d2; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3ed; ActorInfo->Sounds[5] = 0x3ed; ActorInfo->Sounds[6] = 0x3ed; ActorInfo->Sounds[7] = 0x3ed;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3ee; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1d4; ActorInfo->Sounds[16] = 0x1d3; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3ec;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3ef;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x102:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1d5; ActorInfo->Sounds[2] = 0x1d5; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3f1; ActorInfo->Sounds[5] = 0x3f1; ActorInfo->Sounds[6] = 0x3f1; ActorInfo->Sounds[7] = 0x3f1;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3f2; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1d7; ActorInfo->Sounds[16] = 0x1d6; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3f0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3f3;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x10f:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1d8; ActorInfo->Sounds[2] = 0x1d8; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3f5; ActorInfo->Sounds[5] = 0x3f5; ActorInfo->Sounds[6] = 0x3f5; ActorInfo->Sounds[7] = 0x3f5;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3f6; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1da; ActorInfo->Sounds[16] = 0x1d9; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3f4;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3f7;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x13f: case 0x141:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1db; ActorInfo->Sounds[2] = 0x1db; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3f9; ActorInfo->Sounds[5] = 0x3f9; ActorInfo->Sounds[6] = 0x3f9; ActorInfo->Sounds[7] = 0x3f9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3fa; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1dd; ActorInfo->Sounds[16] = 0x1dc; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3f8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3fb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xf5:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1de; ActorInfo->Sounds[2] = 0x1de; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3fd; ActorInfo->Sounds[5] = 0x3fd; ActorInfo->Sounds[6] = 0x3fd; ActorInfo->Sounds[7] = 0x3fd;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3fe; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1e0; ActorInfo->Sounds[16] = 0x1df; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3fc;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3ff;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0xf6:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0; ActorInfo->Sounds[2] = 0; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x3c9; ActorInfo->Sounds[5] = 0x3c9; ActorInfo->Sounds[6] = 0x3c9; ActorInfo->Sounds[7] = 0x3c9;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x3ca; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0; ActorInfo->Sounds[16] = 0; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x3c8;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x3cb;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x13a:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1e1; ActorInfo->Sounds[2] = 0x1e1; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x401; ActorInfo->Sounds[5] = 0x401; ActorInfo->Sounds[6] = 0x401; ActorInfo->Sounds[7] = 0x401;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x402; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1e3; ActorInfo->Sounds[16] = 0x1e2; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x400;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x403;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x139:
            ActorInfo->Sounds[0] = 0x1e6;
            ActorInfo->Sounds[1] = 0x1e4; ActorInfo->Sounds[2] = 0x1e4; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x405; ActorInfo->Sounds[5] = 0x405; ActorInfo->Sounds[6] = 0x405; ActorInfo->Sounds[7] = 0x405;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x406; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1e7; ActorInfo->Sounds[16] = 0x1e5; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x404;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x407;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x12b:
            ActorInfo->Sounds[0] = 0x1ea;
            ActorInfo->Sounds[1] = 0x1e8; ActorInfo->Sounds[2] = 0x1e8; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x409; ActorInfo->Sounds[5] = 0x409; ActorInfo->Sounds[6] = 0x409; ActorInfo->Sounds[7] = 0x409;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x40a; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1eb; ActorInfo->Sounds[16] = 0x1e9; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x408;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x40b;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        case 0x127:
            ActorInfo->Sounds[0] = 0;
            ActorInfo->Sounds[1] = 0x1ec; ActorInfo->Sounds[2] = 0x1ec; ActorInfo->Sounds[3] = 0;
            ActorInfo->Sounds[4] = 0x40d; ActorInfo->Sounds[5] = 0x40d; ActorInfo->Sounds[6] = 0x40d; ActorInfo->Sounds[7] = 0x40d;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[4]], ActorInfo->Sounds[4], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[8] = 0; ActorInfo->Sounds[9] = 0;
            ActorInfo->Sounds[11] = 0x40e; ActorInfo->Sounds[10] = 0;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[11]], ActorInfo->Sounds[11], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[15] = 0x1ee; ActorInfo->Sounds[16] = 0x1ed; ActorInfo->Sounds[17] = 0;
            ActorInfo->Sounds[12] = 0x40c;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[12]], ActorInfo->Sounds[12], 1); // 0x0061B190; 0x004d5103
            ActorInfo->Sounds[13] = 0;
            ActorInfo->Sounds[14] = 0x40f;
            g_pEqSoundManager->WaveLoad(g_WaveNames[ActorInfo->Sounds[14]], ActorInfo->Sounds[14], 1); // 0x0061B190; 0x004d5103
            break;
        }

    // 0x51f044 -- universal common exit (all paths funnel here)
L_common:
    {
        EQPMInfo* e = ActorInfo;
        if (e->Sounds[0] > 0) g_pEqSoundManager->WaveLoad((char*)(g_0x0061c1d0[e->Sounds[0]]), e->Sounds[0] + 0xbb8, 1); // 0x004d5103
        e = ActorInfo; if (e->Sounds[1] > 0) g_pEqSoundManager->WaveLoad((char*)(g_0x0061c1d0[e->Sounds[1]]), e->Sounds[1] + 0xbb8, 1); // 0x004d5103
        e = ActorInfo; if (e->Sounds[2] > 0) g_pEqSoundManager->WaveLoad((char*)(g_0x0061c1d0[e->Sounds[2]]), e->Sounds[2] + 0xbb8, 1); // 0x004d5103
        e = ActorInfo; if (e->Sounds[16] > 0) g_pEqSoundManager->WaveLoad((char*)(g_0x0061c1d0[e->Sounds[16]]), e->Sounds[16] + 0xbb8, 1); // 0x004d5103
        e = ActorInfo; if (e->Sounds[15] > 0) g_pEqSoundManager->WaveLoad((char*)(g_0x0061c1d0[e->Sounds[15]]), e->Sounds[15] + 0xbb8, 1); // 0x004d5103
        SetCurrentLoopSound(ActorInfo->Sounds[0]); // 0x0051f668
        ActorInfo->Unknown258 = 0;
    }
}
#pragma optimize("y", on)
