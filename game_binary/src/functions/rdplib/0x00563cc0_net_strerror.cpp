
// 0x00563cc0 net_strerror

#include <stdio.h>  // sprintf (the real C runtime header)
#include "rdplib.h"   // rdplib declarations (real names, one header)
extern "C" char strings_U[];   // the error-name text (rdplib_data.cpp); it starts with the "%u" format; 0x00627608
#pragma optimize("t", on)
// 0x00563cc0
char* __cdecl net_strerror(unsigned int errorCode)
{
    int result = (int)net_error_string;
    // label: each known code's name is a string inside strings_U (0x00627608)'s text (0x00627608..0x006278e7), which rdplib_data.cpp
    // keeps as one array, so the cases return those strings' addresses
    switch (errorCode) {
    case 0x2714: result = (int)(strings_U + 724); break;   // 0x006278dc
    case 0x2719: result = (int)(strings_U + 712); break;   // 0x006278d0
    case 0x271d: result = (int)(strings_U + 700); break;   // 0x006278c4
    case 0x271e: result = (int)(strings_U + 688); break;   // 0x006278b8
    case 0x2726: result = (int)(strings_U + 676); break;   // 0x006278ac
    case 0x2728: result = (int)(strings_U + 664); break;   // 0x006278a0
    case 0x2733: result = (int)(strings_U + 648); break;   // 0x00627890
    case 0x2734: result = (int)(strings_U + 632); break;   // 0x00627880
    case 0x2735: result = (int)(strings_U + 620); break;   // 0x00627874
    case 0x2737: result = (int)(strings_U + 604); break;   // 0x00627864
    case 0x2738: result = (int)(strings_U + 592); break;   // 0x00627858
    case 0x2739: result = (int)(strings_U + 576); break;   // 0x00627848
    case 0x273a: result = (int)(strings_U + 560); break;   // 0x00627838
    case 0x273b: result = (int)(strings_U + 540); break;   // 0x00627824
    case 0x273c: result = (int)(strings_U + 520); break;   // 0x00627810
    case 0x273d: result = (int)(strings_U + 504); break;   // 0x00627800
    case 0x273e: result = (int)(strings_U + 488); break;   // 0x006277f0
    case 0x273f: result = (int)(strings_U + 472); break;   // 0x006277e0
    case 0x2740: result = (int)(strings_U + 456); break;   // 0x006277d0
    case 0x2741: result = (int)(strings_U + 436); break;   // 0x006277bc
    case 0x2742: result = (int)(strings_U + 424); break;   // 0x006277b0
    case 0x2743: result = (int)(strings_U + 408); break;   // 0x006277a0
    case 0x2744: result = (int)(strings_U + 392); break;   // 0x00627790
    case 0x2745: result = (int)(strings_U + 376); break;   // 0x00627780
    case 0x2746: result = (int)(strings_U + 360); break;   // 0x00627770
    case 0x2748: result = (int)(strings_U + 348); break;   // 0x00627764
    case 0x2749: result = (int)(strings_U + 336); break;   // 0x00627758
    case 0x274a: result = (int)(strings_U + 320); break;   // 0x00627748
    case 0x274b: result = (int)(strings_U + 304); break;   // 0x00627738
    case 0x274c: result = (int)(strings_U + 288); break;   // 0x00627728
    case 0x274d: result = (int)(strings_U + 272); break;   // 0x00627718
    case 0x274e: result = (int)(strings_U + 260); break;   // 0x0062770c
    case 0x274f: result = (int)(strings_U + 244); break;   // 0x006276fc
    case 0x2750: result = (int)(strings_U + 228); break;   // 0x006276ec
    case 0x2751: result = (int)(strings_U + 212); break;   // 0x006276dc
    case 0x2752: result = (int)(strings_U + 196); break;   // 0x006276cc
    case 0x2753: result = (int)(strings_U + 184); break;   // 0x006276c0
    case 0x2754: result = (int)(strings_U + 172); break;   // 0x006276b4
    case 0x2755: result = (int)(strings_U + 160); break;   // 0x006276a8
    case 0x2756: result = (int)(strings_U + 148); break;   // 0x0062769c
    case 0x2757: result = (int)(strings_U + 136); break;   // 0x00627690
    case 0x276b: result = (int)(strings_U + 120); break;   // 0x00627680
    case 0x276c: result = (int)(strings_U + 100); break;   // 0x0062766c
    case 0x276d: result = (int)(strings_U + 80); break;   // 0x00627658
    case 0x2775: result = (int)(strings_U + 68); break;   // 0x0062764c
    case 0x2af9: result = (int)(strings_U + 48); break;   // 0x00627638
    case 0x2afa: result = (int)(strings_U + 32); break;   // 0x00627628
    case 0x2afb: result = (int)(strings_U + 16); break;   // 0x00627618
    case 0x2afc: result = (int)(strings_U + 4); break;   // 0x0062760c
    default:
        sprintf((char*)net_error_string, (const char*)strings_U, errorCode);  // 0x005c5f6c; 0x00627608
        break;
    }
    return (char*)result;
}
