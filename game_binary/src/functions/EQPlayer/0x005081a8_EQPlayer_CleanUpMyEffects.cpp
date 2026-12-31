class EQEffect; extern "C" EQEffect* g_0x007f94b4;   // g_pEffectList (EQEffect.h), kept by address on purpose: this file defines its own class EQEffect, which clashes with EQEffect.h (C2011, measured)

// 0x005081a8 EQPlayer_CleanUpMyEffects (PPC CleanUpMyEffects(), in this slot; MMOBUGS EQClasses.h:5670; EQMissile::CleanUpMyEffects 0x00502ff7 does the same for a missile; our earlier name DeleteOwnedEffects, in no source)
struct EQEffectNode_0x005081a8 {
    char pad1[0x54];
    EQEffectNode_0x005081a8 *next;
    int owner;
    void DestroyEffect();   // 0x004dbc0f
};
#include "EQPlayer.h"
struct EQEffect { public: ~EQEffect(); };   // definer's destructor (??1EQEffect@@QAE@XZ)
void EQPlayer::CleanUpMyEffects()   // 0x005081a8
{
    EQEffectNode_0x005081a8 *current = *(EQEffectNode_0x005081a8 **)&g_0x007f94b4;
    while (current) {
        EQEffectNode_0x005081a8 *next = current->next;
        if ((int)this == current->owner && current) {
            ((EQEffect*)(current))->EQEffect::~EQEffect(); // 0x004dbc0f
            ::operator delete(current);  // 0x005c63b3
        }
        current = next;
    }
}
