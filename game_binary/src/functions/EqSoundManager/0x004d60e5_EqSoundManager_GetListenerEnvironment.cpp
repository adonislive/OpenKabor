#include "CSkillsSelectWnd.h"

// 0x004d60e5 EqSoundManager_GetListenerEnvironment
// MMOBUGS (EQClasses.cpp:4624) and PPC (GetListenerEnvironment__14EqSoundManagerFv) name it; Mac has none. Ours was
// SetListenerEnvironment_ (a trailing _). A getter: it returns the sound manager's environment (SoundManager_GetListenerEnvironment 0x0054eab9).
// Caller: CDisplay::RealRender_World 0x004aaa1b.
#include "EqSoundManager.h"
EnvironmentType __fastcall SoundManager_GetListenerEnvironment(void* pThis);   // the definer's declaration (?SoundManager_GetListenerEnvironment@@YI?AW4EnvironmentType@@PAX@Z, 0x0054eab9; 0x004d60e5)
EnvironmentType EqSoundManager::GetListenerEnvironment()   // 0x004d60e5
{
    if (Disabled) return (EnvironmentType)0;
    return SoundManager_GetListenerEnvironment(SoundMgr);   // 0x0054eab9 (the definer's fastcall free function, the object in ECX as before)
}
