#include "EqSoundManager.h"
#include "CDisplay.h"
#include "EQ_Spell.h"
#include "SpellManager.h"
#include "EQPlayer.h"
#include "EQ_PC.h"
#include "SkillManager.h"
namespace UdpLibrary {   // definer's declaration (?ProcessIcmpErrors@UdpManager@UdpLibrary@@QAEXXZ, 0x0043777e: the folded empty member)
class UdpManager { public: void ProcessIcmpErrors(); };
}
#include <stdlib.h>  // free (the real C runtime header)
#include "EQItemList.h"   // g_pEQItemList
extern int g_0x007f949c; // pinstEQItemList/GroundSpawnList
#include "EQMissile.h"
extern int g_0x007f94bc; // _EQ_PC_top
#include "EQSoundEmitter.h"
#include "EQGfx_Dx8.h"   // t3dFastFileFinish
// 0x00528318 CEverQuest::~CEverQuest
// s2: replace operator delete with explicit g_0x005c63b3 via inline helpers
#include "EQMoneyList.h"

extern "C" int g_0x007cf274;   // memory buffer

extern "C" int g_0x007cf27c;
extern "C" int g_0x007cf280;
extern "C" int g_0x007cf284;
extern "C" int g_0x007cf288;
extern "C" int g_0x007f94a8;     // pinstEQHSprite
#include "EQBBoard.h"   // g_pBBoardList
#include "EQEffect.h"   // g_pEffectList
#include "EQObject.h"   // g_pObjectList
extern "C" EQObject* g_0x007f94ac;   // g_pObjectList; pinstEQObject
extern "C" EQBBoard* g_0x007f94b0;     // pintEQBoard
extern "C" EQEffect* g_0x007f94b4;   // g_pEffectList; pinstEQEffect
#include "EQSwitch.h"


int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

#include "StringTable.h"
typedef StringTable StringTable_d;   // 0x00550e69

inline void del_st(StringTable_d* p)     { if (p) { p->~StringTable(); ::operator delete(p); } }  // 0x005c63b3; 0x00550e69
inline void del_pc(EQ_PC* p)             { if (p) { p->EQ_PC::~EQ_PC(); ::operator delete(p); } }  // 0x005c63b3; 0x004ce927


#include "CEverQuest.h"
#include "EQWorldData.h"
// Left on purpose (measured): 2 hard-coded addresses below stay a number -- written by name, each changes this function's code (staged compile, relocations resolved).
CEverQuest::~CEverQuest()   // 0x00528318
{
    // (the compiler's vptr store, ??_7CEverQuest 0x005e8d74, was the raw number 0x5e8d74)

    EqSoundManager* snd = g_pEqSoundManager;
    void* obj;
    void (__cdecl* releaseFunc)(int);
    if (snd) { snd->~EqSoundManager(); ::operator delete(snd);  // 0x005c63b3; 0x004d4ba8
      g_pEqSoundManager = 0;
      if (g_pStringTable) {   // 0x007f9490
        obj = g_pStringTable;   // 0x007f9490
        if (obj) { ((StringTable_d*)obj)->~StringTable(); ::operator delete(obj); }  // 0x005c63b3; 0x00550e69
        g_pStringTable = 0;   // 0x007f9490
      }
      ChatServerDisconnect();   // 0x00524e0e
      fdebug((const char*)("MCP 4\n"));   // 0x00564b10; 0x00612288
      releaseFunc = t3dFastFileFinish;   // 0x007f9984
      { int p = g_pDisplay->BmpWad[0];
        if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[0] = 0; } }
      fdebug((const char*)("MCP 5\n"));   // 0x00564b10; 0x00612280
      { int p = g_pDisplay->BmpWad[1];
        if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[1] = 0; } }
      fdebug((const char*)("MCP 6\n"));   // 0x00564b10; 0x00612278
      { int p = g_pDisplay->BmpWad[2];
        if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[2] = 0; } }
    } else {
      g_pEqSoundManager = 0;
      if (g_pStringTable) {   // 0x007f9490
        obj = g_pStringTable;   // 0x007f9490
        if (obj) { ((StringTable_d*)obj)->~StringTable(); ::operator delete(obj); }  // 0x005c63b3; 0x00550e69
        g_pStringTable = 0;   // 0x007f9490
      }
      ChatServerDisconnect();   // 0x00524e0e
      fdebug((const char*)("MCP 4\n"));   // 0x00564b10; 0x00612288
      releaseFunc = t3dFastFileFinish;   // 0x007f9984
      { int p = g_pDisplay->BmpWad[0];
        if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[0] = 0; } }
      fdebug((const char*)("MCP 5\n"));   // 0x00564b10; 0x00612280
      { int p = g_pDisplay->BmpWad[1];
        if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[1] = 0; } }
      fdebug((const char*)("MCP 6\n"));   // 0x00564b10; 0x00612278
      { int p = g_pDisplay->BmpWad[2];
        if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[2] = 0; } }
    }

    fdebug((const char*)("MCP 6a\n"));   // 0x00564b10; 0x00612270
    { int p = g_pDisplay->BmpWad[3];
      if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[3] = 0; } }

    fdebug((const char*)("MCP 6b\n"));   // 0x00564b10; 0x00612268
    { int p = g_pDisplay->BmpWad[4];
      if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[4] = 0; } }

    fdebug((const char*)("MCP 6c\n"));   // 0x00564b10; 0x00612260
    { int p = g_pDisplay->BmpWad[5];
      if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[5] = 0; } }

    fdebug((const char*)("MCP 6d\n"));   // 0x00564b10; 0x00612258
    { int p = g_pDisplay->BmpWad[6];
      if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[6] = 0; } }

    fdebug((const char*)("MCP 6e\n"));   // 0x00564b10; 0x00612250
    { int p = g_pDisplay->BmpWad[7];
      if (p != 0) { releaseFunc(p); g_pDisplay->BmpWad[7] = 0; } }

    { int p = g_pDisplay->BmpWadUi;
      if (p != 0) { releaseFunc(p); g_pDisplay->BmpWadUi = 0; } }

    fdebug((const char*)("MCP 6f\n"));   // 0x00564b10; 0x00612248
    if (g_pCharInfo) {
        del_pc(g_pCharInfo);
        g_pCharInfo = 0;
    }

    int address, e;
    fdebug((const char*)("MCP 7\n"));   // 0x00564b10; 0x00612240
    for (address = 0x79541c; address < 0x798304; address += 4) {
        e = *(int*)address;
        if (e) {
            ((UdpLibrary::UdpManager*)e)->ProcessIcmpErrors();   /* 0x0043777e */
            ::operator delete((void*)e);  // 0x005c63b3
            *(int*)address = 0;
        }
    }

    fdebug((const char*)("MCP 8\n"));   // 0x00564b10; 0x00612238
    for (int sk = 0; sk < 100; sk++) {
        SkillManager* s = SkillDict[sk];
        if (s) {
            delete s;   // ~SkillManager 0x0043777e (dedefine.txt renames the call to the shared ret) + operator delete 0x005c63b3
            SkillDict[sk] = 0;
        }
    }

    fdebug((const char*)("MCP 9\n"));   // 0x00564b10; 0x00612230
    { SpellManager* sm = g_pSpellManager;
      if (sm) { sm->~SpellManager(); ::operator delete(sm); } }  // 0x005c63b3
    g_pSpellManager = 0;

    fdebug((const char*)("MCP 10\n"));   // 0x00564b10; 0x00612228
    if (g_pDisplay) {
        CDisplay* cd = g_pDisplay;
        if (cd) { cd->CDisplay::~CDisplay(); ::operator delete(cd); }  // 0x005c63b3; 0x0049f1e6
    }
    g_pDisplay = 0;

    if (g_pEQWorldData) {
        delete g_pEQWorldData;
        g_pEQWorldData = 0;
    }

    fdebug((const char*)("MCP 11\n"));   // 0x00564b10; 0x00612220
    int buf = g_0x007cf274;
    g_pEntityList = 0;
    g_pEQItemList = 0;   // 0x007f949c
    EQMoneyList::top = 0;  // top 0x007f94a0
    g_pMissileList = 0;
    g_0x007f94a8 = 0;
    g_pObjectList = 0;   // 0x007f94ac
    g_pBBoardList = 0;   // 0x007f94b0
    g_pEffectList = 0;   // 0x007f94b4
    g_pSwitchList = 0;
    g_0x007f94bc = 0;
    EQSoundEmitter::top = 0;  // top 0x007f94c0
    if (buf) {
        free((void*)buf);  // 0x005c7bed
        g_0x007cf274 = 0;
        g_0x007cf280 = 0;
        g_0x007cf284 = 0;
        g_0x007cf27c = 0;
        g_0x007cf288 = 0;
    }
}
