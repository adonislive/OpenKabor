
// 0x004d50c5 EqSoundManager_LoadListOfWaveFiles
// MMOBUGS's list (EQClasses.cpp:4543, the same signature) names it; Mac's and PPC's strings have no name for it. Ours was
// WaveLoad, which is Mac's, PPC's and MMOBUGS's name for 0x004d5103. It loads a table of waves.
#include "EqSoundManager.h"
void EqSoundManager::LoadListOfWaveFiles(char** entries, int startIdx)   // 0x004d50c5
{
    if(Disabled) return;
    char c = **entries;
    if(c == '@') return;
    int idx = startIdx;
    while(c) {
        WaveLoad(*entries, idx, 0); // 0x004d5103
        c = *(char*)entries[1];
        entries++;
        idx++;
        if(c == '@') break;
    }
}
