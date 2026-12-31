#include "EQPlayer.h"

#include <string.h>  // strcpy, strlen, strcat, strstr, _strlwr (the real C runtime header)
#include <ctype.h>  // isspace (the real C runtime header)

int __cdecl find_utf8_character_start(char* p);   // definer's C++ declaration; 0x00556047
int __cdecl UTF8_isalpha(char* str, int* charSize);   // definer's C++ declaration; 0x005560ff
extern "C" int __cdecl UTF8_isdigit(char*, int*);   // 0x00556124


#include "StringTable.h"

#include "CEverQuest.h"

class EQPlayer;   // Mac / PPC parameter type of do_emote
// 0x004f64ce
void do_emote(EQPlayer* unused, char* emote_text)
{
    char buf[512];

    int text_length = strlen(emote_text);  // 0x005c69d0
    if (text_length > 0x1ff) text_length = 0;

    strcpy(buf, emote_text);  // 0x005c63c0
    _strlwr(buf);  // 0x005c9da4

    int char_index = 0;
    char* forbidden = g_pStringTable->getString(STR_SAYS, (bool*)(char_index)); // 0x007f9490; 0x00550efe
    if (strstr(buf, forbidden) != 0 && g_pSelf->IsGameMaster == 0) {  // 0x005c7100
        text_length = 0;
    }

    if (text_length > 0) {
        for (; char_index < text_length; char_index++) {
            if (char_index + 1 < text_length) {
                if (isspace((unsigned char)emote_text[char_index]) != 0 &&  // 0x005c85cc
                    isspace((unsigned char)emote_text[char_index + 1]) != 0) {  // 0x005c85cc
                    text_length = 0;
                    break;
                }
            }
        }
    }

    if (text_length < 1) {
        char* m1 = g_pStringTable->getString(STR_THAT_IS_NOT_A_VALID_EMOTE, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(m1); // 0x005380fd
        char* m2 = g_pStringTable->getString(STR_FORMAT_EMOTE_WHAT_YOU_WANT_TO, 0); // 0x007f9490; 0x00550efe
        g_pEverQuest->dsp_chat(m2); // 0x005380fd
    } else {
        char* u8 = (char*)find_utf8_character_start(&emote_text[text_length - 1]);   // 0x00556047
        int conv = UTF8_isalpha(u8, 0);   // 0x005560ff
        if (conv != 0 || UTF8_isdigit(u8, 0) != 0) {   // 0x00556124
            strcat(emote_text, ".");  // 0x005c63d0; 0x005fbb68 "."
        }
        emote_text[strlen(emote_text)] = '\0';  // 0x005c69d0
        strcpy(g_pEverQuest->InputBuffer, emote_text);  // 0x005c63c0
        g_pEverQuest->Emote(); // 0x00538428
    }
}
