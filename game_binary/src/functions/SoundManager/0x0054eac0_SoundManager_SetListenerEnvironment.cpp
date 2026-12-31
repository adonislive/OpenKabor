// 0x0054eac0 SoundManager::SetListenerEnvironment
extern "C" __declspec(dllimport) void __stdcall AIL_set_3D_room_type(int, int); // 0x005e33dc AIL_set_3D_room_type
#include "SoundManager.h"
void SoundManager::SetListenerEnvironment(EnvironmentType newEnv)   // 0x0054eac0
{
    if (newEnv != Environment) {
        Environment = newEnv;
        if (Provider3D) {
            AIL_set_3D_room_type(Provider3D, newEnv); // 0x005e33dc
        }
    }
}
