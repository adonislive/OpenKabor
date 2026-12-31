extern char g_0x0063b334; // best guess: null_00h_0063b334
extern int g_0x0063b338; // best guess: null_00000000h_0063b338

// 0x00452ff7 EQ_LoadingS_SetProgressBar
#include <stdlib.h>  // rand (the real C runtime header)
#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_LoadingS.h"
extern char strings_EqploadBmp[];   // 0x005ffee4 (the block; uses below at offsets into it)
void EQ_LoadingS::SetProgressBar(int param1, const char* param2)   // 0x00452ff7 (const char*: Mac, PPC, MMOBUGS's list; was int)
{
    Progress = param1;
    int r = rand() % 20;  // 0x005c71c0
    char isSpecial = (r == 1);
    int curTime = EqGetTime();
    if(Progress > 100) Progress = 100;
    if(!param2) {
        ProgressText[0] = 0;
    } else {
        if(g_0x0063b334 && (unsigned int)(g_0x0063b338 + 3000) > (unsigned int)curTime) goto do_draw;
        if(isSpecial) {
            union { int (EQ_LoadingS::*m)(); int (__cdecl* f)(); } u;   // 0x004530b2: the member, called as before (no ECX set)
            u.m = &EQ_LoadingS::SetProgressBar2_;
            int tip = u.f();
            sprintf(ProgressText, strings_EqploadBmp + 12, tip);  // 0x005c5f6c; 0x005ffef0
            g_0x0063b338 = curTime;
            g_0x0063b334 = 1;
        } else {
            sprintf(ProgressText, strings_EqploadBmp + 12, param2);  // 0x005c5f6c; 0x005ffef0
            g_0x0063b334 = 0;
        }
    }
do_draw:
    draw();
}
