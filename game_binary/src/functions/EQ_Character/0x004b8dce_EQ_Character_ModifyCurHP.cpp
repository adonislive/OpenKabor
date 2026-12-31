// 0x004b8dce EQ_Character_ModifyCurHP - real C++
// Key: re-read pSpawn between isGM compare and Cur_HP call to prevent CSE


#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004b8dce

void EQ_Character::ModifyCurHP(int hpChange, int unused) {
    if (hpChange == 0) return;
    int maxHP = Max_HP((int)(unsigned char)SpawnInfo->Type);
    EQPlayer *spawn = SpawnInfo;
    if (spawn != 0) {
        if ((char)spawn->Type == 1) return;
        EQPlayer *spawn2 = SpawnInfo;
        if (spawn2 != 0) ((short)Cur_HP((int)(unsigned char)spawn2->Type));
    }
    int newHP = (int)CurHPWithoutItems + hpChange;
    if (newHP > 0x7fff) newHP = 0x7fff;
    if (newHP < -0x8000) newHP = -0x8000;
    CurHPWithoutItems = (short)newHP;
    if ((short)newHP > maxHP)
        ResetCur_HP((int)(unsigned char)SpawnInfo->Type);   // 0x004b910b
}
