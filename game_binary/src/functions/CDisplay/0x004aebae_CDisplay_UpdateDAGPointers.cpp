#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
// 0x004aebae CDisplay_UpdateDAGPointers
// CDisplay member fn. this=ECX (spilled to [EBP-0x14], used only at end).
// ESI=entity(param), EDI=getDagByName fn-ptr (loaded once), EBX=0 zero cache.

#include "CDisplay.h"


#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // _imp__t3dGetHierarchicalSpriteDagByName
typedef int (__cdecl *t_getdag)(int, char*);





// 0x004aebae
void CDisplay::UpdateDAGPointers(EQPlayer* entity)
{
    int zero = 0;
    char extendedDagNameBuffer[128];
    char dagNameBuffer[64];
    char actorTagBuffer[16];
    t_getdag getDagByNameFunc;

    entity->ActorInfo->DagHeadPoint = (void*)(zero);
    entity->ActorInfo->DagHead = (void*)(zero);
    entity->ActorInfo->DagRightPoint = (void*)(zero);
    entity->ActorInfo->DagLeftPoint = (void*)(zero);
    entity->ActorInfo->DagBlood = (void*)(zero);
    entity->ActorInfo->Unknown290 = (void*)(zero);
    if ((int)entity->ActorInfo->ModelInfo != zero) {
        entity->GetActorTag(actorTagBuffer); // 0x0050845d
        sprintf(dagNameBuffer, "%sHEAD_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00605038
        getDagByNameFunc = _imp__t3dGetHierarchicalSpriteDagByName;   // 0x007f9a0c
        entity->ActorInfo->DagHeadPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));
        if ((int)entity->ActorInfo->DagHeadPoint == zero) {
            sprintf(dagNameBuffer, "%sHE_DAG", actorTagBuffer);  // 0x005c5f6c; 0x0060502c
            entity->ActorInfo->DagHeadPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));
            if ((int)entity->ActorInfo->DagHeadPoint == zero) {
                if (entity->Gender == GENDER_FEMALE)
                    sprintf(dagNameBuffer, "HUFHEAD_POINT_DAG");  // 0x005c5f6c; 0x00605018
                else
                    sprintf(dagNameBuffer, "HUMHEAD_POINT_DAG");  // 0x005c5f6c; 0x00605004
                entity->ActorInfo->DagHeadPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));
            }
        }
        if (entity->Race == (short)RACE_HORSE)
            entity->ActorInfo->DagHeadPoint = (void*)(zero);

        sprintf(dagNameBuffer, "%sHE_DAG", actorTagBuffer);  // 0x005c5f6c; 0x0060502c
        entity->ActorInfo->DagHead = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));
        if ((int)entity->ActorInfo->DagHead == zero) {
            if (entity->Gender == GENDER_FEMALE)
                sprintf(dagNameBuffer, "HUFHE_DAG");  // 0x005c5f6c; 0x00604ff8
            else
                sprintf(dagNameBuffer, "HUMHE_DAG");  // 0x005c5f6c; 0x00604fec
            entity->ActorInfo->DagHead = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));
        }

        sprintf(dagNameBuffer, "%s_BLD_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604fe0
        entity->ActorInfo->DagBlood = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));

        sprintf(dagNameBuffer, "%sR_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604fd0
        entity->ActorInfo->DagRightPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));

        sprintf(dagNameBuffer, "%sL_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604fc0
        entity->ActorInfo->DagLeftPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));

        sprintf(dagNameBuffer, "%sSHIELD_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604fac
        entity->ActorInfo->DagShieldPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));

        int actorInfoPtr = (int)entity->ActorInfo->Prototype;
        if (actorInfoPtr != zero && *(char*)(actorInfoPtr + 0x3b0) == 1) {
            sprintf(dagNameBuffer, "%sHEHEAD_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604f9c
            entity->ActorInfo->DagHeadPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));

            sprintf(dagNameBuffer, "%sHEAD_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00605038
            entity->ActorInfo->DagHead = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, dagNameBuffer));

            if ((int)entity->ActorInfo->DagTunicPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sTUNIC_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604f88
                entity->ActorInfo->DagTunicPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagHairPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sHAIR_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604f74
                entity->ActorInfo->DagHairPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagBeardPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sBEARD_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604f60
                entity->ActorInfo->DagBeardPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagChestPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sCHEST_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604f4c
                entity->ActorInfo->DagChestPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagGauntletLeftPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sGAUNTL_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604f38
                entity->ActorInfo->DagGauntletLeftPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagGauntletRightPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sGAUNTR_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604f24
                entity->ActorInfo->DagGauntletRightPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagShoulderLeftPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sSHOULDL_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604f10
                entity->ActorInfo->DagShoulderLeftPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagShoulderRightPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sSHOULDR_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604efc
                entity->ActorInfo->DagShoulderRightPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagLegLeftPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sLEGL_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604ee8
                entity->ActorInfo->DagLegLeftPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagLegRightPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sLEGR_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604ed4
                entity->ActorInfo->DagLegRightPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagPelvisPoint == zero) {
                sprintf(extendedDagNameBuffer, "%sPELVIS_POINT_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604ec0
                entity->ActorInfo->DagPelvisPoint = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagChest1 == zero) {
                sprintf(extendedDagNameBuffer, "%sCHCHEST1_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604eb0
                entity->ActorInfo->DagChest1 = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            if ((int)entity->ActorInfo->DagChest2 == zero) {
                sprintf(extendedDagNameBuffer, "%sCHCHEST2_DAG", actorTagBuffer);  // 0x005c5f6c; 0x00604ea0
                entity->ActorInfo->DagChest2 = (void*)(getDagByNameFunc((int)entity->ActorInfo->ModelInfo, extendedDagNameBuffer));
            }
            FindDefaultEyeMaterialIndexes(entity);
        }
    }
}
