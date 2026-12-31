
// 0x004d505a EqSoundManager_LoadGlobalWaves
#include "EqSoundManager.h"
extern "C" char* g_0x0061b1bc[];   // 0x0061b1bc
void EqSoundManager::LoadGlobalWaves()   // 0x004d505a
{
    if(Disabled) return;
    LoadListOfWaveFiles(g_0x0061b1bc, 0x20); // 0x004d50c5; 0x0061b1bc
    LoadListOfWaveFiles((char**)((char*)g_0x0061b1bc + 44), 0x2a); // 0x004d50c5; 0x0061b1e8
    LoadListOfWaveFiles((char**)((char*)g_0x0061b1bc + 88), 0x34); // 0x004d50c5; 0x0061b214
    LoadListOfWaveFiles((char**)((char*)g_0x0061b1bc + 132), 0x3e); // 0x004d50c5; 0x0061b240
    LoadListOfWaveFiles((char**)((char*)g_0x0061b1bc + 176), 0x48); // 0x004d50c5; 0x0061b26c
    LoadListOfWaveFiles((char**)((char*)g_0x0061b1bc + 220), 0x52); // 0x004d50c5; 0x0061b298
    LoadListOfWaveFiles((char**)((char*)g_0x0061b1bc + 352), 0x5c); // 0x004d50c5; 0x0061b31c
}
