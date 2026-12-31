#include "EQPlayer.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern int g_0x00799738; // SHIFTisPressed
// 0x00558708 VCmdNotifySink::CommandRecognize (our earlier name handleKeyCommand; the exe's own "... is NULL in CommandRecognize")  __stdcall, RET 0x24 (9 params), EBX=zero cache, ESI=keyCode

extern "C" int  g_0x008063dc;   // ppv
extern "C" char g_0x0079856c;   // InChatMode (byte)

extern "C" inline int __cdecl EQTRACE(...) { return 0; }   // 0x00402314 EQTRACE -- own pick-any copy
int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration; 0x0054050c

#include "CEverQuest.h"

// data close-out: VCmdNotifySink::CommandRecognize, slot 3 of vtable 0x005e8fb8 (VCmdNotifySink.h;
// the name is the binary's own: "... is NULL in CommandRecognize") -- was the free g_0x00558708(int p1, ...), named by no
// other file; p1 (unused) was `this`.
#include "VCmdNotifySink.h"
extern "C" char strings_FailedToLockVDctSBuffer[];   // 0x0062523c (the block; uses below at offsets into it)
int __stdcall VCmdNotifySink::CommandRecognize(unsigned int keyCode, int p3, int p4, int p5, int p6, int p7, int p8, int p9)   // 0x00558708
{
    char commandBuffer[256];
    int zero = 0;

    EQTRACE(strings_FailedToLockVDctSBuffer + 384, keyCode, p9);   // 0x00402314; 0x006253bc
    if (g_0x008063dc == zero) {
        EQTRACE(strings_FailedToLockVDctSBuffer + 336);   // 0x00402314; 0x0062538c
        return 0;
    }
    if (g_pEverQuest == (CEverQuest*)zero) {
        EQTRACE(strings_FailedToLockVDctSBuffer + 288);   // 0x00402314; 0x0062535c
        return 0;
    }

    switch (keyCode) {
    case 0xc9:
        sprintf(commandBuffer, strings_FailedToLockVDctSBuffer + 276, p9);  // 0x005c5f6c; 0x00625350
        g_pEverQuest->InterpretCmd(g_pSelf, commandBuffer); // 0x0054572f
        return 0;
    case 0x20c:
        if (g_0x0079856c == zero)
            return 0;
        strcpy(g_pEverQuest->InputBuffer, strings_FailedToLockVDctSBuffer + 280);  // 0x005c63c0; 0x00625354
        g_0x0079856c = (char)zero;
        g_pEverQuest->UpdateChatIndex(0xf4240); // 0x00536bae
        return 0;
    case 0x20d:
        if (g_0x0079856c == zero)
            return 0;
        strcpy(g_pEverQuest->InputBuffer, strings_FailedToLockVDctSBuffer + 264);  // 0x005c63c0; 0x00625344
        g_0x0079856c = (char)zero;
        g_pEverQuest->UpdateChatIndex(0xf4240); // 0x00536bae
        return 0;
    case 0x20e:
        if (g_0x0079856c == zero)
            return 0;
        strcpy(g_pEverQuest->InputBuffer, strings_FailedToLockVDctSBuffer + 244);  // 0x005c63c0; 0x00625330
        g_0x0079856c = (char)zero;
        g_pEverQuest->UpdateChatIndex(0xf4240); // 0x00536bae
        return 0;
    case 0x20f:
        if (g_0x0079856c == zero)
            return 0;
        strcpy(g_pEverQuest->InputBuffer, strings_FailedToLockVDctSBuffer + 252);  // 0x005c63c0; 0x00625338
        g_0x0079856c = (char)zero;
        g_pEverQuest->UpdateChatIndex(0xf4240); // 0x00536bae
        return 0;
    case 0x213:
    case 0x214:
    case 0x215:
    case 0x216:
    case 0x217:
    case 0x218:
        {
            int one = 1;
            keyCode -= 0x1f4;
            if (g_0x00799738 != one) {
                g_0x00799738 = one;
                ExecuteCmd(keyCode, 1, zero);   // 0x0054050c
                g_0x00799738 = zero;
                return 0;
            }
            ExecuteCmd(keyCode, one, zero);   // 0x0054050c
        }
        return 0;
    case 0x20b:
        g_pTarget = (EQPlayer*)(int)g_pSelf;
        ExecuteCmd(0x16, 1, zero);   // 0x0054050c
        return 0;
    default:
        ExecuteCmd(keyCode, 1, zero);   // 0x0054050c
        return 0;
    }
}
