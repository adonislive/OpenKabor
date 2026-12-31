#include <string.h>  // strlen (the real C runtime header)
#include "EQMisc.h"
void __cdecl ConvertNameToLocal(char* nameString);   // definer's C++ declaration; 0x00537b23


#include "CEverQuest.h"
// 0x00537e4b CEverQuest::stripName
char* CEverQuest::stripName(char* playerName)   // 0x00537e4b
{
    char tmp[2];
    int destIdx = 0;
    int len = strlen(playerName);  // 0x005c69d0
    int i;
    for (i = 0; (short)i < (short)len; i++) {
        char c = playerName[(short)i];
        if (c == '\'') break;
        tmp[0] = c;
        tmp[1] = 0;
        if (!is_number((char*)(tmp))) {
            if (playerName[(short)i] != '#') {
                if (playerName[(short)i] == '_')
                    NameBuffers[NameBufferIndex][(short)destIdx] = ' ';
                else
                    NameBuffers[NameBufferIndex][(short)destIdx] = playerName[(short)i];
                destIdx++;
            }
        }
    }
    NameBuffers[NameBufferIndex][(short)destIdx] = 0;
    int cur = NameBufferIndex;
    if (++NameBufferIndex >= 64)
        NameBufferIndex = 0;
    ConvertNameToLocal(NameBuffers[cur]);   // 0x00537b23
    return (char*)NameBuffers[cur];
}
