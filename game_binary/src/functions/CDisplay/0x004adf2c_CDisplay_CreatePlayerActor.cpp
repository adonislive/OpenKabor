#include <string.h>  // strcpy, strlen, strcat, strncmp (the real C runtime header)
extern char g_0x00798784[];   // g_ZoneInfo (EQMisc.h)
#include "Packets.h"   // GAMEZONEINFO (g_ZoneInfo)
#include "rdplib.h"   // g_world / g_rdp (rdplib's globals block)
extern int g_0x007b9648; // ZoneID
#include "EQHSprite.h"
// 0x004adf2c CDisplay::CreatePlayerActor(EQPlayer*) [real_cpp reconstruction]
// thiscall this=CDisplay, param=EQPlayer* player, RET 4, __EH_prolog (guarded new ActorInfo)

#include "CDisplay.h"
#include "EQPlayer.h"
#include "EQMisc.h"   // strncpy_terminated 0x004ef43b
#include "EQPMInfo.h"
#include "EQGfx_Dx8.h"   // t3dGetPointerFromDictionary, t3dGetRegionFromWorldAndXYZ, t3dComputeActorDefinitionBoundingRadius, ...

// ---- data globals ----
struct EQHSprite_l { int get_object(char*); };   // 0x004eec80
extern "C" EQHSprite_l* g_0x007f94a8;   // pinstEQHSprite
extern "C" int   g_0x007952fc;   // g_world (rdplib.h; its globals block says why the type stays)



// ---- function-pointer globals ----

// ---- direct-call externs ----
extern "C" int   send_message(int,int,char*,int,int);   // 0x0054e51a; send_message
int __cdecl IsBoat(EQPlayer* entity);   // definer's C++ declaration; 0x004f30be
void* __cdecl r3dCreateActorEx(int graphicsContext, int actorDefId, int flags, float* position, void* collisionInfo, int param6, float param7, float boundingRadius, int param9, int param10, EQPlayer* entityPtr);   // r3dCreateActorEx -- the definer's C++ declaration (was extern "C" int (int,int,int,float*,int*,int,float,float,int,int,EQPlayer*)) // 0x0049ef83
int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10
int ExecuteCmd(int nCmd, int Down, int keyId);   // ExecuteCmd -- the definer's C++ declaration (was extern "C" int (int,int,int)) // 0x0054050c


struct ActorInfo;
struct ActorInfo {
    char pad[0x3b4];
    ~ActorInfo();
};
struct ActorNode : ActorInfo {   // the definer's class (??0ActorNode@@QAE@PADHH@Z, 0x004eeba9)
    ActorNode(char* name, int arg2, int arg3);
};



// 0x004adf2c
void CDisplay::CreatePlayerActor(EQPlayer* player)
{
    union AdrM { int adr; float m14; };
    struct AS { AdrM u; float scale; };
    AS s;
    s.u.adr = 0;
    char actorTagAndName[2][0x40];   // [0]: the actor tag GetNearestActorTag picks (copied to ActorInfo->ActorDef); [1]: a copy of the player's name, not read again here

    float mv[9];
    float finalScale;

    if (player == 0) return;
    if (this->WorldDisplayStarted != 0) {
        unsigned short race = player->Race;
        if (race == 0x8f || race == 0x8e) {   // a race id without a client text (GetRaceDesc names none): stays a number
            int gidx = (race == 0x8f) + 7;   // a race id without a client text (GetRaceDesc names none): stays a number
            g_pDisplay->GetNearestActorTag(actorTagAndName[0], (void*)(gidx), player); // 0x004aa727
            strncpy_terminated(player->ActorInfo->ActorDef, actorTagAndName[0], 0x1d);   // 0x004ef43b
            goto after_swap;
        }
        else if (race == RACE_ELEMENTAL && this->LuclinModelsEnabled != 0) {
            switch ((char)player->Texture) {
            case 0:  player->Race = RACE_EARTH_ELEMENTAL; break;
            case 1:  player->Race = RACE_FIRE_ELEMENTAL; break;
            case 2:  player->Race = RACE_WATER_ELEMENTAL; break;
            default: player->Race = RACE_AIR_ELEMENTAL; break;
            }
            player->GetActorTag(player->ActorInfo->ActorDef); // 0x0050845d
            strcat(player->ActorInfo->ActorDef, "_ACTORDEF");  // 0x005c63d0; 0x005fc574
            s.u.adr = t3dGetPointerFromDictionary(this->World, player->ActorInfo->ActorDef);   // 0x007f9a24
            if (s.u.adr == 0) {
                player->Race = RACE_ELEMENTAL;
                player->GetActorTag(player->ActorInfo->ActorDef); // 0x0050845d
                strcat(player->ActorInfo->ActorDef, "_ACTORDEF");  // 0x005c63d0; 0x005fc574
            } else {
                player->HeadTexture = 0;
                player->Texture = 0;
            }
        after_swap:
            if (s.u.adr != 0) goto have_def;
        }
        else if (player->Race == RACE_DOPPLEGANGER && StartWorldDisplayZoneIndex == 0xa3) {   // 0x007b9648
            player->SetToRandomRace(); // 0x005200da
        }

        s.u.adr = t3dGetPointerFromDictionary(this->World, player->ActorInfo->ActorDef);   // 0x007f9a24
        if (s.u.adr == 0) {
            if (player->Gender == GENDER_FEMALE) strcpy(player->ActorInfo->ActorDef, "HUF_ACTORDEF");  // 0x005c63c0; 0x00604e90
            else                     strcpy(player->ActorInfo->ActorDef, "HUM_ACTORDEF");  // 0x005c63c0; 0x00604e80
            s.u.adr = t3dGetPointerFromDictionary(this->World, player->ActorInfo->ActorDef);   // 0x007f9a24
            if (s.u.adr == 0) {
                fdebug("mySpriteDef is STILL NULL (CreatePlayerActor) actor_tag = %s (%s) \n", player->ActorInfo->ActorDef, player->Name);   // 0x00564b10; 0x00604e3c
                ExecuteCmd(0xca, 0, 0);   // 0x0054050c
                return;
            }
        }
    have_def:
        float xyz[7];
        float m[3];
        xyz[0] = player->Y;
        xyz[1] = player->X;
        xyz[2] = player->Z;
        xyz[3] = player->Heading;
        xyz[4] = player->ViewActorPitch;
        xyz[5] = 0.0f;
        if (t3dGetRegionFromWorldAndXYZ(this->World, xyz) == 0) {   // 0x007f9a2c
            xyz[2] = xyz[2] + 2.0f;
            if (t3dGetRegionFromWorldAndXYZ(this->World, xyz) == 0) {   // 0x007f9a2c
                xyz[2] = xyz[2] + 2.0f;
                if (t3dGetRegionFromWorldAndXYZ(this->World, xyz) == 0) {   // 0x007f9a2c
                    xyz[2] = xyz[2] + 2.0f;
                    if (t3dGetRegionFromWorldAndXYZ(this->World, xyz) == 0) {   // 0x007f9a2c
                        xyz[2] = xyz[2] + 2.0f;
                        if (t3dGetRegionFromWorldAndXYZ(this->World, xyz) == 0) {   // 0x007f9a2c
                            if (player->Type == 2) {
                                int len = strlen(g_pSelf->Name);  // 0x005c69d0
                                strcpy(actorTagAndName[1], player->Name);  // 0x005c63c0
                                if (strncmp(g_pSelf->Name, player->Name, len - 1) == 0) {  // 0x005c87b0
                                    short myCorpseId[2];   // message 0x4221 (Mac's MSG_UPDATE_MYCORPSE, Server utils\structs\opcodes.h): the 2-byte spawn id of this player's own corpse, sent from [1]. No record in Server, Zeal or MMOBUGS (checked), so it stays a short
                                    myCorpseId[1] = player->SpawnId;
                                    send_message((int)&g_world, 0x4221, (char*)&myCorpseId[1], 2, 1);   // 0x0054e51a; an opcode nothing names (not the Server, ShowEQ or Zeal) and our code gives no meaning: stays a number
                                }
                            }
                            xyz[0] = g_ZoneInfo.SafeCoordsY;   // 0x0079896C
                            xyz[1] = g_ZoneInfo.SafeCoordsX;   // 0x00798970
                            xyz[2] = g_ZoneInfo.SafeCoordsZ;   // 0x00798974
                        }
                    }
                }
            }
            player->Y = xyz[0];
            player->X = xyz[1];
            player->Z = xyz[2];
        }

        s.scale = 0.0f;
        t3dComputeActorDefinitionBoundingRadius(s.u.adr, &s.scale);   // 0x007f97dc
        if (s.scale >= 1.0f) {
            if (player->BodyType != 0) goto sw_head;   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            goto sw_head;
        } else {
            s.scale = 1.0f;
        }
    sw_head:

        switch (player->Race) {   // race ids; the cases without a client text (GetRaceDesc names none) stay numbers
        case RACE_EVIL_EYE:
        case RACE_BEETLE:
        case RACE_GASBAG:
        case RACE_GIANT_BAT:
        case RACE_GIANT_SPIDER:
        case RACE_MIMIC:
        case RACE_SPHINX:
        case RACE_CLOCKWORK_GNOME:
        case RACE_DERVISH:
        case RACE_WASP:
        case RACE_HARPIE:
        case RACE_FAY_DRAKE:
        case 0x8cd:
        case 0x8ce:
        case 0x8cf:
        case 0x8d0:
        case 0x8d1:
            s.scale = s.scale + s.scale;
            break;
        case RACE_GELATINOUS_CUBE:
        case RACE_PEGASUS:
        case RACE_COLD_SPECTRE:
        case RACE_FROST_GIANT:
        case RACE_STORM_GIANT:
            s.scale *= 3.0f;
            break;
        case RACE_IMP:  s.scale = 10.5f;  break;
        case RACE_LAVA_DRAGON:  s.scale = 116.3f; break;
        case RACE_WILL_O_WISP:  s.scale = 20.0f;  break;
        case RACE_SHIP:
            if (player->ActorInfo->Unknown270 == 1) s.scale = s.scale + s.scale;
            break;
        case RACE_BIXIE:  s.scale *= 5.0f; break;
        case RACE_SPECTRE:  s.scale = 10.1f;  break;
        case RACE_DRAKE:  s.scale = 16.5f;  break;
        case RACE_ALLIGATOR:  s.scale = 6.35f;  break;
        case RACE_DRIXIE:  s.scale = 40.0f;  break;
        case RACE_COLDAIN:  s.scale = 3.0f;   break;
        case 0x102: s.scale *= 2.2f; break;
        }

        if ((g_0x007f94a8 == 0 || ((EQHSprite*)(g_0x007f94a8))->get_object(player->ActorInfo->ActorDef) == 0)) { // 0x004eec80
            int v = t3dGetActorDefinitionDefaultInstance(s.u.adr);   // 0x007f99bc
            if (v != 0) {
                int sprite = t3dGetActorSprite(v, 0, 0);   // 0x007f99cc
                if (t3dIsHierarchicalSpriteValid(sprite) != 0) {   // 0x007f9a78
                    int hsd = t3dGetHierarchicalSpriteDefinition(sprite);   // 0x007f9a10
                    t3dSetHierarchicalSpriteDefinitionBoundingRadius(hsd, s.scale);   // 0x007f9b38
                }
            }
        }

        finalScale = (float)(player->ModelHeightOffset * 0.5f);
        int collisionDefault = 0x2e;
        int* collisionInfo;
        if (player->Type == 1) {
            finalScale = finalScale * 0.35f;
            if (player->Race == RACE_GELATINOUS_CUBE) finalScale = finalScale * 0.9f;
            IsBoat(player);   // 0x004f30be
            if (finalScale < 1.5f) finalScale = 1.5f;
            if (player->LegalPlayerRace(-1) != 0) finalScale = 1.2f; // 0x0050bd9d
        } else {
            switch (player->Race) {
            case RACE_DWARF:
            case RACE_HALFLING: finalScale = finalScale * 1.5f; break;
            case RACE_TROLL:   finalScale = finalScale * 0.9f; break;
            case RACE_OGRE: finalScale = finalScale * 0.8f; break;
            case RACE_GNOME: finalScale = finalScale + finalScale; break;
            }
        }

        unsigned short r4 = player->Race;
        if (r4 == RACE_HORSE) finalScale = finalScale + finalScale;
        if (r4 < 0x8cd && player->BodyType < 0x41) {   // a body type without a client text (GetBodyTypeDesc names none): stays a number
            if (r4 == RACE_SHIP || r4 == RACE_BOAT || r4 == RACE_LAUNCH || r4 == RACE_GHOST_SHIP)
                collisionInfo = &collisionDefault;
            else
                collisionInfo = (int*)t3dCreateSphere(finalScale);   // 0x007f98d8
        } else {
            collisionInfo = 0;
        }

        this->NearbyActorsTime = 0;
        int inst = ((int (__cdecl*)(int,int,int,float*,int*,int,float,float,int,int,EQPlayer*))r3dCreateActorEx)(this->World, s.u.adr, 0, xyz, collisionInfo, 0,   // 0x0049ef83 (called in this file's own form)
                                1.0f, s.scale, 0, 0, player);
        player->ActorInfo->ActorInstance = (void*)(inst);
        if (collisionInfo != 0 && collisionInfo != &collisionDefault)
            t3dDestroySphere((int)collisionInfo);   // 0x007f9968

        if ((int)player->ActorInfo->ActorInstance != 0) {
            unsigned short r5 = player->Race;
            if (r5 >= 0x8cd ||
                (r5 != RACE_BOAT && r5 != 0x8e && r5 != 0x8f && r5 != RACE_LAUNCH && r5 != RACE_GHOST_SHIP && r5 < 0x14b)) {   // a race id without a client text (GetRaceDesc names none): stays a number
                if (passed_tutorial != 0)
                    SetViewActor((int)g_pSelf->ActorInfo->ActorInstance); // 0x004ac9f7
                player->ActorInfo->ModelInfo = (void*)(dupActorHierarchicalSprite((int)player->ActorInfo->ActorInstance)); // 0x004b0562
                if (g_0x007f94a8 != 0)
                    player->ActorInfo->Prototype = (void*)(((EQHSprite*)(g_0x007f94a8))->get_object(player->ActorInfo->ActorDef)); // 0x004eec80
                else
                    player->ActorInfo->Prototype = (void*)(0);
                if ((int)player->ActorInfo->Prototype == 0) {
                    player->ActorInfo->Prototype = (void*)((int)(new ActorNode(player->ActorInfo->ActorDef, (int)player->ActorInfo->ActorInstance, (int)(player)))   /* 0x004eeba9 */);
                }
                UpdateDAGPointers(player); // 0x004aebae

                {
                int r6 = player->Race;
                switch (r6) {
                case RACE_DRAKE:
                {
                    float mT;
                    if ((int)player->ActorInfo->DagRightPoint != 0 && (int)player->ActorInfo->DagLeftPoint != 0) {
                        int dTmpB = t3dGetDagTrack((int)player->ActorInfo->DagLeftPoint);   // 0x007f9a00
                        int nodeShield = t3dGetTrackDefinition(dTmpB);   // 0x007f9a40
                        int nodeLeft   = t3dGetTrackDefinition(t3dGetDagTrack((int)player->ActorInfo->DagRightPoint));   // 0x007f9a40, 0x007f9a00
                        t3dGetTrackDefinitionTransformation(nodeLeft,   0, &mT, &m[2], &m[1], &s.u.m14, &mv[6]);   // 0x007f9a44
                        t3dGetTrackDefinitionTransformation(nodeShield, 0, &mT, &m[2], &m[0], &s.u.m14, &mv[6]);   // 0x007f9a44
                        if (m[1] == 0.0f)
                            t3dSetTrackDefinitionTransformation(nodeLeft,   0, xyz[10], m[2], 112.0f, s.u.m14, &mv[6]);   // 0x007f9ba8
                        if (m[0] == 0.0f)
                            t3dSetTrackDefinitionTransformation(nodeShield, 0, xyz[10], m[2], 112.0f, s.u.m14, &mv[6]);   // 0x007f9ba8
                    }
                }
                    break;
                case RACE_BARBARIAN: case RACE_DWARF: case RACE_TROLL: case RACE_OGRE: case RACE_HALFLING:
                {
                    if ((int)player->ActorInfo->DagRightPoint != 0) {
                      int dagS = (int)player->ActorInfo->DagLeftPoint;
                      if (dagS != 0) {
                        int dTmpA = t3dGetDagTrack(dagS);   // 0x007f9a00
                        int nodeShield = t3dGetTrackDefinition(dTmpA);   // 0x007f9a40
                        int nodeLeft   = t3dGetTrackDefinition(t3dGetDagTrack((int)player->ActorInfo->DagRightPoint));   // 0x007f9a40, 0x007f9a00
                        float amt;
                        t3dGetTrackDefinitionTransformation(nodeLeft,   0, &amt, &mv[5], &mv[4], &m[0], &mv[0]);   // 0x007f9a44
                        t3dGetTrackDefinitionTransformation(nodeShield, 0, &mv[3], &m[1], &s.u.m14, &m[2], &mv[6]);   // 0x007f9a44
                        if (player->Race == RACE_DWARF) {
                            amt = (player->Gender == GENDER_MALE) ? 1.0f : 1.2f;
                            t3dSetTrackDefinitionTransformation(nodeLeft,   0, amt, mv[5], mv[4], m[0], &mv[0]);   // 0x007f9ba8
                            t3dSetTrackDefinitionTransformation(nodeShield, 0, amt, m[1], s.u.m14, m[2], &mv[6]);   // 0x007f9ba8
                        } else {
                            t3dSetTrackDefinitionTransformation(nodeShield, 0, amt, m[1], s.u.m14, m[2], &mv[6]);   // 0x007f9ba8
                        }
                      }
                    }
                }
                    break;
                }

                }

                UpdateNameSprite(player); // 0x004b0b8c
                if (this->InfravisionOn != 0)
                    SetPlayerConstantAmbient(player, (T3D_RGB*)&InfravisionRed); // 0x004b1596
                if (player->Type == 0)
                    ChangeLight(player); // 0x004af2a3
            }
        }
        // region A: s.scale / location / animation track
        {
            EQPMInfo* a = ((EQPMInfo*)player->ActorInfo);
            if ((int)a->ActorInstance != 0) {
                if (player->Type == 1) t3dSetActorScaleFactor((int)a->ActorInstance, a->ScaleFactor, 0);   // 0x007f9ac8
                else                   t3dSetActorScaleFactor((int)a->ActorInstance, a->ScaleFactor, 1);   // 0x007f9ac8
                t3dSetActorLocation(this->World, (int)player->ActorInfo->ActorInstance, xyz);   // 0x007f9ac4
                if (player->Type < 2 && player->StandingState != 0x73) {
                    if (player->StandingState != 0x69) {
                        if (player->StandingState != 0x6e)
                            { (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(player, 0x20, 0, 0, 1.0f, 1); goto ss_done; }   // 0x004d933a (overload selected, then re-typed: the caller's types kept)
                        else
                            { (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(player, 0x21, 1, 0, 1.0f, 1); goto ss_done; }   // 0x004d933a (overload selected, then re-typed: the caller's types kept)
                    } else {
                        (this->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(player, 0x24, 1, 0, 1.0f, 1); goto ss_done;   // 0x004d933a (overload selected, then re-typed: the caller's types kept)
                    }
                    ss_done: ;
                } else {
                    int saved = player->ActorInfo->Sounds[11];
                    player->ActorInfo->Sounds[11] = 0;
                    ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(player, 0x10, 1, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's types kept)
                    player->ActorInfo->Sounds[11] = saved;
                }
            }
        }
    }

    // region B: always (also reached when Unknown2CA4 == 0)
    {
        EQPMInfo* a = ((EQPMInfo*)player->ActorInfo);
        if ((int)a->ActorInstance != 0) {
            t3dSetActorUserData((int)a->ActorInstance, (int)player);   // 0x007f9ad4
            if (player->BodyType >= 0x41)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                t3dSetActorInvisible((int)player->ActorInfo->ActorInstance, 1);   // 0x007f9ac0
            if (this->InfravisionOn != 0) {
                int bt = player->BodyType;
                if (bt != 8 && bt != BODYTYPE_UNDEAD && bt != BODYTYPE_CONSTRUCT && bt != BODYTYPE_VAMPYRE)   // a body type without a client text (GetBodyTypeDesc names none): stays a number
                    SetPlayerConstantAmbient(player, (T3D_RGB*)&InfravisionRed); // 0x004b1596
            }
            player->SetAnimVariation();
            player->SetDefaultFacialFeaturesByFace(-1, 0, 0); // 0x005204ee
            UpdateAppearance(player); // 0x004a0233
            if (((EQPMInfo*)player->ActorInfo) != 0) {
                int ai = (int)player->ActorInfo->Prototype;
                if (ai != 0 && *(char*)(ai + 0x3b0) == 1) {
                    // CameraHeightOffset saved and restored as an int on purpose (measured): with float saved = ... / = saved the code differs
                    int saved;
                    saved = *(int*)&player->CameraHeightOffset + (int)((char*)&saved - (char*)&saved);   // int move on purpose (measured): the float form changes the code
                    switch (player->Race) {
                    case RACE_HALF_ELF:
                        if (player->Height == 5.5f) player->ChangeHeight(5.3f); // 0x0050c160
                        break;
                    case RACE_TROLL:
                        if (player->Height == 8.0f) player->ChangeHeight(7.5f); // 0x0050c160
                        break;
                    case RACE_OGRE:
                        if (player->Height == 9.0f) player->ChangeHeight(8.8f); // 0x0050c160
                        break;
                    case RACE_IKSAR:
                        if (player->Height == 6.0f) player->ChangeHeight(6.5f); // 0x0050c160
                        break;
                    }
                    *(int*)&player->CameraHeightOffset = saved;   // int move on purpose (measured): the float form changes the code
                }
            }
        }
    }
    SetPlayerPitchType(player); // 0x004a2cdd
}
