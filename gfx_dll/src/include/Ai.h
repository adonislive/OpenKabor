/* Ai.h -- AIs: a tag in the dictionary of the world with a callback (type 0x1a). "Ai" is a hint from the Mac client's file list
   (SRC/database/Ai.c); nothing in this DLL names the file. The meanings come from the exported functions that use a field. */
#ifndef AI_H
#define AI_H

#include "Object.h"

typedef struct AI {                         /* t3dDefineAI 0x1000e710; our name */
    int type;                               /* 0x00 always 0x1a */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary */
    AICallback callback;                    /* 0x10 an actor definition in a world file that names this AI gets it as its own callback
                                               (0x1002d930), so it has the type of that one */
} AI;

int __cdecl _t3dAddItemToList(T3D_WORLD* world, void* item);                       /* 0x1001b540 */
int __cdecl _t3dRemoveItemFromList(T3D_WORLD* world, void* item);                  /* 0x1001bc40 */

#endif
