#include <stdio.h>  // fclose, fgets, fopen (the real C runtime header)
#include <string.h>  // memset, strlen, strncpy (the real C runtime header)

// 0x004d631a EqSoundManager_OldMp3Init
// baseline reconstruction from assembly

extern "C" {


}
void __cdecl Util_StripCharacter(char* buf, char character);   // definer's C++ declaration; 0x005561cc
char* __cdecl UTF8_truncate(char* str, int maxLen);   // definer's C++ declaration; 0x0055601a

#include "EqSoundManager.h"
void EqSoundManager::OldMp3Init()   // 0x004d631a
{
    char lineBuf[256];
    if (!Disabled) {
        memset(Mp3Assets, 0, sizeof(Mp3Assets));  // 0x005c6810
        memset(Mp3Names, 0, sizeof(Mp3Names));  // 0x005c6810
        Mp3Count = 0;
        int file = ((int)fopen("mp3index.txt",(const char *)((int)"rt")));  // 0x005c7486; 0x00608c54; 0x00601fe0
        if (file) {
            while (!(*(char*)(file + 0xc) & 0x10)) {
                lineBuf[0] = 0;
                fgets(lineBuf, 0x100, (FILE *)(file));  // 0x005c9649
                Util_StripCharacter(lineBuf, 0xd);   // 0x005561cc
                Util_StripCharacter(lineBuf, 0xa);   // 0x005561cc
                Util_StripCharacter(lineBuf, 0x20);   // 0x005561cc
                if ((unsigned int)strlen(lineBuf) > 0) {  // 0x005c69d0
                    int idx = Mp3Count;
                    char* dest = Mp3Names[idx];
                    strncpy(dest, lineBuf, 0x20);  // 0x005c6f90
                    UTF8_truncate(dest, 0x1f);   // 0x0055601a
                    Mp3Count++;
                }
            }
            fclose((FILE *)(file));  // 0x005c72c1
        }
    }
}
