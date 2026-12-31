
// 0x004d064f EQ_PC_MaxAirSupply
#include "EQ_PC.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
// 0x004d064f
int EQ_PC::MaxAirSupply() {
    int baseAir = 100;
    int stam = Sta();
    EQPlayer* spawn = SpawnInfo;
    stam -= 30;
    if(spawn) {
        EQPMInfo* actor = spawn->ActorInfo;
        if(actor) {
            int rank = actor->AltAdvAbilities[16];
            if(rank == 1) baseAir = 110;
            else if(rank == 2) baseAir = 125;
            else if(rank == 3) baseAir = 150;
        }
    }
    int result = (short)stam * baseAir / 100;
    if(Race == RACE_IKSAR) { result = 127; goto ret; }
    if((short)result < 10) { result = 10; goto ret; }
    result = (int)(short)result;
    if(result > baseAir) result = baseAir;
ret:
    return result;
}
