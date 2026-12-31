
// 0x00433fa6 CSoulmarkWnd_Praise
// 0x0043404a CSoulmarkWnd_Warn
#include <string.h>  // strlen (the real C runtime header)

#include "CEverQuest.h"


#include "StringTable.h"



#include "CSoulmarkWnd.h"
void CSoulmarkWnd::Praise(char* input)   // 0x00433fa6
{
    char name[0x40];
    char type[0x20];
    char* remainder = g_pEverQuest->GrabFirstWord(input, name); // 0x00545aae
    int zero = 0;
    name[0x3F] = 0;
    char* desc = g_pEverQuest->GrabFirstWord(remainder, type); // 0x00545aae
    type[0x1F] = 0;
    if (name[0] != 0 && type[0] != 0 && desc[0] != 0) {
        if (((int(*)(char*))strlen)(desc) > 0xFF)  // 0x005c69d0; cast kept on purpose (measured): without it the code differs
            desc[0xFF] = 0;
        AddMark(1, name, type, desc); // 0x00433ea5
        Activate(name, type); // 0x004336ab
    } else {
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_FORMAT_IS_PRAISE_TARGET_NAME_TARGET, (bool*)(zero)), 0xF, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    }
}
