#include "CDisplay.h"
// 0x004eecad loadSpriteTrack [test 181]


#include "EQGfx_Dx8.h"   // t3dGetTrackNumFrames

struct SpriteTrack {
    char data[0x1220];
    char field_1220;
    char field_1221;
    char pad[2];
};
struct EQAnimation : SpriteTrack {   // the definer's class (??0EQAnimation@@QAE@XZ, 0x004db366)
    EQAnimation();   // 0x004db366
};

struct SpriteMgr {
    char pad_00[0x30];
    int* sprite_array[1];
    int loadSpriteTrack(int key1, int key2, short trackSlot, short index, unsigned char rowMult, int compareVal);
};

#pragma optimize("y", off)
// 0x004eecad
int SpriteMgr::loadSpriteTrack(int key1, int key2, short trackSlot, short index, unsigned char rowMult, int compareVal)
{
    int (__cdecl *fnDict)(int, const char*) = _imp__t3dGetPointerFromDictionary;  // 0x007f9a24
    int trackPointer = fnDict(g_pDisplay->World, (const char*)key1);
    int* slot;

    if (trackPointer != 0) {
        slot = (int*)&this->sprite_array[index];
        if (*slot == 0) {
            *slot = (int)(new EQAnimation);   // 0x004db366
        }
    } else {
        int* dictPtr = &g_pDisplay->World;
        trackPointer = fnDict(*dictPtr, (const char*)key2);
        if (trackPointer == 0) goto done;
        slot = (int*)&this->sprite_array[index];
        if (*slot == 0) {
            *slot = (int)(new EQAnimation);   // 0x004db366
        }
    }

    if (*slot != 0) {
        int slotIdx = (int)rowMult * 0x91 + trackSlot;
        *(int*)(*slot + slotIdx * 4) = trackPointer;

        if (*(unsigned char*)(*slot + 0x1220) < 1 || compareVal == trackSlot) {
            if (t3dGetTrackNumFrames(trackPointer) > 1) {   // 0x007f9a48
                *(char*)(*slot + 0x1220) = (char)trackSlot;
            }
        }
    }

done:
    if (trackPointer != 0)
        return 1;
    return 0;
}
#pragma optimize("y", on)
