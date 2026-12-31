// 0x1007db00 MyCommander::command: what the visibility library (dpvs.dll) calls while it works out what is visible. 0: it begins, 0x30: an
// object is visible (kept in one of the three lists that _t3dRenderArrays 0x1007dea0 draws), 0x61 and 0x62: a line to draw, on the screen
// or in the world. The name is as in the Mac symbols.
// The DLL's own mistake: the sprite an actor is drawn with is not looked up at the level of detail just found, but at
// the one that the next free place of s_aSavedActors still holds from an earlier picture, which may even be one this actor doesn't have.
// With all 15000 places in use it reads past the list. And a line in the world goes to t3dDeferLine 0x100405a0 as if its ends were places on
// the screen, so it is drawn in the wrong place.
#include "T3ddev.h"
#include "DPVS.h"

extern "C" {
int __cdecl t3dDeferLine(T3D_XYZ* line, T3D_RGB color);         /* 0x100405a0 */
int __cdecl t3dIsActorInvisible(T3D_ACTORINSTANCE* actor);      /* 0x1001a210 */
}

void MyCommander::command(DPVS::Commander::Command command)
{
    switch (command) {
    case 0:                                 /* it begins */
        s_iNumDPVSObjectsVisible = 0;
        break;
    case 0x61: {                            /* a line on the screen */
        DPVS::Vector2 ends[2];
        DPVS::Vector4 lineColor;
        T3D_XYZ line[2];
        T3D_RGB color;

        getLine2D(ends[0], ends[1], lineColor);
        color.a = 255;
        color.r = (unsigned char)(lineColor.v[0] * 255.0f);
        color.g = (unsigned char)(lineColor.v[1] * 255.0f);
        color.b = (unsigned char)(lineColor.v[2] * 255.0f);
        line[0].x = ends[0].v[0];
        line[0].y = ends[0].v[1];
        line[0].z = 1.0f;
        line[1].x = ends[1].v[0];
        line[1].y = ends[1].v[1];
        line[1].z = 1.0f;
        t3dDeferLine(line, color);
        break;
    }
    case 0x62: {                            /* a line in the world */
        DPVS::Vector3 ends[2];
        DPVS::Vector4 lineColor;
        T3D_XYZ line[2];
        T3D_RGB color;

        getLine3D(ends[0], ends[1], lineColor);
        color.a = 255;
        color.r = (unsigned char)(lineColor.v[0] * 255.0f);
        color.g = (unsigned char)(lineColor.v[1] * 255.0f);
        color.b = (unsigned char)(lineColor.v[2] * 255.0f);
        line[0].x = ends[0].v[0];
        line[0].y = ends[0].v[1];
        line[0].z = ends[0].v[2];
        line[1].x = ends[1].v[0];
        line[1].y = ends[1].v[1];
        line[1].z = ends[1].v[2];
        t3dDeferLine(line, color);
        break;
    }
    case 0x30: {                            /* an object is visible */
        DPVSEntry* entry;
        T3D_ACTORINSTANCE* actor;
        int* sprite;
        int level;
        T3D_REGION* region;

        s_iNumDPVSObjectsVisible++;
        entry = (DPVSEntry*)getInstance()->getObject()->getUserPointer();
        if (!entry)
            break;
        if (entry->ownerType == 1) {        /* a region */
            if (s_iNumSavedRegions < 20000) {
                region = (T3D_REGION*)entry->owner;
                /* a region's type is always 0x19; the other two are those of its dynamicInfo */
                if (region->type == 0x27 || region->type == 0x29 || region->type == 0x19)
                    s_aSavedRegions[s_iNumSavedRegions++] = entry;
            }
        } else if (entry->ownerType == 2) { /* an actor */
            actor = (T3D_ACTORINSTANCE*)entry->owner;
            if (actor->type != 0x18)
                break;
            if (t3dIsActorInvisible(actor))
                break;
            level = _t3dGetSpriteIndexForActor(s_pCurrWorld, actor, &s_pCurrCamera->position.x);
            /* the level left in this place, not the one just found */
            sprite = (int*)actor->sprites[s_aSavedActors[s_iNumSavedActors].level];
            switch (*sprite) {
            case 0:                         /* the empty object */
            case 0x08:                      /* a blit sprite */
            case 0x0a:                      /* a 2D sprite */
            case 0x0c:                      /* a 3D sprite */
            case 0x14:                      /* a hierarchical sprite */
                if (s_iNumSavedActors < 15000) {
                    s_aSavedActors[s_iNumSavedActors].entry = entry;
                    s_aSavedActors[s_iNumSavedActors].number = actor->number;
                    s_aSavedActors[s_iNumSavedActors].level = level;
                    s_aSavedActors[s_iNumSavedActors].sprite = sprite;
                    s_iNumSavedActors++;
                }
                break;
            case 0x48:                      /* a DM sprite */
                if (s_iNumSavedDMActors < 5000) {
                    s_aSavedDMActors[s_iNumSavedDMActors].entry = entry;
                    s_aSavedDMActors[s_iNumSavedDMActors].number = actor->number;
                    s_aSavedDMActors[s_iNumSavedDMActors].level = level;
                    s_aSavedDMActors[s_iNumSavedDMActors].sprite = sprite;
                    s_iNumSavedDMActors++;
                }
                break;
            }
        }
        break;
    }
    }
}
