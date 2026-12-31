class EQPlayer;
#include <string.h>  // strcpy, strlen, strcat (the real C runtime header)
// 0x004a0d05 CDisplay::ReplaceSpecialCloakMaterials

#include "CDisplay.h"

#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // s3dGetMaterialPaletteEntry




// 0x004a0d05
int CDisplay::ReplaceSpecialCloakMaterials(EQPlayer* entity)
{
    char colors[4];
    colors[2] |= -1;
    colors[1] |= -1;
    colors[0] |= -1;
    int count;
    char matName[64];
    char actorTag[16];
    char newPath[64];
    if (entity) {
        EQPMInfo* actor = entity->ActorInfo;
        if (actor) {
            if ((int)actor->ActorInstance) {
                int dagPtr = (int)actor->ModelInfo;
                if (dagPtr) {
                    if (_imp__s3dGetNumSkinsAttachedToHierarchicalSprite(dagPtr) >= 1) {   // 0x007f9844
                        int skin = _imp__s3dGetSkinAttachedToHierarchicalSprite(0, dagPtr);   // 0x007f9848
                        if (skin) {
                            int matPal = _imp__s3dGetDMSpriteMaterialPalette(skin);   // 0x007f9834
                            if (matPal) {
                                entity->GetActorTag(actorTag); // 0x0050845d
                                count = _imp__s3dGetNumMaterialPaletteEntries(World, matPal);   // 0x007f983c
                                for (int i = 0; i < count; i++) {
                                    int mat = s3dGetMaterialPaletteEntry(World, matPal, i);   // 0x007f9838
                                    if (_imp__t3dGetObjectTag(mat, matName) != 0)   // 0x007f9a20
                                        continue;
                                    if (strlen(matName) < 10)  // 0x005c69d0
                                        continue;
                                    if (matName[0] != 'C' || matName[1] != 'L' || matName[2] != 'K')
                                        continue;
                                    if (matName[5] != '0') continue;
                                    if (matName[6] < '6' || matName[6] > '9') continue;
                                    strcpy(newPath, "CLK");  // 0x005c63c0; 0x00603c04
                                    strcat(newPath, actorTag);  // 0x005c63d0
                                    strcpy(newPath + 6, matName + 5);  // 0x005c63c0
                                    ReplaceMaterial(matName, (int)(newPath), dagPtr, colors, 0);
                                }
                                return 1;
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
