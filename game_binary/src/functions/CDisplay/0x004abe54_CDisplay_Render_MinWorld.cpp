#include "EqSoundManager.h"
#include "CCharacterSelect.h"
extern int g_0x0063be64;
extern int g_0x0063beac; // best guess: renderTimerInitialized
extern int g_0x007986ac; // best guess: g_screenResolutionMode

// 0x004abe54 CDisplay_Render_MinWorld
// Zeal's hook (CDisplayRender_MinWorld, callbacks.cpp:307), MMOBUGS's list, Mac (__ZN8CDisplay15Render_MinWorldEv) and
// PPC (Render_MinWorld__8CDisplayFv) name it as our code does. The label was the address name CDisplay_g_0x004abe54.
#include "CDisplay.h"
#include "EQMisc.h"   // EqGetTime 0x004f35e0
#include "EQPlayer.h"
extern "C" unsigned char g_0x008092d8;
#include "EQSwitch.h"
#include "EQGfx_Dx8.h"   // t3dSetWorldTime, t3dRenderPartialScene
struct EffectData;
class EQPlayer;
void __cdecl process_physics(EQPlayer* ent, struct EQMissile* missile, EffectData* effectData);   // definer's C++ declaration; 0x0054d964
extern "C" int g_0x0063b920;

// 0x004abe54
void CDisplay::Render_MinWorld()
{
    if (!(*(char*)&g_0x0063beac & 1)) {
        *(char*)&g_0x0063beac |= 1;
        g_0x0063be64 = EqGetTime();
    }
    int shouldUpdate;
    if (g_bNewUI == 0 ||
        g_pCharacterSelect->Activated == 0 ||
        g_pCharacterSelect->Explore == 0) {
        shouldUpdate = 1;
    } else {
        shouldUpdate = 0;
        UpdatePlayerVisibility(g_pSelf);
    }
    int currentTime = EqGetTime();
    GameTimeMs = currentTime;
    t3dSetWorldTime(World, currentTime);   // 0x007f9bb0
    if (g_pSwitchList) {
        ProcessSwitches();   // 0x004a3237
    }
    EQPlayer* entity = g_pEntityList;
    while (entity) {
        ((void (__cdecl *)(int, int, int))process_physics)((int)entity, 0, 0);   // 0x0054d964; cast kept on purpose (measured): without it the argument types do not match the declaration (C2664)
        MovePlayer(entity);
        if (entity != g_pSelf || shouldUpdate) {
            DoClassRandomAnimation(entity);
        }
        entity = entity->Next;
    }
    int camData = Camera;
    g_pEqSoundManager->SetListenerLocation( // 0x004d618f
        *(float*)(camData + 8), *(float*)(camData + 0xc),
        *(float*)(camData + 0x10), *(float*)(camData + 0x14));
    g_pEqSoundManager->GiveTime(); // 0x004d54e4
    if (g_0x007986ac != -1) {
        OffsetRenderWindow();
    }
    t3dRenderPartialScene(World, RenderContext, Camera, &g_0x0063b920);   // 0x007f9aa8
    if (g_0x007986ac != -1) {
        ResetRenderWindow();   // 0x0049f5d8
    }
}
