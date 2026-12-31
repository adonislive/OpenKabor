/* 0x100437d0 CEmitterDef::CEmitterDef: an emitter definition without data. */
#include <stdio.h>
#include "EmitterDef.h"

CEmitterDef::CEmitterDef()
{
    emitters = NULL;
    data = NULL;
    texture = NULL;
    firstVertex = 0;
    triangleCount = 0;
    usable = true;
}

inline CEmitterDef::~CEmitterDef()      /* 0x100437f0, made along with the constructor */
{
    CEmitter* emitter = emitters;

    while (emitter) {
        CEmitter* next = emitter->next;

        delete emitter;
        emitter = next;
    }
}
