#include "EqSoundManager.h"
extern "C" char* g_0x0061b1bc;   // g_WaveNames (EqSoundManager.h): the wave-name table's first entry
// 0x00522072 EQSwitch_LoadSwitchSounds (Mac, PPC, MMOBUGS EQClasses.h:5810; our earlier name LoadDoorSoundEffects)
// Member function, ECX=this, 1 stack param (doorTypeId; -1: this switch's SwitchType), RET 4



#include "EQSwitch.h"
void EQSwitch::LoadSwitchSounds(int doorTypeId)   // 0x00522072
{
    if (doorTypeId == -1)
        doorTypeId = SwitchType;

    switch (doorTypeId) {
    case 1:
    case 6:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb0], 0xb0, 1); // 0x0061B450; 0x004d5103; DoorMt_O
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xaf], 0xaf, 1); // 0x0061B44C; 0x004d5103; DoorMt_C
        return;
    case 0x23:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xbd], 0xbd, 1); // 0x0061B484; 0x004d5103; TrapDoor
        return;
    case 0x1e:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xad], 0xad, 1); // 0x0061B444; 0x004d5103; Dbrdg_Lp
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xae], 0xae, 1); // 0x0061B448; 0x004d5103; DbrdgStp
        return;
    case 0x28:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb4], 0xb4, 1); // 0x0061B460; 0x004d5103; Lever
        return;
    case 0x3b:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb9], 0xbd, 1); // 0x0061B474; 0x004d5103; ElevLoop
        return;
    case 0x3e:
    case 0x43:
    case 0x48:
    case 0x4d:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb8], 0xb8, 1); // 0x0061B470; 0x004d5103; SlDorStO
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb7], 0xb7, 1); // 0x0061B46C; 0x004d5103; SlDorStC
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb6], 0xb6, 1); // 0x0061B468; 0x004d5103; PortcStp
        return;
    case 0x3c:
    case 0x3d:
    case 0x41:
    case 0x42:
    case 0x46:
    case 0x47:
    case 0x4b:
    case 0x4c:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb5], 0xb5, 1); // 0x0061B464; 0x004d5103; PortC_Lp
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb6], 0xb6, 1); // 0x0061B468; 0x004d5103; PortcStp
        return;
    case 0xa:
    case 0xb:
    case 0xc:
    case 0xf:
    case 0x10:
    case 0x11:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x19:
    case 0x1a:
    case 0x1b:
    case 0x4e:
    case 0x4f:
    case 0x50:
    case 0x51:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb8], 0xb8, 1); // 0x0061B470; 0x004d5103; SlDorStO
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb7], 0xb7, 1); // 0x0061B46C; 0x004d5103; SlDorStC
        return;
    case 0x7d:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xbc], 0xbc, 1); // 0x0061B480; 0x004d5103; SpearUp
        return;
    case 0x78:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xbb], 0xbb, 1); // 0x0061B47C; 0x004d5103; SpearDn
        return;
    case 0x6e:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xac], 0xac, 1); // 0x0061B440; 0x004d5103; DartShot
        return;
    case 2:
    case 7:
    case 8:
    case 0x8c:
    case 0x91:
    case 0x92:
    case 0x96:
    case 0x97:
    case 0x98:
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb3], 0xb3, 1); // 0x0061B45C; 0x004d5103; DoorSt_O
        g_pEqSoundManager->WaveLoad(g_WaveNames[0xb2], 0xb2, 1); // 0x0061B458; 0x004d5103; DoorSt_C
        return;
    default:
        return;
    }
}
