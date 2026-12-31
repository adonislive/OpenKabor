// 0x004afa90 CDisplay_IsInvisible
#include "CDisplay.h"
#pragma optimize("y", off)
#include "EQ_Character.h"
#include "EQPlayer.h"
// 0x004afa90
int CDisplay::IsInvisible(EQPlayer* self, EQPlayer* entity) {
    int result = 0;
    if (entity != 0 && self != 0) {
        if ((unsigned char)entity->Type < 2 && entity->HpCurrent >= 1) {
            if (entity->BodyType >= 0x41)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                return 1;
            int canSeeInvis = 0;
            EQ_Character* charInfo = self->CharInfo;
            if (charInfo)
                canSeeInvis = (unsigned char)charInfo->CanISeeInvis(); // 0x004c0d02
            if ((char)entity->VisibilityState == 1) {
                result = 1;
                if (canSeeInvis) {
                    result = 0;
                    if ((char)entity->IsGameMaster != 0 && (char)self->IsGameMaster == 0)
                        result = 1;
                }
            }
            return result;
        }
        entity->VisibilityState = 0;
    }
    return 0;
}
#pragma optimize("y", on)
