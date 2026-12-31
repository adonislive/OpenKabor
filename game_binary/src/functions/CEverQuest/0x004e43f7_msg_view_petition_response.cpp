
// 0x004e43f7 msg_view_petition_response
// PPC names it, msg_view_petition_response(char*), the same argument; ours was msg_petition_text. Message 0x4263: two
// strings of petition text.
extern "C" unsigned int __cdecl strlen(const char*);   // real library name; 0x005c69d0
extern "C" void __cdecl orderedStringExpansion(char*, const char*, char**, int, int);   // 0x004f7ea2


#include "StringTable.h"

#include "CEverQuest.h"

extern "C" void __cdecl msg_view_petition_response(char* petitionText) {   // 0x004e43f7
    char formattedMessage[2048];
    char* text = petitionText;
    petitionText = text + strlen(text) + 1; // eq_strlen
    orderedStringExpansion(formattedMessage,   // 0x004f7ea2
        g_pStringTable->getString(STR_YOUR_PETITION_TEXT_IS, 0), // 0x007f9490; 0x00550efe
        &petitionText, -1, 0);
    g_pEverQuest->dsp_chat(formattedMessage, 0x111, 1); // 0x00537f99
}
