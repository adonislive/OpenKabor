#include "CDisplay.h"
#include "EQ_PC.h"
#include "EQ_Image.h"   // EQ_Image::draw 0x0044fc9b
// 0x0047f6ee EQ_Main_doCharIconAnim
// Mac (__ZN7EQ_Main14doCharIconAnimEv) and PPC (doCharIconAnim__7EQ_MainFv) name it; ours was RenderClassAnimationVial.
// It animates the class icon (its frame, the time since ClassAnimStartTime, the class id). Caller: draw 0x00454aa1.
// thiscall, this=ESI (mainInterface), void return

#include "EQPlayer.h"
#include "EQ_Main.h"
struct EQ_Image_rcav {
    int field_0;
    int rect0;   // +4
};



extern "C" EQ_Image_rcav* g_0x00795584;
extern "C" EQ_Image_rcav* g_0x00795a5c;
extern "C" EQ_Image_rcav* g_0x00795a60;
extern "C" EQ_Image_rcav* g_0x00795a68;
extern "C" EQ_Image_rcav* g_0x00795a6c;
extern "C" EQ_Image_rcav* g_0x00795a70;
extern "C" EQ_Image_rcav* g_0x00795a74;
extern "C" EQ_Image_rcav* g_0x00795a78;
extern "C" EQ_Image_rcav* g_0x00795a7c;
extern "C" EQ_Image_rcav* g_0x00795a80;
extern "C" EQ_Image_rcav* g_0x00795a8c;
extern "C" EQ_Image_rcav* g_0x00795a90;
extern "C" EQ_Image_rcav* g_0x00795a94;
extern "C" EQ_Image_rcav* g_0x00795a98;
extern "C" EQ_Image_rcav* g_0x00795a9c;
extern "C" EQ_Image_rcav* g_0x00795b24;
extern "C" EQ_Image_rcav* g_0x00795b28;
extern "C" EQ_Image_rcav* g_0x00795b2c;
extern "C" EQ_Image_rcav* g_0x00795b30;

extern "C" __declspec(dllimport) int __stdcall SetRect(void* lprc, int l, int t, int r, int b);  // 0x005e32b0 SetRect
extern int g_0x0063beb0;   // oldScreenMode

#include "EQMisc.h"   // g_ScreenMode
void EQ_Main::doCharIconAnim()   // 0x0047f6ee
{
    unsigned int frameIndex;
    unsigned int elapsedTime;
    unsigned int elapsed;
    unsigned int idx;
    int vtbl;
    int summonTimer;
    char classId;
    char saved;
    int vialRect[4];

    g_0x00795584->field_0 = g_pEQMain->OverlayHandle;
    SetRect(&g_0x00795584->rect0, 0xb, 0x52, 0x51, 0x101); // 0x005e32b0
    ((EQ_Image*)(g_0x00795584))->draw((tagRECT*)(&g_0x00795584->rect0), 1);
    if (ClassAnimStartTime == 0) {
        int t = g_pDisplay->GameTimeMs;
        Unknown632BC = 0;
        Unknown6328A = (short)0xffff;
        Unknown63288 = 0;
        ClassAnimStartTime = t;
        return;
    }
    elapsedTime = g_pDisplay->GameTimeMs - ClassAnimStartTime;
    classId = (char)g_pCharInfo->Class;
    if (classId == CLASS_WARRIOR) {
        SetRect(vialRect, 0xb, 0x61, 0x51, 0x103); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a9c))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 0x5db) {
                ((EQ_Image*)(g_0x00795a98))->draw((tagRECT*)(vialRect), 1);
            } else {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x1963) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_ENCHANTER) {
        SetRect(vialRect, 10, 0x5b, 0x51, 0xb8); // 0x005e32b0
        if (PressedAction != 3) {
            if (elapsedTime > 0x4af) {
                ((EQ_Image*)(g_0x00795a5c))->draw((tagRECT*)(vialRect), 1);
            } else if (elapsedTime < 700) {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            } else if (elapsedTime < 0x4b0) {
                elapsedTime = 0xc - elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x1837) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        } else {
            ((EQ_Image*)(g_0x00795a78))->draw((tagRECT*)(vialRect), 1);
        }
    } else if (classId == CLASS_NECROMANCER) {
        SetRect(vialRect, 10, 0x5a, 0x51, 200); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a7c))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 599) {
                ((EQ_Image*)(g_0x00795a78))->draw((tagRECT*)(vialRect), 1);
            } else {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a60)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x15df) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_SHADOWKNIGHT) {
        SetRect(vialRect, 10, 0x5a, 0x51, 0xd2); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a7c))->draw((tagRECT*)(vialRect), 1);
        } else {
            ((EQ_Image*)((&g_0x00795a5c)[(elapsedTime / 100) % 6]))->draw((tagRECT*)(vialRect), 1);
            if (elapsedTime > 0x15df) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_PALADIN) {
        SetRect(vialRect, 10, 0x5a, 0x51, 0xd2); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a7c))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 799) {
                ((EQ_Image*)(g_0x00795a5c))->draw((tagRECT*)(vialRect), 1);
            } else {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x16a7) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_BARD) {
        SetRect(vialRect, 0xb, 0x52, 0x51, 0xd1); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a74))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 599) {
                ((EQ_Image*)(g_0x00795a5c))->draw((tagRECT*)(vialRect), 1);
            } else {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x15df) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_DRUID) {
        SetRect(vialRect, 0xb, 0x5c, 0x51, 0xce); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a8c))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 0x897) {
                ((EQ_Image*)(g_0x00795a5c))->draw((tagRECT*)(vialRect), 1);
            } else if (elapsedTime < 0x44c) {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            } else if (elapsedTime < 0x898) {
                elapsedTime = 10 - (elapsedTime - 0x44c) / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x1c1f) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_CLERIC) {
        SetRect(vialRect, 0x13, 0x5b, 0x51, 0xd7); // 0x005e32b0
        if (PressedAction != 3) {
            ((EQ_Image*)((&g_0x00795a5c)[(elapsedTime / 100) % 0xc]))->draw((tagRECT*)(vialRect), 1);
            if (elapsedTime > 0x4af) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        } else {
            ((EQ_Image*)(g_0x00795a8c))->draw((tagRECT*)(vialRect), 1);
        }
    } else if (classId == CLASS_MAGICIAN) {
        SetRect(vialRect, 0x12, 0x62, 0x4c, 0xd2); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a98))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 0x44b) {
                frameIndex = ((elapsedTime - 0x44c) / 100) & 3;
                switch (frameIndex) {
                case 0: ((EQ_Image*)(g_0x00795a5c))->draw((tagRECT*)(vialRect), 1); break;
                case 1: ((EQ_Image*)(g_0x00795a8c))->draw((tagRECT*)(vialRect), 1); break;
                case 2: ((EQ_Image*)(g_0x00795a90))->draw((tagRECT*)(vialRect), 1); break;
                case 3: ((EQ_Image*)(g_0x00795a94))->draw((tagRECT*)(vialRect), 1); break;
                }
            } else {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a60)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x17d3) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_RANGER) {
        SetRect(vialRect, 0x11, 0x5a, 0x4d, 0xde); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a80))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 899) {
                ((EQ_Image*)(g_0x00795a5c))->draw((tagRECT*)(vialRect), 1);
            } else {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x170b) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_WIZARD) {
        SetRect(vialRect, 0x16, 0x5c, 0x4a, 0xca); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a7c))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 0x1f3) {
                ((EQ_Image*)((&g_0x00795a5c)[((elapsedTime - 0x1f4) / 100) % 3]))->draw((tagRECT*)(vialRect), 1);
                goto LAB_c_chk;
            }
            elapsedTime = elapsedTime / 100;
            switch (elapsedTime) {
            case 0: ((EQ_Image*)(g_0x00795a68))->draw((tagRECT*)(vialRect), 1); goto LAB_c_chk;
            case 1: ((EQ_Image*)(g_0x00795a6c))->draw((tagRECT*)(vialRect), 1); break;
            case 2: ((EQ_Image*)(g_0x00795a70))->draw((tagRECT*)(vialRect), 1); break;
            case 3: ((EQ_Image*)(g_0x00795a74))->draw((tagRECT*)(vialRect), 1); break;
            case 4: ((EQ_Image*)(g_0x00795a78))->draw((tagRECT*)(vialRect), 1); break;
            default: goto LAB_c_chk;
            }
            goto LAB_reload;
LAB_c_chk:
            if (elapsedTime > 0x157b) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_MONK) {
        SetRect(vialRect, 0x13, 0x66, 0x4e, 0xfe); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a90))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 0x513) {
                ((EQ_Image*)(g_0x00795a5c))->draw((tagRECT*)(vialRect), 1);
            } else {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x189b) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_ROGUE) {
        SetRect(vialRect, 0x11, 0x5a, 0x4d, 0xfd); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a78))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 699) {
                ((EQ_Image*)(g_0x00795a5c))->draw((tagRECT*)(vialRect), 1);
            } else {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x1643) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    } else if (classId == CLASS_SHAMAN) {
        SetRect(vialRect, 0xc, 0x52, 0x52, 0xd0); // 0x005e32b0
        if (PressedAction == 3) {
            ((EQ_Image*)(g_0x00795a70))->draw((tagRECT*)(vialRect), 1);
        } else {
            if (elapsedTime > 499) {
                ((EQ_Image*)(g_0x00795a5c))->draw((tagRECT*)(vialRect), 1);
            } else {
                elapsedTime = elapsedTime / 100;
                ((EQ_Image*)((&g_0x00795a5c)[elapsedTime]))->draw((tagRECT*)(vialRect), 1);
            }
            if (elapsedTime > 0x157b) ClassAnimStartTime = g_pDisplay->GameTimeMs;
        }
    }
LAB_reload:
    classId = (char)g_pCharInfo->Class;
    if (classId == CLASS_WARRIOR) return;
    if (classId == CLASS_MONK) return;
    if (classId == CLASS_ROGUE) return;
    summonTimer = SpellbookOpenTime;
    if (summonTimer == 0) {
        if (g_pEQMain->CurrentScreen != 5) {
            SetRect(vialRect, 0x10, 0xd3, 0x15, 0xdc); // 0x005e32b0
            ((EQ_Image*)(g_0x00795b24))->draw((tagRECT*)(vialRect), 1);
            return;
        }
        SetRect(vialRect, 0x10, 0xd6, 0x15, 0xdc); // 0x005e32b0
        ((EQ_Image*)(g_0x00795b30))->draw((tagRECT*)(vialRect), 1);
        return;
    }
    elapsed = g_pDisplay->GameTimeMs - summonTimer;
    if (elapsed < 100) {
        if (g_pEQMain->CurrentScreen != 5) {
            SetRect(vialRect, 0x10, 0xc6, 0x15, 0xdc); // 0x005e32b0
            ((EQ_Image*)(g_0x00795b28))->draw((tagRECT*)(vialRect), 1);
            return;
        }
        SetRect(vialRect, 0x10, 0xc6, 0x15, 0xdc); // 0x005e32b0
        ((EQ_Image*)(g_0x00795b2c))->draw((tagRECT*)(vialRect), 1);
        return;
    }
    if (elapsed < 200) {
        if (g_pEQMain->CurrentScreen != 5) {
            SetRect(vialRect, 0x10, 0xc6, 0x15, 0xdc); // 0x005e32b0
            ((EQ_Image*)(g_0x00795b2c))->draw((tagRECT*)(vialRect), 1);
            return;
        }
        SetRect(vialRect, 0x10, 0xc6, 0x15, 0xdc); // 0x005e32b0
        ((EQ_Image*)(g_0x00795b28))->draw((tagRECT*)(vialRect), 1);
        return;
    }
    if (elapsed < 300) {
        if (g_pEQMain->CurrentScreen != 5) {
            SetRect(vialRect, 0x10, 0xd6, 0x15, 0xdc); // 0x005e32b0
            ((EQ_Image*)(g_0x00795b30))->draw((tagRECT*)(vialRect), 1);
            return;
        }
        SetRect(vialRect, 0x10, 0xd3, 0x15, 0xdc); // 0x005e32b0
        ((EQ_Image*)(g_0x00795b24))->draw((tagRECT*)(vialRect), 1);
        return;
    }
    SpellbookOpenTime = 0;
    if (g_pEQMain->CurrentScreen == 5) {
        SetRect(vialRect, 0x10, 0xd3, 0x15, 0xdc); // 0x005e32b0
        ((EQ_Image*)(g_0x00795b24))->draw((tagRECT*)(vialRect), 1);
        g_pControlledPlayer->ChangeStance(0x64); // 0x0050be3c
        Deactivate();
        CursorObject = 0;
        if (g_pCharInfo->Inventory[0] == 0)
            g_pDisplay->CursorHasItem = 0;
        saved = CurrentScreen;
        CurrentScreen = 0;
        ReturnScreen = saved;
        vtbl = *(volatile int*)this;   // the vtable read here, before the stores, on purpose: a plain Activate() below gives 0 of 4 (measured)
        MemorizingSpellId = (short)0xffff;
        LearningSpellId = (short)0xffff;
        LastActionCode = (short)0xffff;
        PressedAction = (short)0xffff;
        ReleasedAction = (short)0xffff;
        Meditating = 0;
        NeedsRedraw = 1;
        (*(void (__fastcall**)(void*))(vtbl + 4))(this);   // vtable[1] = Activate
        if (g_0x0063beb0 != 2) return;
        g_ScreenMode = 2;
        if (g_pEQMain != 0)
            g_pEQMain->NeedsRedraw = 1;
        g_pDisplay->ChangeVideoMode(0); // 0x004acc0f
        return;
    }
    SetRect(vialRect, 0x10, 0xd6, 0x15, 0xdc); // 0x005e32b0
    ((EQ_Image*)(g_0x00795b30))->draw((tagRECT*)(vialRect), 1);
    ExecuteCmd_sit();
    return;
}
