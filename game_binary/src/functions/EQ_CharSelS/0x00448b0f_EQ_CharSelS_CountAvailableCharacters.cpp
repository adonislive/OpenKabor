
// 0x00448b0f EQ_CharSelS_CountAvailableCharacters
#include <string.h>  // strcmp (the real C runtime header)
#include "CEverQuest.h"
#include "EQ_CharSelS.h"
short EQ_CharSelS::CountAvailableCharacters()   // 0x00448b0f
{
    short count = 0;
    int i = 0;
    int rem = 8;
    do {
        CEverQuest* ev = g_pEverQuest;
        if(strcmp(ev->CharNames[i], "<none>"))  // 0x005c6940; 0x005fc560
            count++;
        i++;
    } while(--rem);
    return count;
}
