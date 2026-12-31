#include <stdlib.h>  // _itoa (the real C runtime header)
#include "StringTable.h"   // the constants this file now names
#include "EQMisc.h"   // build_token_string_PARAM 0x004ef2d8
extern "C" int g_0x00806154;  // numbuffer

extern "C" {
}

void __cdecl GetTimeString(char* outputBuffer, unsigned int days, unsigned int hours, unsigned int minutes, unsigned int seconds)   // 0x004f4be1
{
    char* numberString;
    char* tokenParam1;
    char daysBuffer[64];
    char hoursBuffer[64];
    char minutesBuffer[64];
    char secondsBuffer[64];
    char* comps[4];
    unsigned int count;
    void* numbuf = &g_0x00806154;

    if (outputBuffer != 0) {
        if (days == 1) {
            build_token_string_PARAM((char*)(daysBuffer), (int)(STR_DAY), (char*)(_itoa(1, (char*)(numbuf), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        } else {
            build_token_string_PARAM((char*)(daysBuffer), (int)(STR_DAYS), (char*)(_itoa(days, (char*)(numbuf), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        }

        if (hours == 1) {
            build_token_string_PARAM((char*)(hoursBuffer), (int)(STR_HOUR), (char*)(_itoa(1, (char*)(numbuf), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        } else {
            build_token_string_PARAM((char*)(hoursBuffer), (int)(STR_HOURS), (char*)(_itoa(hours, (char*)(numbuf), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        }

        if (minutes == 1) {
            build_token_string_PARAM((char*)(minutesBuffer), (int)(STR_MINUTE), (char*)(_itoa(1, (char*)(numbuf), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        } else {
            build_token_string_PARAM((char*)(minutesBuffer), (int)(STR_MINUTES), (char*)(_itoa(minutes, (char*)(numbuf), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        }

        if (seconds == 1) {
            build_token_string_PARAM((char*)(secondsBuffer), (int)(STR_SECOND), (char*)(_itoa(1, (char*)(numbuf), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        } else {
            build_token_string_PARAM((char*)(secondsBuffer), (int)(STR_SECONDS), (char*)(_itoa(seconds, (char*)(numbuf), 10)), 0, 0, 0, 0, 0, 0, 0, 0);  // 0x005d65ab
        }

        count = 0;
        comps[3] = 0;
        comps[2] = 0;
        comps[1] = 0;
        comps[0] = 0;
        if (seconds > 0) {
            comps[0] = secondsBuffer;
            count = 1;
        }
        if (minutes > 0) {
            comps[count] = minutesBuffer;
            count = count + 1;
        }
        if (hours > 0) {
            comps[count] = hoursBuffer;
            count = count + 1;
        }
        if (days > 0) {
            comps[count] = daysBuffer;
            count = count + 1;
        }
        if (count == 4) {
            build_token_string_PARAM(outputBuffer, (int)(STR_X_X_X_AND_X), (char*)(comps[3]), (char*)(comps[2]), (char*)(comps[1]), (char*)(comps[0]), 0, 0, 0, 0, 0);
        } else if (count == 3) {
            build_token_string_PARAM(outputBuffer, (int)(STR_X_X_AND_X), (char*)(comps[2]), (char*)(comps[1]), (char*)(comps[0]), 0, 0, 0, 0, 0, 0);
        } else if (count == 2) {
            build_token_string_PARAM(outputBuffer, (int)(STR_X_AND_X), (char*)(comps[1]), (char*)(comps[0]), 0, 0, 0, 0, 0, 0, 0);
        } else if (count == 1) {
            build_token_string_PARAM(outputBuffer, (int)(STR_PARAM_1_ONLY), (char*)(comps[0]), 0, 0, 0, 0, 0, 0, 0, 0);
        } else {
            build_token_string_PARAM(outputBuffer, (int)(STR_PARAM_1_ONLY), (char*)(secondsBuffer), 0, 0, 0, 0, 0, 0, 0, 0);
        }
    }
    return;
}
