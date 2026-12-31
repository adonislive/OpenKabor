// 0x00502ff7 EQMissile::CleanUpMyEffects
// MMOBUGS's name (its EQMissile list, EQClasses.h:5524); Mac and PPC have no such EQMissile member. The old file name was
// EQMissile_CleanupMissileEffects.
#include "EQMissile.h"
class EQEffect; extern "C" EQEffect* g_0x007f94b4;   // g_pEffectList (EQEffect.h), kept by address on purpose: this file declares its own EQEffect (the definer's stand-in), which clashes with EQEffect.h (C2011, measured)
struct stub_eff { void DestroyEffect(); };   // 0x004dbc0f
struct EQEffect { public: ~EQEffect(); };   // definer's destructor (??1EQEffect@@QAE@XZ)
void EQMissile::CleanUpMyEffects() {
    int* eff = (int*)g_0x007f94b4;
    if(!eff) return;
    do {
        int* next = (int*)*(int*)((char*)eff + 0x54);
        if((int)this == *(int*)((char*)eff + 0x5C)) {
            if(DamageOrSpellId == 0x35B) {
                *(int*)((char*)eff + 0x5C) = 0;
            } else if(eff) {
                ((EQEffect*)(((stub_eff*)eff)))->EQEffect::~EQEffect(); // 0x004dbc0f
                ::operator delete((void*)eff);  // 0x005c63b3
            }
        }
        eff = next;
    } while(eff);
}
