/* COMPILE_FLAGS: /O2 */
/* The world's data; data_names.csv has its address. The name is ours, after those of the actors' messages (Actor_data.c). */
#include "World.h"

T3D_DATATYPE nActiveAIMessage = 0x3F;       /* 0x100db378: the message t3dExecuteWorldActiveAIs 0x10025c90 gives the callbacks */
