#include <string.h>  // _strnicmp (the real C runtime header)
#include "EQ_Character.h"   // the constants this file now names
#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // s3dGetMaterialPaletteEntry
#pragma optimize("y", off)





// 0x004a095e
void CDisplay::FindDefaultEyeMaterialIndexes(EQPlayer* entity)
{
    int zero = 0;
    char materialName[64];

    if ((int)entity == zero) return;
    EQPMInfo* actor = entity->ActorInfo;
    if (actor == (EQPMInfo*)zero) return;
    int sprite = (int)actor->Prototype;
    if (sprite == zero) return;
    if (*(char*)(sprite + 0x3b0) == 0) return;
    int dag = (int)actor->ModelInfo;
    if (dag == zero) return;
    int skinResult = _imp__s3dGetSkinAttachedToHierarchicalSprite(zero, dag);   // 0x007f9848
    if (skinResult == zero) return;
    int palette = _imp__s3dGetDMSpriteMaterialPalette(skinResult);   // 0x007f9834
    if (palette == zero) return;
    char* pesc = (char*)&palette;
    int numMaterials = _imp__s3dGetNumMaterialPaletteEntries(World, palette + (int)(pesc - pesc));   // 0x007f983c
    for (int materialIndex = zero; materialIndex < numMaterials; materialIndex++) {
        int entry = s3dGetMaterialPaletteEntry(World, palette, materialIndex);   // 0x007f9838
        if (entry != 0) {
            if (_imp__t3dGetObjectTag(entry, materialName) == 0) {   // 0x007f9a20
                if (_strnicmp(materialName + 3, "L_EYE", 5) == 0) {  // 0x005d6660; 0x00603bfc
                    entity->ActorInfo->DefaultEyeMaterial[0] = materialIndex;
                } else {
                    if (_strnicmp(materialName + 3, "R_EYE", 5) == 0) goto L_2dc;  // 0x005d6660; 0x00603bf4
                    if ((short)entity->Race == RACE_HALFLING && (char)entity->Gender == GENDER_MALE) {
                        if (_strnicmp(materialName + 3, "R_01", 4) == 0) {  // 0x005d6660; 0x00603bec
L_2dc:
                            entity->ActorInfo->DefaultEyeMaterial[1] = materialIndex;
                        }
                    }
                }
            }
        }
    }
}
