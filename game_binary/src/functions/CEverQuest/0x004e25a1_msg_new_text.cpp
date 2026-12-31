#include "EQPlayer.h"
#include "Packets.h"   // ChannelMessage_Struct, message 0x4107 in and out; snooptext, 0x4133 out
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"   // the real class
#include <string.h>  // strcpy, strlen, strcat, strncmp, _stricmp (the real C runtime header)
extern "C" int g_0x00799770; // languageId global; C, decided for this address
extern char g_0x00799b8c; // g_characterDataComplete
// 0x004e25a1 msg_new_text - monster, __cdecl, char* arg, chkstk frame 0x19d8
// Reconstruction from assembly + decompile.

extern "C" char g_0x00798634[]; // g_lastTargetName
extern "C" int  g_0x00798bf4[10];   // g_ChatFilters (EQMisc.h)
extern "C" char g_0x007952fc[];   // g_world (rdplib.h; its globals block says why the type stays); &World

int __cdecl find_utf8_character_start(char* p);   // definer's C++ declaration; 0x00556047
extern "C" int   __cdecl UTF8_isdigit(int, int);                          // 0x00556124; UTF8_isdigit
extern "C" void  __cdecl send_message(void*, int, void*, int, int);       // 0x0054e51a; send_message
extern "C" EQPlayer* __cdecl GetPlayerFromName(const char*);                       // 0x005081db
extern "C" int   __cdecl UTF8_stricmp(const char*, const char*);          // 0x00555d15; UTF8_stricmp
extern "C" void  __cdecl SpeakBabel(char*, char*, unsigned char, unsigned char, int);     // 0x00505cfd; SpeakBabel
void __cdecl HearBabel(char* text, char* output, unsigned char skillLevel);   // definer's C++ declaration; 0x005063a9
void __cdecl AddNameToTellList(char* playerName);   // definer's C++ declaration; 0x004f847d

#include "CEverQuest.h"

#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
       // getString



extern "C" void __cdecl msg_new_text(ChannelMessage_Struct* msg)   // 0x004e25a1; message 0x4107
{
    int   chanType;
    EQPlayer* playerPtr;
    char* senderNamePtr;
    int   isGmMessage;
    char  languageDescription[64];
    char  formattedMessage[2112];
    struct { ChannelMessage_Struct msg; char room[0x7FE]; } pkt;   // the AFK reply, with room for its text (the 0x888 bytes the original holds); sender + 8.. is also scratch for the translation
    struct { snooptext msg; char room[0x800]; } sv;   // the 0x4133 copy with room for its text: the 0x8C4 bytes the original holds

    ChannelMessage_Struct* m = msg;
    isGmMessage = 0;

    if (_stricmp(m->sender, g_pCharInfo->Name) == 0) {  // 0x005ca3d0
        short st = m->chan_num;
        if (st != 7 && st != 0xe) return;
        int dp = find_utf8_character_start((char*)((int)(m->targetname + strlen(m->targetname) - 1)));  // 0x00556047; 0x005c69d0
        if (UTF8_isdigit(dp, 0) != 0) {   // 0x00556124
            build_token_string_PARAM((char*)(formattedMessage), (int)(STR_YOU_TOLD), (char*)(g_pEverQuest->stripName(m->targetname)), (char*)(g_pEverQuest->stripName(m->message)), 0, 0, 0, 0, 0, 0, 0) /* 0x00537e4b */ /* 0x00537e4b */;
        } else {
            build_token_string_PARAM((char*)(formattedMessage), (int)(STR_YOU_TOLD), (char*)(m->targetname), (char*)(m->message), 0, 0, 0, 0, 0, 0, 0);
        }
        g_pEverQuest->dsp_chat(formattedMessage, 0x134, 1); // 0x00537f99
        return;
    }

    if (g_0x00798634[0] != 0) {
        strcpy(sv.msg.snooper, g_0x00798634);  // 0x005c63c0
        strcpy(sv.msg.source, m->sender);  // 0x005c63c0
        strcpy(sv.msg.target, m->targetname);  // 0x005c63c0
        strcpy(sv.msg.text, m->message);  // 0x005c63c0
        sv.msg.type = m->chan_num;
        chanType = strlen(sv.msg.text) + 0xc7;  // 0x005c69d0
        if (_stricmp(m->sender, g_0x00798634) != 0 ||  // 0x005ca3d0
            _stricmp(m->targetname, g_0x00798634) != 0) {  // 0x005ca3d0
            send_message(g_world, OP_SnoopText, sv.msg.snooper, chanType, 1);   // 0x0054e51a
        }
    }

    {
        short ml = m->chan_num;
        if (ml < 6 && g_ChatFilters[ml] == 0) return;
        if (ml == 0xa || ml == 0xb) {
            if (g_pSelf != 0 && (char)g_pSelf->IsGameMaster == 0) return;
            if ((char)g_pSelf->IsGameMaster != 0 && g_0x00799b8c != 0) return;
        }
    }

    senderNamePtr = m->sender;
    playerPtr = GetPlayerFromName(m->sender);   // 0x005081db
    if (playerPtr != 0 && (char)(playerPtr)->IsGameMaster != 0) isGmMessage = 1;

    {
        short mt = m->chan_num;
        if (mt != 6 && mt != 0xe) {
            int i = 0;
            char* ig = g_IgnoreList[0];
            do {
                if (UTF8_stricmp(senderNamePtr, ig) != 0) {   // 0x00555d15
                    ig += 0x40;
                    i++;
                } else {
                    if (playerPtr == 0) return;
                    if ((char)(playerPtr)->IsGameMaster == 0) return;
                    isGmMessage = 1;
                    g_IgnoreList[i][0] = 0;
                    break;
                }
            } while ((int)ig < (int)g_IgnoreList[30]);
        }
    }

    chanType = 0x111;
    if (g_LocaleIndex == 0 && m->chan_num != 6 &&
        (char)g_pSelf->IsGameMaster == 0 && m->chan_num != 0xe &&
        isGmMessage == 0) {
        (g_pCharInfo->*(void (EQ_PC::*)(char, char))&EQ_PC::CheckSkillImprove)((char)m->language, (char)m->skill_in_language);   // 0x004d0c0e (re-typed: the caller's char arguments kept)
        SpeakBabel(m->message, (pkt.msg.sender + 8), (unsigned char)m->language, (unsigned char)m->skill_in_language, kDisableBadWordFilter);   // 0x00505cfd
        HearBabel((pkt.msg.sender + 8), m->message,   // 0x005063a9
                     g_pCharInfo->Languages[m->language]);
    }

    {
        short sv = m->language;
        if (sv != 0) {
            if (g_pCharInfo->Languages[sv] <= 0x18 &&
                m->chan_num != 0xe && isGmMessage == 0) {
                char* s = g_pStringTable->getString(STR_IN_AN_UNKNOWN_TONGUE, 0); // 0x007f9490; 0x00550efe
                strcpy(languageDescription, s);  // 0x005c63c0
            } else {
                build_token_string_PARAM((char*)(languageDescription), (int)(STR_IN_LANGUAGE), (char*)g_pEverQuest->GetLangDesc(sv), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x0052d997 */;
            }
        } else {
            languageDescription[0] = 0;
        }
    }

    switch (m->chan_num) {
    case 6:
        chanType = 0x10d;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_BROADCASTS_RECEIVED), senderNamePtr, (char*)(m->message), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 2:
        chanType = 0x102;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_TELLS_THE_GROUP), senderNamePtr, (char*)(languageDescription), (char*)(m->message), 0, 0, 0, 0, 0, 0);
        break;
    case 0xf:
        chanType = 0x147;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_TELLS_THE_RAID), senderNamePtr, (char*)(languageDescription), (char*)(m->message), 0, 0, 0, 0, 0, 0);
        break;
    case 8:
        chanType = 0x100;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_SAYS_RECEIVED), (char*)(g_pEverQuest->trimName(senderNamePtr)), (char*)(languageDescription), (char*)(m->message), 0, 0, 0, 0, 0, 0) /* 0x00537d39 */;
        break;
    case 0:
    case 0x11:
        chanType = 0x103;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_TELLS_THE_GUILD), senderNamePtr, (char*)(languageDescription), (char*)(m->message), 0, 0, 0, 0, 0, 0);
        break;
    case 7:
    case 0xe:
    {
        char* text = m->message;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_TELLS_YOU), senderNamePtr, (char*)(languageDescription), text, 0, 0, 0, 0, 0, 0);
        AddNameToTellList(senderNamePtr);   // 0x004f847d
        chanType = 0x101;
        if (g_pSelf->IsAwayFromKeyboard != 0) {
            if (strncmp(text,  // 0x005c87b0
                             g_pStringTable->getString(STR_SORRY_I_AM_A_F_K, 0), // 0x007f9490; 0x00550efe
                             strlen(g_pStringTable->getString(STR_SORRY_I_AM_A_F_K, 0))) != 0) {  // 0x007f9490; 0x005c69d0; 0x00550efe
                if (strncmp(text,  // 0x005c87b0
                                 g_pStringTable->getString(STR_AFK_MESSAGE, 0), // 0x007f9490; 0x00550efe
                                 strlen(g_pStringTable->getString(STR_AFK_MESSAGE, 0))) != 0) {  // 0x007f9490; 0x005c69d0; 0x00550efe
                    strcpy(pkt.msg.sender, g_pSelf->Name);  // 0x005c63c0
                    strcpy(pkt.msg.targetname, senderNamePtr);  // 0x005c63c0
                    if (g_AFKMessage[0] != 0) {
                        strcpy(pkt.msg.message,  // 0x005c63c0
                                     g_pStringTable->getString(STR_AFK_MESSAGE, 0)); // 0x007f9490; 0x00550efe
                        strcat(pkt.msg.message, g_AFKMessage);  // 0x005c63d0
                    } else {
                        strcpy(pkt.msg.message,  // 0x005c63c0
                                     g_pStringTable->getString(STR_SORRY_I_AM_A_F_K_AWAY, 0)); // 0x007f9490; 0x00550efe
                    }
                    pkt.msg.chan_num = 7;
                    pkt.msg.language = (short)g_pEverQuest->GetCurrentLanguage(); // 0x005389d3
                    pkt.msg.skill_in_language = (unsigned short)g_pCharInfo->Languages[pkt.msg.language];
                    if ((char)g_pSelf->IsGameMaster != 0) pkt.msg.skill_in_language = 100;
                    short slen = (short)strlen(pkt.msg.message);  // 0x005c69d0
                    send_message(g_world, OP_ChannelMessage, pkt.msg.targetname, (short)(slen + 0x8d), 1);   // 0x0054e51a
                }
            }
        }
        break;
    }
    case 3:
        chanType = 0x106;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_SHOUTS_RECEIVED), senderNamePtr, (char*)(languageDescription), (char*)(m->message), 0, 0, 0, 0, 0, 0);
        break;
    case 4:
        chanType = 0x105;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_AUCTIONS_RECEIVED), senderNamePtr, (char*)(languageDescription), (char*)(m->message), 0, 0, 0, 0, 0, 0);
        break;
    case 5:
        chanType = 0x104;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_SAYS_OUT_OF_CHARACTER), senderNamePtr, (char*)(m->message), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 0xa:
        chanType = 0xf;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_PETITIONS), senderNamePtr, (char*)(m->message), 0, 0, 0, 0, 0, 0, 0);
        break;
    case 0xb:
    case 0x12:
        chanType = 0xf;
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_GMSAYS_RECEIVED), senderNamePtr, (char*)(m->message), 0, 0, 0, 0, 0, 0, 0);
        break;
    default:
        build_token_string_PARAM((char*)(formattedMessage), (int)(STR_SAYS_RECEIVED), senderNamePtr, (char*)(languageDescription), (char*)(m->message), 0, 0, 0, 0, 0, 0);
        break;
    }

do_print:
    g_pEverQuest->dsp_chat(formattedMessage, chanType, 1); // 0x00537f99
}
