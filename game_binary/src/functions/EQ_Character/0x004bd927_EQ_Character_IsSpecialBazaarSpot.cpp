#include "EQPlayer.h"
// 0x004bd927 EQ_Character_IsSpecialBazaarSpot
// __thiscall: ECX=this(EQ_Character*), stack=self(Entity*), RET 4
// 6 bounding-box checks on self->Y (+0x48) and self->X (+0x4c)


#include "EQ_Character.h"

int EQ_Character::IsSpecialBazaarSpot(EQPlayer* self)
{
    int result = 0;
    if (self == 0)
        return 0;
    if (ZoneId != 0x97)
        return 0;

    if ((self->Y > -764.0f && self->Y < -601.0f && self->X < -83.0f  && self->X > -126.0f) ||
        (self->Y > -704.0f && self->Y < -541.0f && self->X < -182.0f && self->X > -227.0f) ||
        (self->Y > -560.0f && self->Y < -520.0f && self->X < 94.0f   && self->X > -107.0f) ||
        (self->Y > -763.0f && self->Y < -600.0f && self->X < 115.0f  && self->X > 74.0f)   ||
        (self->Y > -483.0f && self->Y < -320.0f && self->X < 115.0f  && self->X > 74.0f)   ||
        (self->Y > -483.0f && self->Y < -320.0f && self->X < -81.0f  && self->X > -127.0f))
        result = 1;

    return result;
}
