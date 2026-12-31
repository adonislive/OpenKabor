#include "CDisplay.h"
#include "EQGfx_Dx8.h"   // _imp__t3dDestroyParticleCloud

// 0x004a3011 CDisplay_DeleteParticleCloudInstance
// MMOBUGS's list (EQClasses.cpp:3371, right before ProcessParticleEmitter :3374, our 0x004a3023, as here), Mac
// (__ZN8CDisplay27DeleteParticleCloudInstanceEPP25T3D_PARTICLECLOUDINSTANCE) and PPC name it; ours was DeleteActorFromDisplay.
// Its whole body destroys a particle cloud in the world (below). Caller: EQSwitch::~EQSwitch 0x00521434.

// 0x004a3011
void CDisplay::DeleteParticleCloudInstance(int actorId) { _imp__t3dDestroyParticleCloud(World, (int*)actorId); }   // 0x007f995c
