
// 0x0054ea8d SoundManager_SetMixAhead
extern "C" __declspec(dllimport) void __stdcall AIL_set_preference(int, int); // 0x005e33e0 AIL_set_preference
extern "C" __declspec(dllimport) void __stdcall AIL_serve(); // 0x005e33e4 AIL_serve

#include "SoundManager.h"
void SoundManager::SetMixAhead(int mixAhead)   // 0x0054ea8d
{
    if (mixAhead >= 4) {
        if (mixAhead > 0x60) {
            mixAhead = 0x60;
            goto done;
        }
        int* p = &mixAhead;
        if (*p >= 4) goto done;
    }
    mixAhead = 4;
done:
    AIL_set_preference(0x2a, mixAhead); // 0x005e33e0
    AIL_serve(); // 0x005e33e4
}
