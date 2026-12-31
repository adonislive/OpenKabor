#include <string.h>  // _stricmp, strcat, strchr (the real C runtime header)
#include <stdio.h>  // fclose, fgets, fopen, fread, sprintf (the real C runtime header)
// 0x004d58aa EqSoundManager_LoadOldEmitters


void __cdecl Util_StripCharacter(char* buf, char character);   // definer's C++ declaration; 0x005561cc

#include "EqSoundManager.h"

#include "SoundEmitter.h"
#include "EmitterManager.h"
void EqSoundManager::LoadOldEmitters()   // 0x004d58aa
{
    char fileName[0x200];
    char line[0x100];
    char record[0x54];
    int  value;
    int  file;
    SoundEmitter* em;
    char b;

    if (Disabled != 0) return;
    char* pathBase = ZoneName;
    if (*pathBase == 0) return;

    sprintf(fileName, "%s_sndbnk.eff", pathBase);  // 0x005c5f6c; 0x00608c44
    file = ((int)fopen(fileName, "rt"));  // 0x005c7486; 0x00601fe0
    if (file != 0) {
    loop1_reset:
        value = 1;
    loop1_top:
        if ((*(char*)(file + 0xc) & 0x10) != 0) goto fclose1;
        line[0] = 0;
        fgets(line, 0x100, (FILE *)(file));  // 0x005c9649
        Util_StripCharacter(line, 0xd);   // 0x005561cc
        Util_StripCharacter(line, 0xa);   // 0x005561cc
        Util_StripCharacter(line, 0x20);   // 0x005561cc
        if (_stricmp(line, "EMIT") == 0) goto loop1_reset;  // 0x005ca3d0; 0x00608c3c
        if (_stricmp(line, "LOOP") == 0) {  // 0x005ca3d0; 0x00608c34
            value = 0xa2;
        } else if (line[0] != 0) {
            if (strchr(line, 0x2e) == 0)  // 0x005c7cf0
                strcat(line, ".wav");  // 0x005c63d0; 0x00608c2c
            WaveLoad(line, value, 1); // 0x004d5103
            value++;
        }
        goto loop1_top;
    fclose1:
        if ((*(char*)(file + 0xc) & 0x10) != 0)
            fclose((FILE *)(file));  // 0x005c72c1
        else
            fclose((FILE *)(file));  // 0x005c72c1
    }
phase2:
    sprintf(fileName, "%s_sounds.eff", pathBase);  // 0x005c5f6c; 0x00608c1c
    file = ((int)fopen(fileName, "rb"));  // 0x005c7486; 0x005fd168
    if (file == 0) return;
    while ((*(char*)(file + 0xc) & 0x10) == 0) {
        if (((int)fread(record, (size_t)(1), (size_t)(0x54), (FILE *)(file))) == 0x54) {  // 0x005c733e
            b = 0;
            if (record[0x38] == record[0x39]
                && *(int*)(record + 0x3c) == *(int*)(record + 0x40)
                && *(int*)(record + 0x20) == *(int*)(record + 0x24)
                && *(int*)(record + 0x30) == *(int*)(record + 0x34))
                b = 1;
            if (record[0x38] == 2)
                b = 1;

            em = CreateOldEmitter((unsigned char)record[0x38], // 0x004d5b50
                *(float*)(record + 0x10), *(float*)(record + 0x14), *(float*)(record + 0x18),
                *(int*)(record + 0x3c), *(int*)(record + 0x20), *(int*)(record + 0x28),
                *(float*)(record + 0x1c),
                *(int*)(record + 0x4c), *(int*)(record + 0x44), *(int*)(record + 0x30));
            if (em != 0) {
                em->RequiredTimeOfDay = (b == 0);   // 1 = day (the record's day and night values differ: two emitters)
                em->Enable(1); // 0x00550083
                int n = EmitterCount;
                Emitters[n] = em;
                ++EmitterCount;
                EmitterMgr->Add(em); // 0x005508dc
            }
            if (b == 0) {
                em = CreateOldEmitter((unsigned char)record[0x38], // 0x004d5b50
                    *(float*)(record + 0x10), *(float*)(record + 0x14), *(float*)(record + 0x18),
                    *(int*)(record + 0x40), *(int*)(record + 0x24), *(int*)(record + 0x28),
                    *(float*)(record + 0x1c),
                    *(int*)(record + 0x50), *(int*)(record + 0x48), *(int*)(record + 0x34));
                if (em != 0) {
                    em->RequiredTimeOfDay = 2;   // night
                    em->Enable(0); // 0x00550083
                    int n = EmitterCount;
                    Emitters[n] = em;
                    ++EmitterCount;
                    EmitterMgr->Add(em); // 0x005508dc
                }
            }
        }
    }
    fclose((FILE *)(file));  // 0x005c72c1
}
