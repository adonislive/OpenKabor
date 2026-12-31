#include "EQ_Spell.h"
#include <stdio.h>  // fclose, fopen, fwrite (the real C runtime header)

// 0x004d796b WriteSpellEffects
// Mac (__Z17WriteSpellEffectsv) and PPC (WriteSpellEffects__Fv) name it; ours was saveSpellEffectsToFile. It writes the 256
// spell-effect records to spells.eff. Caller: loadSpellEffectsFromFile 0x004d77a6, when spells.eff is missing.
// Fix: reverse branch layout — success path first, error at end

extern "C" SpellEffectRecord g_0x0063dec8[];

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

int __cdecl WriteSpellEffects()   // 0x004d796b
{
    int file = ((int)fopen("spells.eff", "wb"));  // 0x005c7486; 0x00608e94; 0x005fd16c
    if (file != 0) {
        int count = 0x100;
        if (((int)fwrite(g_0x0063dec8, sizeof(SpellEffectRecord), (size_t)(count), (FILE *)(file))) != count) {  // 0x005c7499
            fdebug("Error writing spell effect table\n");   // 0x00564b10; 0x00608ec4
        }
        fclose((FILE *)(file));  // 0x005c72c1
        return 1;
    }
    fdebug("Error opening spells.eff to write\n");   // 0x00564b10; 0x00608ea0
    return 0;
}
