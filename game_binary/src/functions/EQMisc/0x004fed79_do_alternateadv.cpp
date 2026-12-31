#include "EQPlayer.h"
#include "Packets.h"   // the message records this file sends
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "EQ_PC.h"
#include <stdlib.h>  // _itoa, atoi (the real C runtime header)
#include <string.h>  // strcpy, _strnicmp (the real C runtime header)
#include <stdio.h>  // sprintf (the real C runtime header)
#include "AltAdvEntry.h"
#include "AltAdvManager.h"
// 0x004fed79 do_alternateadv
// Mac __Z15do_alternateadvP8EQPlayerPc, PPC do_alternateadv__FP8EQPlayerPc; the old label was EQ::_alternateadv (no class
// EQ in our code), the /alternateadv command handler.

#include "CEverQuest.h"
extern "C" int  g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)
extern "C" int  g_0x00806154;   // itoa scratch buffer

extern "C" int   __cdecl UTF8_strnicmp(const char*, const char*, int);  // 0x00555db4; UTF8_strnicmp
extern "C" void  __cdecl send_message(void*, int, char*, int, int);    // 0x0054e51a; send_message/OpCode


#include "StringTable.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8





class EQPlayer;   // Mac / PPC parameter type of do_alternateadv
// 0x004fed79
void do_alternateadv(EQPlayer* unused_param, char* command_string)
{
    int zero = 0;
    char formatted_output_buffer[512];
    char first_word_buffer[64];
    char message_buffer[256];   // message 0x4214: a 256-byte text command ("on <percent>", "off", "buy <ability>"); the Server reads it as text (Handle_OP_AAAction), so it has no record
    char ability_id_buffer[64];

    if ((g_pCharInfo->Expansions & 4) == 0) return;
    if (*command_string == 0) return;

    if (UTF8_strnicmp(command_string, g_pStringTable->getString(STR_ON, (bool*)(zero)), 2) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_pCharInfo->AlternateAdvancementShareOfExpPercent = 1;
        strcpy(message_buffer, command_string);  // 0x005c63c0
        send_message(&g_world, OP_AAAction, message_buffer, 0x100, 1);   // 0x0054e51a
        return;
    }
    else if (UTF8_strnicmp(command_string, g_pStringTable->getString(STR_OFF, (bool*)(zero)), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        g_pCharInfo->AlternateAdvancementShareOfExpPercent = 0;
        strcpy(message_buffer, command_string);  // 0x005c63c0
        send_message(&g_world, OP_AAAction, message_buffer, 0x100, 1);   // 0x0054e51a
        return;
    }
    else if (UTF8_strnicmp(command_string, g_pStringTable->getString(STR_LIST_ALTERNATEADV, (bool*)(zero)), 4) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        for (int i = 0; i < 0xe3; i++) {
            int sid;
            if (g_pAltAdvManager->Abilities[(short)i]->Enabled != 0 &&
                g_pAltAdvManager->AbilitiesByClass(g_pCharInfo->Class, i) != 0) { // 0x004b8231
                sid = g_pAltAdvManager->Abilities[(short)i]->LabelId;
                build_token_string_PARAM((char*)(formatted_output_buffer), (int)(STR_ABILITY), (char*)(g_pStringTable->getString(sid, (bool*)(zero))), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00550efe */;   // 0x007f9490
                g_pEverQuest->dsp_chat(formatted_output_buffer); // 0x005380fd
                sid = g_pAltAdvManager->Abilities[(short)i]->DescriptionId;
                build_token_string_PARAM((char*)(formatted_output_buffer), (int)(STR_DESCRIPTION), (char*)(g_pStringTable->getString(sid, (bool*)(zero))), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x00550efe */;   // 0x007f9490
                g_pEverQuest->dsp_chat(formatted_output_buffer); // 0x005380fd
                build_token_string_PARAM((char*)(formatted_output_buffer), (int)(STR_COST_PER_LEVEL), (char*)(_itoa(g_pAltAdvManager->Abilities[(short)i]->CostPerRank, (char*)(&g_0x00806154), 10)), 0, 0, 0, 0, 0, 0, 0, 0) /* 0x005d65ab */;
                g_pEverQuest->dsp_chat(formatted_output_buffer); // 0x005380fd
            }
        }
        return;
    }
    else if (UTF8_strnicmp(command_string, g_pStringTable->getString(STR_BUY, (bool*)(zero)), 3) == 0) { // 0x00555db4; 0x007f9490; 0x00550efe
        char* parse_position = g_pEverQuest->GrabFirstWord(command_string, first_word_buffer); // 0x00545aae
        char* buffer = g_pEverQuest->GrabFirstWord(parse_position, ability_id_buffer); // 0x00545aae
        if (g_pAltAdvManager->CanTrainAbility(g_pCharInfo, atoi(ability_id_buffer)) != 0) {  // 0x005c67f6; 0x004b812a
            sprintf(buffer, "%s %s", first_word_buffer, ability_id_buffer);  // 0x005c5f6c; 0x005fc4c4
            strcpy(message_buffer, buffer);  // 0x005c63c0
            send_message(&g_world, OP_AAAction, message_buffer, 0x100, 1);   // 0x0054e51a
            return;
        }
        g_pEverQuest->dsp_chat(g_pStringTable->getString(STR_UNABLE_TO_TRAIN_IN_ABILITY_COMMAND, (bool*)(zero)), 0xd, 1); // 0x007f9490; 0x00550efe ; 0x00537f99
        return;
    }
    else if (_strnicmp(command_string, g_pStringTable->getString(STR_ACT, (bool*)(zero)), 3) == 0) {  // 0x007f9490; 0x005d6660; 0x00550efe
        sprintf(message_buffer, "%s %d", command_string,  // 0x005c5f6c; 0x0060da4c
            g_pTarget != 0 ? g_pTarget->SpawnId : zero);
        send_message(&g_world, OP_AAAction, message_buffer, 0x100, 1);   // 0x0054e51a
        return;
    }

    strcpy(message_buffer, command_string);  // 0x005c63c0
    send_message(&g_world, OP_AAAction, message_buffer, 0x100, 1);   // 0x0054e51a
}
