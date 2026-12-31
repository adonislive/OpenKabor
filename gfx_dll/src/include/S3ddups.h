/* S3ddups.h -- leaves out actors that stand in the same place twice. "S3ddups" is a hint from the Mac client's file list
   (SRC/database/S3ddups.cpp); nothing in this DLL names the file. */
#ifndef S3DDUPS_H
#define S3DDUPS_H

#include "Xtree.h"
#include <set>

struct S3D_ACTOR_DUP {                      /* where an actor stands; its name is the Mac and PPC clients', those of the fields are ours */
    float x, y, z;                          /* +0x00, +0x04, +0x08 */
    float heading, pitch, roll;             /* +0x0C, +0x10, +0x14: 512 to the circle, as in Zoneapi.h's location */
    int regionNumber;                       /* +0x18: the region it is in; not compared */

    /* Meant to put the places in an order, but it goes on to the next number also when this one is the larger. So of two places each can be
       "smaller" than the other, one by its heading and the other by its x. The set then looks for a place on another way than it was put in,
       doesn't find it, and that duplicate stays: the DLL's own mistake. */
    bool operator<(const S3D_ACTOR_DUP& other) const                                           /* 0x100201e0 */
    {
        if (heading < other.heading)
            return true;
        if (pitch < other.pitch)
            return true;
        if (roll < other.roll)
            return true;
        if (x < other.x)
            return true;
        if (y < other.y)
            return true;
        if (z < other.z)
            return true;
        return false;
    }
};

typedef std::set<S3D_ACTOR_DUP> ActorDupSet;

/* The two variables' names, pDupSet and DupCount, are the Mac client's. They are "static" in the files that use them: the DLL's code
   is that of variables private to one file (read into a register of their own first). That file is three of ours, one for each function,
   and the variables are the same two places in all of them. */

#endif
