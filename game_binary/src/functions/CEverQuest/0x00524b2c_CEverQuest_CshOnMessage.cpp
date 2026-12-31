#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy, strcat, strchr (the real C runtime header)
// 0x00524b2c CEverQuest::CshOnMessage


void __cdecl AddNameToTellList(char* playerName);   // definer's C++ declaration; 0x004f847d

#include "CEverQuest.h"

#pragma optimize("y", off)
// 0x00524b2c
void CEverQuest::CshOnMessage(char* rawMessage, char* unused, int messageType, char* senderName, bool isFromPlayer)   // vtable slot 1; 0x00524b2c
{
    char buf[0x1000];
    int msgChannel = 0x122;
    buf[0] = 0;

    switch (messageType) {
    case -4:
        if (this->BeingIgnored(senderName)) goto done; // 0x0053767e
        if (strchr(senderName, '.') == 0) {  // 0x005c7cf0
            buf[1] = 0;
            buf[0] = '.';
            strcat(buf, senderName);  // 0x005c63d0
            AddNameToTellList(buf);   // 0x004f847d
        } else {
            AddNameToTellList(senderName);   // 0x004f847d
        }
        sprintf(buf, "%s told you, '%s'", senderName, rawMessage);  // 0x005c5f6c; 0x00611f24
        break;

    case -3:
        if (isFromPlayer) {
            sprintf(buf, "You told %s, '%s'", unused, rawMessage);  // 0x005c5f6c; 0x00611f4c
        } else {
            sprintf(buf, "%s told %s, '%s'", senderName, unused, rawMessage);  // 0x005c5f6c; 0x00611f38
        }
        break;

    case -2:
        sprintf(buf, "%s tells #%s, '%s'", senderName, unused, rawMessage);  // 0x005c5f6c; 0x00611f60
        break;

    default:
        if (messageType == -1 || messageType < 0) goto strcpyLabel;
        msgChannel = messageType + 0x123;
        if (*senderName == 0) goto strcpyLabel;
        if (this->BeingIgnored(senderName)) goto done; // 0x0053767e
        if (isFromPlayer) {
            msgChannel = messageType + 0x13b;
            sprintf(buf, "You tell %s:%d, '%s'", unused, messageType + 1, rawMessage);  // 0x005c5f6c; 0x00611f8c
        } else {
            sprintf(buf, "%s tells %s:%d, '%s'", senderName, unused, messageType + 1, rawMessage);  // 0x005c5f6c; 0x00611f74
        }
        break;

    strcpyLabel:
        strcpy(buf, rawMessage);  // 0x005c63c0
        break;
    }

done:
    if (buf[0] != 0) {
        this->ChatServerNotificationFlush(); // 0x00524a34
        this->dsp_chat(buf, msgChannel, 1); // 0x00537f99
    }
}
#pragma optimize("", on)
