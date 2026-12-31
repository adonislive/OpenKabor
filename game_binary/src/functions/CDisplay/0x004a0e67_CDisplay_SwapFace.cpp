#include <stdio.h>  // sprintf (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
#include <string.h>  // strcpy (the real C runtime header)
// 0x004a0e67 CDisplay::SwapFace  (thiscall, this=display=ECX, entity=arg0=ESI)

#include "CDisplay.h"
extern "C" char g_0x005fba28[];   // empty/default string


#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // _imp__s3dGetNumSkinsAttachedToHierarchicalSprite





// 0x004a0e67
int CDisplay::SwapFace(EQPlayer* entity, int newFaceId, int oldFaceId)
{
    unsigned char oldFaceFlag = 0;
    unsigned char newFaceFlag = 0;
    char dagFilePath[64];
    char actorTag[16];
    char newMaterialPath[64];
    char oldMaterialPath[64];
    int st;
    unsigned int baseFace;
    int slotIdx;
    int headDag;
    unsigned char newFaceByte;

    if (entity != 0) {
      int e84a = (int)entity->ActorInfo;
      if (e84a != 0) {
       if ((int)((EQPMInfo*)e84a)->ActorInstance != 0) {
        headDag = (int)((EQPMInfo*)e84a)->ModelInfo;
        if (headDag != 0) {
         if (_imp__s3dGetNumSkinsAttachedToHierarchicalSprite(headDag) >= 1) {   // 0x007f9844
      entity->GetActorTag(actorTag); // 0x0050845d
      if (oldFaceId >= 0 && newFaceId >= 0)
      {
        newFaceByte = (unsigned char)newFaceId;
    baseFace = entity->GetBaseFaceNbr(oldFaceId, &oldFaceFlag); // 0x005203e6
    oldFaceId = baseFace;
    newFaceId = entity->GetBaseFaceNbr(newFaceId, &newFaceFlag); // 0x005203e6

    if (entity->Texture != 0xff) {
        // ---- field_0xec != -1 branch ----
        int oldHeadTexture = (baseFace == 0) ? entity->HeadTexture : 0;
        sprintf(oldMaterialPath, "%sHE%02d%d1_MDF", actorTag, oldHeadTexture, baseFace);  // 0x005c5f6c; 0x00603c10
        int newHeadTexture = (newFaceId == 0) ? entity->HeadTexture : 0;
        sprintf(newMaterialPath, "%sHE%02d%d1_MDF", actorTag, newHeadTexture, newFaceId);  // 0x005c5f6c; 0x00603c10
        int isPartial = (oldFaceId == 0);
        ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, isPartial); // 0x004a0a95
        oldMaterialPath[8]++;
        newMaterialPath[8]++;
        ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, isPartial); // 0x004a0a95
        goto b3_store;
    }

    // ---- field_0xec == -1 branch ----
    if (entity->Race == RACE_VAH_SHIR) {
        if ((int)entity->ActorInfo->DagHairPoint != 0) {
            entity->HairColor |= 0xff;
            if (newFaceId == 7) {
                entity->HairStyle = 0;
                int off = GetRaceSexITOffset(entity); // 0x0049f7c7
                sprintf(dagFilePath, "IT%d", off + 0x3e8);  // 0x005c5f6c; 0x00603bd4
                ChangeDag((int)entity->ActorInfo->DagHairPoint, dagFilePath); // 0x004b088f
            } else {
                strcpy(dagFilePath, g_0x005fba28);  // 0x005c63c0
                ChangeDag((int)entity->ActorInfo->DagHairPoint, dagFilePath); // 0x004b088f
            }
        } else {
            if (newFaceId != baseFace) {
                if (baseFace == 7) {
                    SwapHead(entity, 0, 1, (int)entity->EquipmentMaterialColor[0], 1); // 0x004a1735
                } else {
                    if (newFaceId != 7) goto L1058;
                    SwapHead(entity, 1, 0, (int)entity->EquipmentMaterialColor[0], 1); // 0x004a1735
                }
            }
        }
    }

L1058:
    sprintf(oldMaterialPath, "%sHE%02d%d1_MDF", actorTag, oldFaceFlag, baseFace);  // 0x005c5f6c; 0x00603c10
    sprintf(newMaterialPath, "%sHE%02d%d1_MDF", actorTag, newFaceFlag, newFaceId);  // 0x005c5f6c; 0x00603c10
    if (ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, 0) == 0 && oldFaceId != 0) { // 0x004a0a95
        sprintf(oldMaterialPath + 7, "%d1_MDF", 0);  // 0x005c5f6c; 0x00603c08
        ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, 0); // 0x004a0a95
    }

    {
        int actorInfo = (int)entity->ActorInfo->Prototype;
        if (actorInfo != 0 && (*(char*)(actorInfo + 0x3b0) != 0 || entity->Race == RACE_VAH_SHIR)) {
            unsigned short raceId = entity->Race;
            if (raceId == RACE_VAH_SHIR) {
                oldFaceId = 7;
                do {
                    oldMaterialPath[8]++;
                    newMaterialPath[8]++;
                    ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, 0); // 0x004a0a95
                } while (--oldFaceId != 0);
                slotIdx = 1;
                unsigned int* colorPtr = &entity->EquipmentMaterialColor[1];
                do {
                    if (SwapMaterial(entity, slotIdx, entity->GetArmorType(slotIdx), entity->GetArmorType(slotIdx), *colorPtr, newFaceId) == 0) { // 0x00520020 ; 0x004a1eb7
                        if (SwapMaterial(entity, slotIdx, entity->GetArmorType(slotIdx), 0, *colorPtr, newFaceId) == 0) { // 0x00520020 ; 0x004a1eb7
                            entity->Face = 0;
                            if (SwapMaterial(entity, slotIdx, entity->GetArmorType(slotIdx), 0, *colorPtr, newFaceId) == 0) break; // 0x00520020 ; 0x004a1eb7
                        }
                    }
                    slotIdx++;
                    colorPtr++;
                } while (slotIdx <= 6);
                goto b3_store;
            }
            if (raceId == RACE_IKSAR) {
                newFaceId = 7;
                do {
                    oldMaterialPath[8]++;
                    newMaterialPath[8]++;
                    ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, 0); // 0x004a0a95
                } while (--newFaceId != 0);
                goto b3_store;
            }
            switch (raceId) {
            case RACE_ERUDITE:
            case RACE_TROLL:
            case RACE_OGRE:
                oldMaterialPath[8] = '2';
                newMaterialPath[8] = '2';
                ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, 0); // 0x004a0a95
                break;
            case RACE_HIGH_ELF:
            case RACE_DARK_ELF:
            case RACE_HALF_ELF:
                if (entity->Gender == GENDER_MALE) {
                    oldMaterialPath[8] = '3';
                    newMaterialPath[8] = '3';
                    ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, 0); // 0x004a0a95
                }
                break;
            case RACE_DWARF:
                if (entity->Gender == GENDER_FEMALE) {
                    oldMaterialPath[8] = '3';
                    newMaterialPath[8] = '3';
                    ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, 0); // 0x004a0a95
                }
                break;
            }
            oldMaterialPath[8] = '4';
            newMaterialPath[8] = '4';
            ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, 0); // 0x004a0a95
        }
    }

    // LAB_004a1296
    oldMaterialPath[8]++;
    newMaterialPath[8]++;
    ReplaceMaterial(oldMaterialPath, (int)(newMaterialPath), headDag, 0, 0); // 0x004a0a95

b3_store:
    entity->Face = newFaceByte;
    {
        int e84b = (int)entity->ActorInfo;
        int ai = (int)((EQPMInfo*)e84b)->Prototype;
        if (ai != 0 && *(char*)(ai + 0x3b0) == 1) {
            baseFace = (unsigned int)(entity)->GetBaseFaceNbr(-1, 0); // 0x005203e6
            char baseFaceNum = (char)baseFace;
            unsigned short entityRace = entity->Race;
            if (entityRace == RACE_HUMAN && entity->Gender == GENDER_MALE && baseFaceNum == 3) goto set_d1;
            if (entityRace = entity->Race, entityRace == RACE_BARBARIAN && entity->Gender == GENDER_MALE && baseFaceNum == 6) {
set_d1:         entity->EyeColor2 = 0xd1; UpdateAppearance(entity); goto did154; // 0x004a0233
            }
            if (entityRace = entity->Race, entityRace == RACE_DWARF && entity->Gender == GENDER_MALE && baseFaceNum == 5) goto set_cf;
            if (entityRace = entity->Race, entityRace == RACE_BARBARIAN && entity->Gender == GENDER_MALE && baseFaceNum == 4) {
set_cf:         entity->EyeColor2 = 0xcf; UpdateAppearance(entity); goto did154; // 0x004a0233
            }
            {
                signed char cv = (signed char)entity->EyeColor1;
                if (cv == -1 || cv == 0) { entity->EyeColor1 = 1; entity->EyeColor2 = 1; }
                else entity->EyeColor2 = cv;
            }
            UpdateAppearance(entity); // 0x004a0233
did154: ;
        }
    }

    {
        CDisplay* self = this;
        if (self->InfravisionOn != 0 && (st = entity->BodyType) != 8 && st != BODYTYPE_UNDEAD && st != BODYTYPE_CONSTRUCT && st != BODYTYPE_VAMPYRE) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            self->SetPlayerConstantAmbient(entity, (T3D_RGB*)&self->InfravisionRed); // 0x004b1596
        }
    }
    return 1;
      }
         }
        }
       }
      }
    }
    return 0;
}
