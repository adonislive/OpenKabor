
// 0x00433f34 CSoulmarkWnd_Inquire
#include <string.h>  // strlen (the real C runtime header)

#include "CEverQuest.h"


#include "StringTable.h"



#include "CSoulmarkWnd.h"
void CSoulmarkWnd::Inquire(char* input)   // 0x00433f34
{
    char buffer[0x40];
    char* remainder = (char*)g_pEverQuest->GrabFirstWord(input, buffer); // 0x00545aae
    int zero = 0;
    buffer[0x3F] = 0;
    if (buffer[0] != 0 && remainder[0] != 0) {
        if (((int(*)(char*))strlen)(remainder) > 0x1F)  // 0x005c69d0; cast kept on purpose (measured): without it the code differs
            remainder[0x1F] = 0;
        Activate(buffer, remainder); // 0x004336ab
    } else {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_IS_INQUIRE_TARGET_NAME_TARGET, (bool*)(zero)), 0xF, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    }
}
