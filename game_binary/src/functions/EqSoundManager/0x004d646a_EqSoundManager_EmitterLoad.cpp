#include <stdio.h>  // fclose, fgets, fopen, sprintf (the real C runtime header)
#include <string.h>  // strlen (the real C runtime header)
// 0x004d646a EqSoundManager_EmitterLoad

#include "EqSoundManager.h"
#include "EqEmitterData.h"
// It returns bool, as MMOBUGS declares it (ours returned char).
bool EqSoundManager::EmitterLoad(char* name)   // 0x004d646a
{
    char buf[1024];
    char emtPath[256];
    if (!Disabled) {
        if (name == 0) {
            sprintf(emtPath, "%s.emt",ZoneName);  // 0x005c5f6c; 0x00608c0c
            name = emtPath;
        }
        EqEmitterData emitter;   // the row; its constructor 0x004d681f runs here
        int fp = ((int)fopen(name, (const char *)((int)"rt")));  // 0x005c7486; 0x00601fe0
        if (fp) {
            while (!(*(char*)(fp + 0xc) & 0x10)) {
                buf[0] = 0;
                fgets(buf, 0x400, (FILE *)(fp));  // 0x005c9649
                if ((unsigned int)strlen(buf) > 0xa) {  // 0x005c69d0
                    emitter.SetLoadString(buf); // 0x004d6884
                    EmitterAdd(&emitter); // 0x004d6526
                }
            }
            fclose((FILE *)(fp));  // 0x005c72c1
            return 1;
        }
    }
    return 0;
}
