// 0x0054eab9 SoundManager_GetListenerEnvironment (PPC, MMOBUGS SoundManager::GetListenerEnvironment; our earlier name
// GetSoundEnvironment): the SoundManager's Environment
#include "SoundManager.h"
EnvironmentType __fastcall SoundManager_GetListenerEnvironment(void* pThis)   // 0x0054eab9; on purpose a fastcall free function on the SoundManager: its caller EqSoundManager::GetListenerEnvironment 0x004d60e5 calls it so (?SoundManager_GetListenerEnvironment@@YI?AW4EnvironmentType@@PAX@Z)
{
    return (EnvironmentType)((SoundManager*)pThis)->Environment;
}
