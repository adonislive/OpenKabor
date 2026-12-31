// 0x0044fb96 EQ_Guide_Edit
#include <string.h>  // strlen (the real C runtime header)

#include "StringTable.h"

#include "CEverQuest.h"
#include "EQ_Guide.h"
void EQ_Guide::Edit(char* text)   // 0x0044fb96 (char*: Mac, PPC; was const char*)
{
    if(!Active) return;
    if(Page != 4) return;
    if(!*text) {
        g_pEverQuest->dsp_chat((char*)((int)g_pStringTable->getString(STR_FORMAT_IS_EDIT_NEW_TEXT, 0)), 0x0F, 1);   // 0x007f9490; 0x00550efe ; 0x00537f99
    } else {
        int len = strlen(text);  // 0x005c69d0
        if(len > 0xFF) text[0xFF] = 0;
        char* dest = Entries[EntryIndex].text;
        strcpy(dest, text);  // 0x005c63c0
    }
}
