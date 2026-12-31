#include "EQ_Main4.h"
#include "EQPlayer.h"
#include <stdlib.h>  // free (the real C runtime header)
#include <string.h>  // memset (the real C runtime header)
extern int g_0x0063be88; // best guess: pTargetSwitch_ptr_
extern int g_0x0063d6c0; // best guess: ViewActor
extern int g_0x007f94f0; // best guess: pCamActor_
#include "EQSoundEmitter.h"
// 0x004a91dc CDisplay_StopWorldDisplay
#include "CDisplay.h"
#include "EQMoneyList.h"



// list-head globals (each holds a pointer)
#include "EQBBoard.h"   // g_pBBoardList
extern "C" EQBBoard* g_0x007f94b0;
class EQEffect; extern "C" EQEffect* g_0x007f94b4;   // g_pEffectList (EQEffect.h), kept by address on purpose: this file declares its own EQEffect (the definer's stand-in), which clashes with EQEffect.h (C2011, measured)
extern "C" int g_0x007f94a8;
extern int g_0x007f949c;   // g_pEQItemList (EQItemList.h), kept by address on purpose: this file declares its own EQItemList (the definer's stand-in), which clashes with EQItemList.h (C2011, measured)
struct RadialFloraObject; extern "C" RadialFloraObject* g_0x0063d5c0;   // g_GrassObjects (EQMisc.h); the record is in EQGfx_Dx8.h
class EQObject; extern "C" EQObject* g_0x007f94ac;   // g_pObjectList (EQObject.h), kept by address on purpose: this file declares its own EQObject (the definer's stand-in), which clashes with EQObject.h (C2011, measured)

// END_INIT globals
extern "C" int g_0x007f94f4;

// function-pointer globals

// thiscall destructors
#include "EQMisc.h"   // do_snow 0x004faf6c, do_rain 0x004fabac

// virtual-dispatch object

// field_4 target object
struct f4stub {
    char pad[0x2d0];
    unsigned int f2d0;
};

#pragma pack(push, 1)

#pragma pack(pop)

#include "EQMissile.h"
struct EQObject { ~EQObject(); };   // 0x0050677b; definer's declaration (??1EQObject@@QAE@XZ)
#include "EQSwitch.h"
#include "EQGfx_Dx8.h"   // t3dDestroySphere, t3dDestroyRenderContext, t3dDestroyPalette, ...
struct EQBBoard_l { public: ~EQBBoard_l(); };   // definer's destructor (??1EQBBoard_l@@QAE@XZ, 0x0049c1c7)
struct EQEffect { public: ~EQEffect(); };   // definer's destructor (??1EQEffect@@QAE@XZ)
struct EQHSprite { public: ~EQHSprite(); };   // definer's destructor (??1EQHSprite@@QAE@XZ)
struct EQItemList { public: ~EQItemList(); };   // definer's destructor (??1EQItemList@@QAE@XZ)
// 0x004a91dc CDisplay_StopWorldDisplay
// 0x004a91dc
void CDisplay::StopWorldDisplay()
{
    if (WorldLoaded != 0) {
        WorldDisplayStarted = 0;
        do_snow(0, (char*)((int)"kill"));   // 0x004faf6c; 0x00604d08
        do_rain(0, (char*)((int)"kill"));   // 0x004fabac; 0x00604d08
        if (CollisionSphere != 0) {
            t3dDestroySphere(CollisionSphere);   // 0x007f9968
            CollisionSphere = 0;
        }

        for (;;) {
            EQBBoard* p = g_pBBoardList;   // 0x007f94b0
            if (p == 0) break;
            ((EQBBoard_l*)p)->EQBBoard_l::~EQBBoard_l();   // 0x0049c1c7
            ::operator delete((void *)(p));  // 0x005c63b3
        }
        for (;;) {
            EQEffect* p = g_0x007f94b4;
            if (p == 0) break;
            p->EQEffect::~EQEffect(); // 0x004dbc0f
            ::operator delete((void *)(p));  // 0x005c63b3
        }
        for (;;) {
            int p = g_0x007f94a8;
            if (p == 0) break;
            ((EQHSprite*)p)->EQHSprite::~EQHSprite(); // 0x004eec13
            ::operator delete((void *)(p));  // 0x005c63b3
        }
        for (;;) {
            EQSoundEmitter* p = EQSoundEmitter::top;   // top 0x007f94c0
            if (p == 0) break;
            p->~EQSoundEmitter();   // 0x00520f43
            ::operator delete(p);  // 0x005c63b3
        }
        for (;;) {
            int p = (int)g_pEntityList;
            if (p == 0) break;
            ((EQPlayer*)p)->~EQPlayer(); // 0x0050723d
            ::operator delete((void *)(p));  // 0x005c63b3
        }
        for (;;) {
            int p = g_0x007f949c;
            if (p == 0) break;
            ((EQItemList*)p)->EQItemList::~EQItemList(); // 0x004eee66
            ::operator delete((void *)(p));  // 0x005c63b3
        }
        for (;;) {
            int p = (int)EQMoneyList::top;  // top 0x007f94a0
            if (p == 0) break;
            ((EQMoneyList*)p)->~EQMoneyList();  // ~EQMoneyList 0x005039c6
            ::operator delete((void *)(p));  // 0x005c63b3
        }
        for (;;) {
            EQMissile* p = g_pMissileList;
            if (p == 0) break;
            p->~EQMissile();   // 0x00502dfa
            ::operator delete(p);  // 0x005c63b3
        }

        if (g_GrassObjects != 0) {   // 0x0063d5c0
            free((void *)(g_GrassObjects));  // 0x0063d5c0; 0x005c7bed
            g_GrassObjects = 0;   // 0x0063d5c0
        }
        g_GrassLoaded = 0;

        for (;;) {
            EQObject* p = g_0x007f94ac;
            if (p == 0) break;
            p->~EQObject();   // 0x0050677b
            ::operator delete((void *)(p));  // 0x005c63b3
        }
        for (;;) {
            EQSwitch* p = g_pSwitchList;
            if (p == 0) break;
            p->~EQSwitch();   // 0x00521434 (unlinks it)
            ::operator delete(p);  // 0x005c63b3
        }

        if (World != 0) {
            if (RenderContext != 0) {
                t3dDestroyRenderContext(World, RenderContext);   // 0x007f9964
            }
            RenderContext = 0;
            if (Palette != 0) {
                t3dDestroyPalette(World, Palette);   // 0x007f9958
            }
            Palette = 0;
            if (g_pMain4 != 0) {
                delete g_pMain4;
            }
            g_pMain4 = 0;
            if (Unknown0054 != 0) {
                _imp__t3dUndefineBMInfo(World, (int*)Unknown0054);   // 0x007f9bc0
                Unknown0054 = 0;
            }
            int (__cdecl *destroyFont)(int, int) = s3dDestroyFontTexture;   // 0x007f9810
            if (destroyFont(World, NameFont) == 0) {
                NameFont = 0;
            }
            t3dFlushWorld(World);   // 0x007f99a0
            if (NameFont != 0) {
                if (((f4stub*)World)->f2d0 > 0) {
                    destroyFont(World, NameFont);
                }
                NameFont = 0;
            }
        }

        RainActive = 0;
        SnowActive = 0;
        g_pSelf = 0;
        g_pTarget = 0;
        g_0x007f94f0 = 0;
        g_0x007f94f4 = 0;
        ViewActor = 0;   // 0x0063d6c0
        g_0x0063be88 = 0;
        g_pControlledPlayer = 0;
        g_pModelPlayer = 0;
        g_pControlledMissile = 0;
        g_pMerchant = 0;
        g_pBanker = 0;
        g_pCorpse = 0;
        g_pGMSpawn = 0;
        TorchLight = 0;
        MagicTorchLight = 0;
        SmallLanternLight = 0;
        LargeLanternLight = 0;
        SmallMagicLight = 0;
        LargeMagicLight = 0;
        CandleLight = 0;
        RedLight = 0;
        BlueLight = 0;
        SunLightDefinition = 0;
        SunLight = 0;
        SunDirectionalLight = 0;
        MyLightDefinition = 0;
        Unknown2850 = 0;
        memset(Unknown013C, 0, (size_t)(0x2710));  // 0x005c6810

        Unknown284C = 0;
        if (Unknown0138 != 0) {
            t3dFreeMemory(Unknown0138);   // 0x007f99a8
            Unknown0138 = 0;
        }
        NearbyActorsTime = 0;
        Unknown2898 = 0;
        t3dReinitializeDevice();   // 0x007f9aa0
        WorldLoaded = 0;
    }
}
