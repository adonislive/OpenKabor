// 0x004b8e8f EQ_Character_~EQ_Character - real C++
// Note: must use default /O1 optimization (no pragma), NOT "t" — "t" generates MOV instead of AND

#include "EQ_Character.h"
#include "EQPlayer.h"
EQ_Character::~EQ_Character() {
    if (SpawnInfo) {
        SpawnInfo->CharInfo = 0;
    }
}
