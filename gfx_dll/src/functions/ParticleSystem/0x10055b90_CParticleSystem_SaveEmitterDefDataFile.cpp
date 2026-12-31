/* 0x10055b90 CParticleSystem::SaveEmitterDefDataFile (named after the export t3dParticleSystemSaveEmitterDefDataFile, which calls it):
   writes the emitter definitions to a file. Gives 0, -1 when it can't.
   The DLL's own mistake: when writing fails the file stays open. */
// COMPILE_FLAGS: /O2
#include "ParticleSystem.h"

int CParticleSystem::SaveEmitterDefDataFile(char* file)
{
    int result = -1;
    FILE* fp;

    if ((fp = fopen(file, "wb")) != NULL) {
        if (fwrite(FILE_IDENTIFICATION, 4, 1, fp) != 1)   /* 0x100c7570 */
            stfdebug("Error writing emitter definition data file\n");
        else if (fwrite(FILE_CURRENT_VERSION, 4, 1, fp) != 1)   /* 0x100c7574 */
            stfdebug("Error writing emitter definition data file\n");
        else if (fwrite(emitterDefData, sizeof(SEmitterDefData), emitterDefCount, fp) != (unsigned int)emitterDefCount)
            stfdebug("Error writing emitter definition data file\n");
        else {
            fclose(fp);
            result = 0;
        }
    }
    else
        stfdebug("Error opening %s to write\n", file);
    return result;
}
