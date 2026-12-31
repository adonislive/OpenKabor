/* 0x10055150 CParticleSystem::~CParticleSystem: frees the textures, the emitter definitions with their emitters, and their data;
   not the vertex buffer, that is for ReleaseBuffers 0x10058940. */
// COMPILE_FLAGS: /O2
#include <stdlib.h>
#include "ParticleSystem.h"

CParticleSystem::~CParticleSystem()
{
    ParticleTexture* texture = textures;
    ParticleTexture* next;
    int i;

    while (texture != NULL) {
        next = texture->next;
        if (texture->texture != NULL) {
            texture->texture->Release();
            texture->texture = NULL;
        }
        free(texture);
        texture = next;
    }
    if (emitterDefs != NULL) {
        for (i = 0; i < emitterDefCount; i++) {
            delete emitterDefs[i];
            emitterDefs[i] = NULL;
        }
    }
    if (emitterDefs != NULL) {
        free(emitterDefs);
        emitterDefs = NULL;
    }
    if (emitterDefData != NULL) {
        free(emitterDefData);
        emitterDefData = NULL;
    }
}
