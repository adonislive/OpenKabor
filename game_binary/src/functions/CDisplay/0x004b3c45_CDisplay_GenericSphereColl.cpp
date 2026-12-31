#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // _imp__s3dCollideSphereWithWorld
// 0x004b3c45 CDisplay_GenericSphereColl
// Zeal at this address (Display::GenericSphereColl, game_structures.h:1243), Mac
// (__ZN8CDisplay17GenericSphereCollEffffffPfS0_S0_h) and PPC (GenericSphereColl__8CDisplayFffffffPfPfPfUc) name it as our
// code does. The label was s3dCollideSphereWithWorld, the library function it calls through the import slot 0x007f97f8.
// member function, ECX=this (the display)
// RET 0x28 = 10 stack params, 246 bytes

#pragma optimize("y", off)


// The collision callbacks passed below, by symbol (were raw numbers: no relocation)
int __cdecl IsActorCollidableExceptPlayers(int, int);      // 0x004b3926 (CDisplay/)
extern "C" int __cdecl ReturnZero();   // 0x00413b14 (defined in CChatWindow/0x00413b14_CChatWindow_Draw.cpp, a fold of CChatWindow::Draw)
int __cdecl ActorFilter(int);           // 0x004b37d9 (CDisplay/)
int __cdecl DefaultCollsnCallback(int*);          // 0x004b37c7 (CDisplay/)


// 0x004b3c45
bool CDisplay::GenericSphereColl(float startY, float startX, float startZ, float endY, float endX, float endZ, float* outY, float* outX, float* outZ, char collisionType)
{
    int zero = 0;

    struct StartData {
        float sourceY, sourceX, sourceZ;
        float startRotX, startRotY, startRotZ;
        int   _pad;
        char  collisionInfo[12];
    } sd;

    struct EndData {
        float targetY, targetX, targetZ;
        float collisionY, collisionX, collisionZ;
    } ed;

    bool hasCollision = true;

    if (WorldDisplayStarted != zero) {
        sd.sourceY = startY;
        sd.sourceX = startX;
        sd.sourceZ = startZ;
        sd.startRotX = 0.0f;
        sd.startRotY = 0.0f;
        sd.startRotZ = 0.0f;
        ed.targetY = endY;
        ed.targetX = endX;
        ed.targetZ = endZ;

        int actorFilter;
        if (collisionType == 2) {
            actorFilter = (int)IsActorCollidableExceptPlayers;   // 0x004b3926
        } else if (collisionType == 3) {
            actorFilter = (int)IsActorCollidableExceptPlayers;   // 0x004b3926
        } else {
            actorFilter = (int)ReturnZero;   // 0x00413b14
            if (collisionType == zero) {
                actorFilter = (int)ActorFilter;   // 0x004b37d9
            }
        }

        int result = _imp__s3dCollideSphereWithWorld(  // 0x007f97f8
            World, RenderContext, &sd.sourceY, &ed.targetY,
            *(float*)(CollisionSphere + 8),
            actorFilter, (int)DefaultCollsnCallback, zero,   // 0x004b37c7
            &ed.collisionY, (float*)sd.collisionInfo,
            (float*)&collisionType, zero
        );

        if (result == zero) {
            if (outY != (float*)zero) *outY = ed.collisionY;
            if (outX != (float*)zero) *outX = ed.collisionX;
            if (outZ != (float*)zero) *outZ = ed.collisionZ;

            if (ed.collisionY == endY && ed.collisionX == endX && ed.collisionZ == endZ) {
                hasCollision = false;
            }
        }
    }
    return hasCollision;
}

#pragma optimize("", on)
