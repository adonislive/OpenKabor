#include <time.h>  // ctime, time (the real C runtime header)
#include "StringTable.h"   // the constants this file now names
#include <string.h>  // strncpy (the real C runtime header)
extern int g_0x00807dd8; // best guess: g_nTimeClientStarted
extern int g_0x008090a4; // best guess: g_iAlarmTime_ptr
// 0x004f4e19 display_played

extern "C" char g_0x0080640c;

void __cdecl GetTimeString(char* outputBuffer, unsigned int days, unsigned int hours, unsigned int minutes, unsigned int seconds);   // definer's C++ declaration; 0x004f4be1
void __cdecl formatTimeFromSeconds(char* outputBuffer, long totalSeconds);   // definer's C++ declaration; 0x004f4dcc

#include "CEverQuest.h"
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8

void __cdecl display_played(char* characterName, unsigned int characterBirthdate, unsigned long totalPlaytimeMinutes)   // 0x004f4e19
{
    int zero = 0;
    char timeBuffer[512];
    char messageBuffer[512];

    strncpy(timeBuffer, ctime((const time_t *)(&characterBirthdate)), 0x18);  // 0x005c788d; 0x005c6f90
    timeBuffer[0x18] = (char)zero;

    build_token_string_PARAM((char*)((int)messageBuffer), (int)(STR_S_BIRTHDATE), (char*)((int)characterName), (char*)((int)timeBuffer), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd

    unsigned int rem = totalPlaytimeMinutes % 0x5a0;
    GetTimeString(timeBuffer, totalPlaytimeMinutes / 0x5a0, rem / 0x3c, rem % 0x3c, zero);   // 0x004f4be1

    build_token_string_PARAM((char*)((int)messageBuffer), (int)(STR_TOTAL_TIME_PLAYING), (char*)((int)characterName), (char*)((int)timeBuffer), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd

    int now = time(0);  // 0x005c664d
    formatTimeFromSeconds(timeBuffer, now - g_0x00807dd8);   // 0x004f4dcc

    build_token_string_PARAM((char*)((int)messageBuffer), (int)(STR_THIS_SESSION), (char*)((int)timeBuffer), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
    g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd

    if (g_0x0080640c != (char)zero) {
        int now2 = time(0);  // 0x005c664d
        formatTimeFromSeconds(timeBuffer, g_AlarmTime - now2);   // 0x004f4dcc; 0x008090a4

        build_token_string_PARAM((char*)((int)messageBuffer), (int)(STR_TIME_UNTIL_ALARM), (char*)((int)timeBuffer), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero), (char*)(zero));
        g_pEverQuest->dsp_chat(messageBuffer); // 0x005380fd
    }
}
