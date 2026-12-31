#include "EQPlayer.h"
#include "EQPMInfo.h"

// 0x0052bbcd GetDagName

extern "C" int sprintf(char *buf, const char *fmt, ...);

struct ActorInfoPrototype {
    char pad_0[0x3b0];
    char IsLuclinModel;     // +0x3b0
};



extern "C" int __cdecl GetDagName(EQPlayer *entity, char *actorTag, char *outputDagName, int attachmentPointId)   // 0x0052bbcd
{
    switch (attachmentPointId) {
    case 1:
        sprintf(outputDagName, "%sHEAD_POINT_DAG", actorTag);
        break;
    case 2:
        sprintf(outputDagName, "%sR_POINT_DAG", actorTag);
        break;
    case 3:
        sprintf(outputDagName, "%sL_POINT_DAG", actorTag);
        break;
    case 4: {
        EQPMInfo*actor = ((EQPMInfo*)entity->ActorInfo);
        ActorInfoPrototype *proto;
        if (actor == 0 || (proto = (ActorInfoPrototype*)actor->Prototype) == 0 || proto->IsLuclinModel != 1) {
            sprintf(outputDagName, "%sBO_R_DAG", actorTag);
        } else {
            sprintf(outputDagName, "%sBOFOOTR_DAG", actorTag);
        }
        break;
    }
    case 5: {
        EQPMInfo*actor = ((EQPMInfo*)entity->ActorInfo);
        ActorInfoPrototype *proto;
        if (actor == 0 || (proto = (ActorInfoPrototype*)actor->Prototype) == 0 || proto->IsLuclinModel != 1) {
            sprintf(outputDagName, "%sBO_L_DAG", actorTag);
        } else {
            sprintf(outputDagName, "%sBOFOOTL_DAG", actorTag);
        }
        break;
    }
    default: {
        EQPMInfo*actor = ((EQPMInfo*)entity->ActorInfo);
        ActorInfoPrototype *proto;
        if (actor == 0 || (proto = (ActorInfoPrototype*)actor->Prototype) == 0 || proto->IsLuclinModel != 1) {
            sprintf(outputDagName, "%sCH_DAG", actorTag);
        } else {
            sprintf(outputDagName, "%sCHEST_POINT_DAG", actorTag);
        }
        break;
    }
    }
    return 1;
}
