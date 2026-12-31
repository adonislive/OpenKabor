// 0x00520efb EQPMInfo_~EQPMInfo
#include "CDisplay.h"
#include "EQPMInfo.h"
#include "EqMobileEmitter.h"
EQPMInfo::~EQPMInfo() {
    delete MobileEmitter;   // ~EqMobileEmitter 0x004d6744, then operator delete 0x005c63b3
    if(LightInfo) { g_pDisplay->DeleteLight((int)LightInfo); LightInfo = 0; } // 0x004af61f
    if(ActorInstance) { g_pDisplay->DeleteActor((int)ActorInstance); ActorInstance = 0; } // 0x004b0507
}
