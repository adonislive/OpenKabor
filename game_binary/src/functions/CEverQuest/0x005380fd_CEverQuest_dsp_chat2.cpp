// 0x005380fd CEverQuest::dsp_chat
// The one-argument overload: Mac __ZN10CEverQuest8dsp_chatEPKc, PPC dsp_chat__10CEverQuestFPCc, MMOBUGS CEverQuest__dsp_chat1.
// The old label and file name were print_chat_dsp_chat_2; the file's 2 marks the second overload.
#include "CEverQuest.h"
void CEverQuest::dsp_chat(const char* text)   // 0x005380fd
{ dsp_chat(text, 0x111, 1); }
