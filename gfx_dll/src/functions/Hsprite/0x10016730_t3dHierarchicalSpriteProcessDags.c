/* 0x10016730 _t3dHierarchicalSpriteProcessDags: moves the track of one part on to the time `now`, works out the frame it shows (between
   two frames of the track, and during a fade between that and the same of the track it fades to) and its turn, size and place in the
   sprite, and goes on with a hierarchical sprite on the part and with the parts that hang on it. `place`, `rotation` and `scale` are
   those of the part above. With `stopped` not 0 the track stands still. During a fade it always does, and the track it fades to moves on
   even with `stopped`; when the time of the fade is over, that one takes its place. A speed of 0 counts as backwards here. A scale that
   comes out as 0 becomes 1, so such a part is not hidden. A dynamic part keeps its own frame, but its scale is multiplied by that of the
   part above at each call: if that is not 1 and the caller does not set the frame anew each time, the part grows or shrinks each time:
   the DLL's own mistake. */
#include <windows.h>
#include "Hsprite.h"

static __inline void unpackFrame(S3D_PFRAMETRANSFORM* from, T3D_FRAMETRANSFORM* to)
{
    to->rotation.w = from->rotation[0];
    to->rotation.w *= 1.0f / 16384.0f;
    to->rotation.x = from->rotation[1];
    to->rotation.x *= 1.0f / 16384.0f;
    to->rotation.y = from->rotation[2];
    to->rotation.y *= 1.0f / 16384.0f;
    to->rotation.z = from->rotation[3];
    to->rotation.z *= 1.0f / 16384.0f;
    to->position.x = from->position[0];
    to->position.x *= 1.0f / 256.0f;
    to->position.y = from->position[1];
    to->position.y *= 1.0f / 256.0f;
    to->position.z = from->position[2];
    to->position.z *= 1.0f / 256.0f;
    to->scale = from->scale;
    to->scale *= 1.0f / 256.0f;
}

static __inline void mixVectors(T3D_XYZ* a, T3D_XYZ* b, float part, T3D_XYZ* to)
{
    if (a->x == b->x && a->y == b->y && a->z == b->z)
        *to = *a;
    else {
        to->x = (b->x - a->x) * part + a->x;
        to->y = (b->y - a->y) * part + a->y;
        to->z = (b->z - a->z) * part + a->z;
    }
}

static __inline void mixFloats(float a, float b, float part, float* to)
{
    if (a == b)
        *to = a;
    else
        *to = (b - a) * part + a;
}

#define MIX_FRAMES(A, B, PART, TO)                                              \
    mixVectors(&(A).position, &(B).position, PART, &(TO).position);             \
    mixFloats((A).scale, (B).scale, PART, &(TO).scale);                         \
    t3dSlerpQuaternions(&(A).rotation, &(B).rotation, PART, &(TO).rotation)

void __cdecl _t3dHierarchicalSpriteProcessDags(T3D_DAG* dag, T3D_XYZ place, T3D_QUATERNION rotation, float scale,
                                               unsigned int now, int stopped)   /* 0x10016730 */
{
    T3D_TRACKINSTANCE* track = dag->track;
    T3D_TRACKINSTANCE* next = dag->pendingTrack;
    T3D_TRACKDEFINITION* definition;
    T3D_TRACKDEFINITION* nextDefinition;
    float fade;
    float part;
    float nextPart;
    unsigned int from;
    unsigned int to;
    unsigned int nextFrom;
    unsigned int nextTo;
    T3D_FRAMETRANSFORM a;
    T3D_FRAMETRANSFORM b;
    T3D_FRAMETRANSFORM nextFrame;
    T3D_XYZ v;
    unsigned int i;
    T3D_OBJECT* object = dag->sprite;

    if (next) {
        if (dag->fadeStartTime + dag->fadeDuration <= now) {
            dag->track = next;
            track = next;
            dag->pendingTrack = 0;
            next = 0;
            dag->timing = dag->pendingTiming;
        } else {
            _t3dUpdateTrackFrame(next, &dag->pendingTiming, now);
            fade = (float)(now - dag->fadeStartTime) / dag->fadeDuration;
            nextDefinition = next->definition;
        }
    }
    definition = track->definition;
    if (!stopped && !next)
        _t3dUpdateTrackFrame(track, &dag->timing, now);
    if (dag->timing.speed > 0.0f) {
        from = dag->timing.fromFrame;
        to = dag->timing.toFrame;
    } else if (track->definition->frames) {
        from = definition->frames->numFrames - dag->timing.fromFrame - 1;
        to = definition->frames->numFrames - dag->timing.toFrame - 1;
    } else {
        from = definition->packedFrames->numFrames - dag->timing.fromFrame - 1;
        to = definition->packedFrames->numFrames - dag->timing.toFrame - 1;
    }
    part = dag->timing.interpolationValue;
    if (!dag->dynamic) {
        if (next) {
            if (dag->pendingTiming.speed > 0.0f) {
                nextFrom = dag->pendingTiming.fromFrame;
                nextTo = dag->pendingTiming.toFrame;
            } else if (next->definition->frames) {
                nextFrom = nextDefinition->frames->numFrames - dag->pendingTiming.fromFrame - 1;
                nextTo = nextDefinition->frames->numFrames - dag->pendingTiming.toFrame - 1;
            } else {
                nextFrom = nextDefinition->packedFrames->numFrames - dag->pendingTiming.fromFrame - 1;
                nextTo = nextDefinition->packedFrames->numFrames - dag->pendingTiming.toFrame - 1;
            }
            nextPart = dag->pendingTiming.interpolationValue;
            if (nextFrom == nextTo) {
                if (nextDefinition->frames)
                    nextFrame = nextDefinition->frames->frames[nextFrom];
                else
                    unpackFrame(&nextDefinition->packedFrames->frames[nextFrom], &nextFrame);
            } else if (nextDefinition->frames) {
                MIX_FRAMES(nextDefinition->frames->frames[nextFrom], nextDefinition->frames->frames[nextTo], nextPart, nextFrame);
            } else {
                unpackFrame(&nextDefinition->packedFrames->frames[nextFrom], &a);
                unpackFrame(&nextDefinition->packedFrames->frames[nextTo], &b);
                MIX_FRAMES(a, b, nextPart, nextFrame);
            }
        }
        if (from == to) {
            if (definition->frames)
                dag->frameTransform = definition->frames->frames[from];
            else
                unpackFrame(&definition->packedFrames->frames[from], &dag->frameTransform);
        } else if (definition->frames) {
            MIX_FRAMES(definition->frames->frames[from], definition->frames->frames[to], part, dag->frameTransform);
        } else {
            unpackFrame(&definition->packedFrames->frames[from], &a);
            unpackFrame(&definition->packedFrames->frames[to], &b);
            MIX_FRAMES(a, b, part, dag->frameTransform);
        }
        if (next) {
            MIX_FRAMES(dag->frameTransform, nextFrame, fade, dag->frameTransform);
        }
    }
    dag->frameTransform.scale = scale * dag->frameTransform.scale;
    if (dag->frameTransform.scale != 0.0f) {
        dag->inverseScale = 1.0f / dag->frameTransform.scale;
        dag->inverseScaleSquared = dag->inverseScale * dag->inverseScale;
    } else {
        OutputDebugString("_t3dHierarchicalSpriteProcessDags: scale is 0\n");
        dag->frameTransform.scale = 1.0f;
        dag->inverseScale = 1.0f;
        dag->inverseScaleSquared = 1.0f;
    }
    t3dRotatePointCCWAboutQuaternion(&dag->frameTransform.position, &rotation, &v);
    place.x = v.x * scale + place.x;
    place.y = v.y * scale + place.y;
    place.z = v.z * scale + place.z;
    t3dMultQuaternion(&rotation, &dag->frameTransform.rotation, &dag->rotation);
    if (object->type == 0x14)
        _t3dHierarchicalSpriteProcessDags(((T3D_HIERARCHICALSPRITEINSTANCE*)object)->dags, place, dag->rotation, dag->frameTransform.scale, now, stopped);
    t3dQuaternionToMatrix(&dag->rotation, dag->objectToWorld);
    dag->position.x = place.x;
    dag->position.y = place.y;
    dag->position.z = place.z;
    dag->objectToWorld[0][0] *= dag->frameTransform.scale;
    dag->objectToWorld[0][1] *= dag->frameTransform.scale;
    dag->objectToWorld[0][2] *= dag->frameTransform.scale;
    dag->objectToWorld[1][0] *= dag->frameTransform.scale;
    dag->objectToWorld[1][1] *= dag->frameTransform.scale;
    dag->objectToWorld[1][2] *= dag->frameTransform.scale;
    dag->objectToWorld[2][0] *= dag->frameTransform.scale;
    dag->objectToWorld[2][1] *= dag->frameTransform.scale;
    dag->objectToWorld[2][2] *= dag->frameTransform.scale;
    for (i = 0; i < dag->numSubDags; i++)
        _t3dHierarchicalSpriteProcessDags(dag->subDagList[i], place, dag->rotation, dag->frameTransform.scale, now, stopped);
}
