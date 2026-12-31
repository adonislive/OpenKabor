/* 0x1001f6e0 t3dSetSkyRegionSprite: gives a sky region another texture at one level of detail of an action: a simple sprite (type 6), or
   0 for none. The old one has one user less then, the new one one more. Gives 0, or -49858 for a region that is no sky region and for an
   action or a level it does not have, and when the old or the new sprite is of another type. A new one of another type is put in all the
   same, but not counted as used: the DLL's own mistake. The function reads the type of the old texture without asking whether there is
   one, so it crashes where the surface has 0 there and not the empty object (type 0). */
#include "Region.h"

int __cdecl t3dShareObject(void* object);                                           /* 0x1001da90 */
int __cdecl t3dUnshareObject(void* object);                                         /* 0x1001db20 */

int __cdecl t3dSetSkyRegionSprite(T3D_REGION* region, unsigned int action, unsigned int level, T3D_OBJECT* sprite)   /* 0x1001f6e0 */
{
    SkyRegionRenderInfo* sky = (SkyRegionRenderInfo*)region->renderInfo;
    LevelOfDetail* detail;
    int result = 0;

    if (sky->type != 0x28)
        result = -49858;
    else if (action >= sky->numActions)
        result = -49858;
    else if (level >= sky->actions[action].numLevelsOfDetail)
        result = -49858;
    else {
        detail = &sky->actions[action].levelsOfDetail[level];
        switch (sky->renderInfos[detail->spriteIndex].simpleSprite->type) {
        case 0:
            break;
        case 6:
            t3dUnshareObject(sky->renderInfos[detail->spriteIndex].simpleSprite);
            break;
        default:
            result = -49858;
            break;
        }
        if (!result) {
            if (!sprite)
                sprite = (T3D_OBJECT*)&t3dgnNullDataType;   /* 0x10a47ed0 */
            sky->renderInfos[detail->spriteIndex].simpleSprite = sprite;
            switch (sprite->type) {
            case 0:
                break;
            case 6:
                t3dShareObject(sprite);
                break;
            default:
                result = -49858;
                break;
            }
        }
    }
    return result;
}
