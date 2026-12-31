/* COMPILE_FLAGS: /O2 */
/* The actors' data: the messages their callbacks get (t3dExecuteWorldActiveAIs 0x10025c90 has one more, 0x3f). They follow each
   other. Names as in the Mac symbols, where the last three are statics of the functions that send them. */
#include "World.h"

T3D_DATATYPE _t3dgnInitInstanceMessage = 0x3E;      /* 0x100da114: an actor has been made (t3dCreateActorEx, t3dDuplicateActorEx) */
T3D_DATATYPE nInitDefinitionMessage = 0x3D;         /* 0x100da118: a definition has been made (_t3dDefineActor) */
T3D_DATATYPE nFreeDefinitionMessage = 0x41;         /* 0x100da11c: the definition goes away (t3dUndefineActor) */
T3D_DATATYPE nFreeInstanceMessage = 0x40;           /* 0x100da120: the actor goes away (t3dDestroyActor) */
