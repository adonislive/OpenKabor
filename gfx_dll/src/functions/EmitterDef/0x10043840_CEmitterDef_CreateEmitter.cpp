/* 0x10043840 CEmitterDef::CreateEmitter: makes an emitter of this definition and puts it first in the definition's list. Gives how
   many milliseconds it and its particles last (0 also when it makes none, or when that is more than 600 seconds), 0 without an
   emitter when density is 0 or less, -1 when there is no memory for it or its particles (new and malloc).
   tag: for t3dParticleSystemDestroyTaggedEmitters; place: where it is in the world; actor, dag: the object it follows and the part of
   that; *out: the emitter, NULL when there is none; duration: milliseconds, 0 or less: the definition's own time (a definition
   whose duration is below 0 always lasts that long, without the minus, whatever is given here);
   density: the share of the definition's particles that are made, but at the beginning at least 16, if it has as many; strength: how
   strongly they are drawn (1.0: as the definition says).
   What the source has to keep for the same code: g_longestLife as a constant of the file (with a literal the compiler
   works out the 0.0 cases beforehand), life as one expression, steps used in both arms, stepCount read at each use, the two notFirst lines. */
// COMPILE_FLAGS: /O2
#include <stdio.h>
#include "EmitterDef.h"

__inline void notFirst(void) { }
extern void notFirst(void);

extern "C" int __cdecl stfdebug(const char* format, ...);     /* 0x10080f60 */

extern const float g_longestLife;                          /* 0x100c7450, in front of the vtable: in EmitterDef_data3.cpp; name ours */

int CEmitterDef::CreateEmitter(unsigned long tag, int duration, float density, float strength, T3D_XYZ place, T3D_ACTORINSTANCE* actor,
                               T3D_DAG* dag, void** out)
{
    SEmitterDefData* data;
    CEmitter* emitter;
    int begin;
    int step;
    int room;
    int steps;
    float rate;
    float time;
    float left;
    float life;

    *out = NULL;
    if (density <= 0.0f)
        return 0;
    data = this->data;
    begin = (int)(data->beginCount * density);
    if (begin < 16) {
        begin = 16;
        if (data->beginCount < begin)
            begin = data->beginCount;
    }
    if (data->stepCount >= 16) {
        step = (int)(data->stepCount * density);
        rate = data->stepRate;
    } else {
        step = data->stepCount;
        rate = density * data->stepRate;
    }
    if (data->duration < 0.0f)
        time = -data->duration;
    else if (duration <= 0)
        time = data->duration;
    else
        time = duration * 0.001f;
    left = time - data->startDelay;
    if (left < 0.0f) {
        room = 0;
    } else {
        if (data->particleLife >= 0.0f && data->particleLife < left) {
            steps = (int)(rate * data->particleLife);

            if (begin <= step)
                room = (steps + 1) * step;
            else
                room = steps * step + begin;
        } else {
            steps = (int)(left * rate);
            room = steps * step + begin;
        }
        if (room > 100000)
            room = 100000;
    }
    life = room == 0 ? 0.0f
        : data->particleLife < 0.0f ? time
        : step > 0 && rate > 0.0f ? (int)(left * rate) / rate + data->particleLife + data->startDelay
        : begin > 0 ? data->particleLife + data->startDelay
        : 0.0f;
    if (life > g_longestLife)
        life = 0.0f;
    emitter = new CEmitter(tag, room, begin, step, rate, time, strength, place, actor, dag);
    if (emitter == NULL) {
        stfdebug("CEmitter construction failed.\n");
        return -1;
    }
    if (!emitter->boIsValid()) {
        stfdebug("Constructed invalid CEmitter object.\n");
        delete emitter;
        return -1;
    }
    emitter->next = emitters;
    emitters = emitter;
    *out = emitter;
    return (int)(life * 1000.0f);
}
