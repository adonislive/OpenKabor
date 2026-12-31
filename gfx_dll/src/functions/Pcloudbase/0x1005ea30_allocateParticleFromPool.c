// COMPILE_FLAGS: /O2
/* 0x1005ea30 allocateParticleFromPool (our name): takes the first free particle and puts it at the front of the live list; gives its number,
   or -1 when none is free. */
#include "Pcloudbase.h"

int __cdecl allocateParticleFromPool(T3D_PARTICLECLOUDINSTANCE_BASE* cloud)
{
    int index;
    int head;

    index = cloud->freeHead;
    head = cloud->liveHead;
    if (index != -1) {
        cloud->liveCount++;
        cloud->freeHead = cloud->particles[index].next;
        cloud->particles[index].next = head;
        cloud->particles[index].prev = -1;
        if (head != -1)
            cloud->particles[head].prev = index;
        cloud->liveHead = index;
    }
    return index;
}
