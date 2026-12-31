#include "EQ_Spell.h"
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
#include "SpellManager.h"
#include <stdio.h>  // sprintf (the real C runtime header)
#include <string.h>  // strcpy (the real C runtime header)
extern "C" int g_0x00799770; // languageId; C, decided for this address
extern "C" char g_0x00798560;   // passed_solo (EQMisc.h)
// 0x0053c664 CEverQuest_DoLogin
// SEH __EH_prolog from new SpellManager(throwing ctor); this=ESI; zero=EBX

int WorldAuthenticate(struct HWND__* hwnd, struct HINSTANCE__* showErrorDialogs);   // definer's C++ declaration; 0x0054c9ac
int __cdecl GetPlayerName(char* name);   // definer's C++ declaration; 0x0054cddf
void __cdecl net_shutdown(struct connection_t* conn);   // definer's C++ declaration; 0x0054d0d8
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

extern "C" int g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays); World connection



#include "CEverQuest.h"
#include "CDisplay.h"
#include "EQMisc.h"   // g_Locales
extern "C" char g_0x00795274[];   // 0x00795274, its own symbol
extern "C" __declspec(dllimport) void __stdcall ShowWindow(int, int);   // 0x005e3278 ShowWindow
extern "C" __declspec(dllimport) void __stdcall UpdateWindow(int);   // 0x005e327c UpdateWindow
extern "C" char strings_ERRORCouldnTOpenDestFile[];   // 0x0060c7b8 (the block; uses below at offsets into it)
extern "C" char strings_InitWorldDone[];   // 0x00612e1c
// Mac, PPC and MMOBUGS (EQClasses.h:1692) take (HWND__*, HINSTANCE__*); kept int: struct HINSTANCE__ declared in CEverQuest.h
// renames MainThread's (0x005589d1) and EventThread's (0x00558d39) $T scope tables, which link_facts/scope_tables.txt pins.
int CEverQuest::DoLogin(int hwnd, int unk2)   // 0x0053c664
{
    int zero = 0;
    char nameBuffer[128];
    int result;

    passed_solo = (char)zero;
    int World = WorldAuthenticate((HWND__*)hwnd, (HINSTANCE__*)unk2);   // 0x0054c9ac
    g_world = World;
    if (World != zero) {
        int playerResult = GetPlayerName(nameBuffer);   // 0x0054cddf
        strcpy(g_0x00795274, nameBuffer);  // 0x005c63c0; 0x00795274
        if (playerResult != zero) goto common;
        net_shutdown((connection_t*)(g_world));   // 0x0054d0d8
        g_world = zero;
        goto ret_neg1;
    }
    if (AbortRequested == 1) goto ret_neg1;
    if (AbortRequested == 2) {
        AbortRequested = 1;
        result = -2;
        goto done;
    }
    goto common;
common:
    if (g_pSpellManager == (SpellManager*)zero) {
        char spellFile[256] = {0};
        sprintf(spellFile, strings_ERRORCouldnTOpenDestFile + 164, g_Locales[g_LocaleIndex]);  // 0x005c5f6c; 0x0060c85c
        g_pSpellManager = new SpellManager(spellFile);
    }
    ShowWindow(hwnd, 5);   // 0x005e3278
    UpdateWindow(hwnd);   // 0x005e327c
    g_pDisplay->InitDDraw(); // 0x004a5171
    fdebug(strings_InitWorldDone + 44);   // 0x00564b10; 0x00612e48
    InitOverlays();
    fdebug(strings_InitWorldDone + 20);   // 0x00564b10; 0x00612e30
    g_pDisplay->InitWorld(); // 0x004a44f4
    fdebug(strings_InitWorldDone);   // 0x00564b10; 0x00612e1c
ret_neg1:
    result = -1;
done:
    return result;
}
