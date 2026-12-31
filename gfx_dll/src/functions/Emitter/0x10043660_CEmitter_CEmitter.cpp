/* 0x10043660 CEmitter::CEmitter: sets up an emitter that has made no particles yet; CParticleSystem::ProcessFrame 0x10055ef0 makes them.
   room: for how many particles at once; begin: how many it makes when it begins; step, rate: how many in each step after that, and how
   many steps a second; time: how long it lasts, in seconds; strength: how strongly they are drawn (1.0: as the definition says);
   place: where it is in the world; actor, dag: the object it follows and the part of that. A distant emitter makes only a share of its
   particles; minBeginShare and minStepShare are the smallest such shares, worked out so that about 16 are left. Without memory for the
   particles only valid (false) and firstParticle (NULL) are set. */
#include <stdio.h>
#include <stdlib.h>
#include "Emitter.h"

extern "C" int __cdecl stfdebug(const char* format, ...);     /* 0x10080f60 */

CEmitter::CEmitter(unsigned long tag, int room, int begin, int step, float rate, float time, float strength, T3D_XYZ place,
                   T3D_ACTORINSTANCE* actor, T3D_DAG* dag)
{
    int most;

    valid = false;
    firstParticle = (EmitterParticle*)malloc((room + 1) * sizeof(EmitterParticle));
    if (firstParticle == NULL) {
        stfdebug("Error allocating particle ring buffer.\n");
        return;
    }
    lastParticle = firstParticle + room;
    oldestParticle = firstParticle;
    nextParticle = firstParticle;
    next = NULL;
    this->tag = tag;
    this->room = room;
    stepsDone = -1;
    madeCount = 0;
    beginCount = begin;
    stepCount = step;
    stepRate = rate;
    duration = time;
    timeLeft = time;
    this->strength = strength;
    this->position = place;
    axisZ.x = 0.0f;
    axisZ.y = 0.0f;
    axisZ.z = 1.0f;
    axisX.x = 1.0f;
    axisX.y = 0.0f;
    axisX.z = 0.0f;
    axisY.x = 0.0f;
    axisY.y = 1.0f;
    axisY.z = 0.0f;
    this->actor = actor;
    this->dag = dag;
    if (begin > 16)
        minBeginShare = 16.0f / begin;
    else
        minBeginShare = 1.0f;
    most = begin > step ? room - begin + step : room;

    if (most > 16)
        minStepShare = 16.0f / most;
    else
        minStepShare = 1.0f;
    valid = true;
}

inline CEmitter::~CEmitter()            /* 0x10043790 */
{
    if (firstParticle) {
        free(firstParticle);
        firstParticle = NULL;
    }
}
