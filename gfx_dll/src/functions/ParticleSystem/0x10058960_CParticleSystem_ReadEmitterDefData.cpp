/* 0x10058960 CParticleSystem::ReadEmitterDefData: reads the emitter definitions of file into a new buffer (data, count), turning the
   records of older files (no header, versions 101 to 104) into the current ones (105). Gives 0, -1 when the file can't be opened or read,
   is of another version or has no header and isn't a whole number of records of 0xC4 bytes long, and when malloc has no memory.
   T3dglob.h is not used here. The order of the last two reloads (fp, defs) goes by the compiler's numbers, which every declaration in
   front moves: with it they come out as in the DLL. If a change to a shared header swaps them again, look here first. */
// COMPILE_FLAGS: /O2
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <io.h>
#include "ParticleSystem.h"
#include "T3dglob.h"

/* the records of the older files (read by ReadEmitterDefData 0x10058960); a field is named like the current one it becomes */
struct EmitterDefDataOld {   /* the records of a file with no header, 0xC4 bytes */
    char name[0x40];
    char textureFile[0x20];
    int noDepthWrite;
    float duration;
    float startDelay;
    int shape;
    float radius;
    float offsetZ;
    float height;
    int speedKind;                      /* 1: speed and accel are along axisZ, 2 or 3: outward; speedZ is used unless it is 1 */
    float speed;
    float accel;
    float speedAround;
    float accelAround;
    float speedZ;
    float gravity;
    float drift;
    float size;
    float particleLife;
    int beginCount;
    int stepCount;
    float stepRate;
    float frameRate;
    float fadeInTime;
    float fadeOutTime;
    float growTime;
    float shrinkTime;
};

struct EmitterDefData101 {   /* version 101, 0xF0 bytes */
    char name[0x40];
    char textureFile[0x20];
    int useDagAxes;
    int noDepthWrite;
    int followEmitter;
    float duration;
    float particleLife;
    int beginCount;
    int stepCount;
    float stepRate;
    float startDelay;
    float fadeInTime;
    float fadeOutTime;
    float growTime;
    float shrinkTime;
    float fullCountDistance;
    int shape;
    float radius;
    float height;
    float offsetZ;
    float offsetX;
    float offsetY;
    float size;
    float speedZ;
    float accelZ;
    float speedX;
    float accelX;
    float speedY;
    float accelY;
    float speedOut;
    float accelOut;
    float speedAround;
    float accelAround;
    float gravity;
    float drift;
    int frameCount;
    float frameRate;
    float spinSpeed;
};

struct EmitterDefData102 {   /* version 102, 0x108 bytes */
    char name[0x40];
    char textureFile[0x20];
    int useDagAxes;
    int noDepthWrite;
    int followEmitter;
    float duration;
    float particleLife;
    int beginCount;
    int stepCount;
    float stepRate;
    float startDelay;
    float fadeInTime;
    float fadeOutTime;
    float growTime;
    float shrinkTime;
    float fullCountDistance;
    int shape;
    float radius;
    float height;
    float offsetZ;
    float offsetX;
    float offsetY;
    float size;
    float depthOffset;
    float speedZMin;
    float speedZMax;
    float accelZ;
    float speedXMin;
    float speedXMax;
    float accelX;
    float speedYMin;
    float speedYMax;
    float accelY;
    float speedOutMin;
    float speedOutMax;
    float accelOut;
    float speedAroundMin;
    float speedAroundMax;
    float accelAround;
    float gravity;
    float drift;
    int frameCount;
    float frameRate;
    float spinSpeed;
};

struct EmitterDefData103 {   /* version 103, 0x118 bytes */
    char name[0x40];
    char textureFile[0x20];
    int useDagAxes;
    int noDepthWrite;
    int alongAxis;
    int followEmitter;
    float duration;
    float particleLife;
    int beginCount;
    int stepCount;
    float stepRate;
    float startDelay;
    float fadeInTime;
    float fadeOutTime;
    float growTime;
    float shrinkTime;
    float fullCountDistance;
    int shape;
    float radius;
    float radius2;
    float height;
    float offsetZ;
    float offsetX;
    float offsetY;
    float tiltX;
    float tiltY;
    float size;
    float depthOffset;
    float speedZMin;
    float speedZMax;
    float accelZ;
    float speedXMin;
    float speedXMax;
    float accelX;
    float speedYMin;
    float speedYMax;
    float accelY;
    float speedOutMin;
    float speedOutMax;
    float accelOut;
    float speedAroundMin;
    float speedAroundMax;
    float accelAround;
    float gravity;
    float drift;
    int frameCount;
    float frameRate;
    float spinSpeed;
};

struct EmitterDefData104 {   /* version 104, 0x134 bytes */
    char name[0x40];
    char textureFile[0x20];
    int useDagAxes;
    int noDepthWrite;
    int alongAxis;
    int followEmitter;
    float duration;
    float particleLife;
    int beginCount;
    int stepCount;
    float stepRate;
    float startDelay;
    float fadeInTime;
    float fadeOutTime;
    float growTime;
    float shrinkTime;
    float fullCountDistance;
    float maxAlpha;
    int shape;
    float radius;
    float radius2;
    float height;
    float offsetZ;
    float offsetX;
    float offsetY;
    float tiltX;
    float tiltY;
    float size;
    float depthOffset;
    int startRed;
    int startGreen;
    int startBlue;
    int endRed;
    int endGreen;
    int endBlue;
    float speedZMin;
    float speedZMax;
    float accelZ;
    float speedXMin;
    float speedXMax;
    float accelX;
    float speedYMin;
    float speedYMax;
    float accelY;
    float speedOutMin;
    float speedOutMax;
    float accelOut;
    float speedAroundMin;
    float speedAroundMax;
    float accelAround;
    float gravity;
    float drift;
    int frameCount;
    float frameRate;
    float spinSpeed;
};

int CParticleSystem::ReadEmitterDefData(char* file, int* count, SEmitterDefData** data) const
{
    int result = -1;
    FILE* fp;
    EmitterDefDataOld* oldDefs;
    EmitterDefData101* old101;
    EmitterDefData102* old102;
    EmitterDefData103* old103;
    EmitterDefData104* old104;
    SEmitterDefData* defs;
    char header[4];
    char version[4];
    long size;
    int n;
    int i;

    *count = 0;
    *data = NULL;
    oldDefs = NULL;
    old101 = NULL;
    old102 = NULL;
    old103 = NULL;
    old104 = NULL;
    fp = fopen(file, "rb");
    if (fp == NULL)
        stfdebug("Error opening emitter definition data file.\n");
    else {
        size = _filelength(fp->_file);
        fread(header, 4, 1, fp);
        if (strcmp(header, FILE_IDENTIFICATION) != 0) {   /* 0x100c7570 */
            if (size % sizeof(EmitterDefDataOld) != 0) {
                stfdebug("Error in emitter definition data file format.\n");
                goto done;
            }
            n = size / sizeof(EmitterDefDataOld);
            oldDefs = (EmitterDefDataOld*)malloc(n * sizeof(EmitterDefDataOld));
            if (oldDefs == NULL) {
                stfdebug("Error allocating emitter definition data buffer.\n");
                goto done;
            }
            rewind(fp);
            if (fread(oldDefs, sizeof(EmitterDefDataOld), n, fp) != n) {
                stfdebug("Error reading emitter definition data file.\n");
                goto done;
            }
            defs = (SEmitterDefData*)malloc(n * sizeof(SEmitterDefData));
            if (defs == NULL) {
                stfdebug("Error allocating emitter definition data buffer.\n");
                goto done;
            }
            for (i = 0; i < n; i++) {
                strcpy(defs[i].name, oldDefs[i].name);
                strcpy(defs[i].textureFile, oldDefs[i].textureFile);
                defs[i].useDagAxes = 0;
                defs[i].noDepthWrite = oldDefs[i].noDepthWrite;
                defs[i].additive = 0;
                defs[i].alongAxis = 0;
                defs[i].followEmitter = oldDefs[i].speedAround != 0.0f;
                defs[i].duration = oldDefs[i].duration;
                defs[i].particleLife = oldDefs[i].particleLife;
                defs[i].beginCount = oldDefs[i].beginCount;
                defs[i].stepCount = oldDefs[i].stepCount;
                defs[i].stepRate = oldDefs[i].stepRate;
                defs[i].startDelay = oldDefs[i].startDelay;
                defs[i].fadeInTime = oldDefs[i].fadeInTime;
                defs[i].fadeOutTime = oldDefs[i].fadeOutTime;
                defs[i].growTime = oldDefs[i].growTime;
                defs[i].shrinkTime = oldDefs[i].shrinkTime;
                defs[i].fullCountDistance = defaultFullCountDistance;   /* 0x100c74f0 */
                defs[i].maxAlpha = defaultMaxAlpha;   /* 0x100c74f4 */
                defs[i].shape = oldDefs[i].shape;
                defs[i].radius = oldDefs[i].radius;
                defs[i].radius2 = defaultRadius2;   /* 0x100c74fc */
                defs[i].height = oldDefs[i].height;
                defs[i].offsetZ = oldDefs[i].offsetZ;
                defs[i].offsetX = defaultOffsetX;   /* 0x100c7508 */
                defs[i].offsetY = defaultOffsetY;   /* 0x100c750c */
                defs[i].tiltX = defaultTiltX;   /* 0x100c7510 */
                defs[i].tiltY = defaultTiltY;   /* 0x100c7514 */
                defs[i].size = oldDefs[i].size;
                defs[i].depthOffset = defaultDepthOffset;   /* 0x100c751c */
                defs[i].startRed = 0xff;
                defs[i].startGreen = 0xff;
                defs[i].startBlue = 0xff;
                defs[i].endRed = 0xff;
                defs[i].endGreen = 0xff;
                defs[i].endBlue = 0xff;
                defs[i].speedZMin = oldDefs[i].speedKind == 1 ? oldDefs[i].speed : oldDefs[i].speedZ;
                defs[i].speedZMax = oldDefs[i].speedKind == 1 ? oldDefs[i].speed : oldDefs[i].speedZ;
                defs[i].accelZ = oldDefs[i].speedKind == 1 ? oldDefs[i].accel : defaultAccelZ;   /* 0x100c7528 */
                defs[i].speedXMin = defaultSpeedXMin;   /* 0x100c752c */
                defs[i].speedXMax = defaultSpeedXMax;   /* 0x100c7530 */
                defs[i].accelX = defaultAccelX;   /* 0x100c7534 */
                defs[i].speedYMin = defaultSpeedYMin;   /* 0x100c7538 */
                defs[i].speedYMax = defaultSpeedYMax;   /* 0x100c753c */
                defs[i].accelY = defaultAccelY;   /* 0x100c7540 */
                defs[i].speedOutMin = oldDefs[i].speedKind == 2 || oldDefs[i].speedKind == 3 ? oldDefs[i].speed : defaultSpeedOutMin;   /* 0x100c7544 */
                defs[i].speedOutMax = oldDefs[i].speedKind == 2 || oldDefs[i].speedKind == 3 ? oldDefs[i].speed : defaultSpeedOutMax;   /* 0x100c7548 */
                defs[i].accelOut = oldDefs[i].speedKind == 2 || oldDefs[i].speedKind == 3 ? oldDefs[i].accel : defaultAccelOut;   /* 0x100c754c */
                defs[i].speedAroundMin = oldDefs[i].speedAround;
                defs[i].speedAroundMax = oldDefs[i].speedAround;
                defs[i].accelAround = oldDefs[i].accelAround;
                defs[i].gravity = oldDefs[i].gravity;
                defs[i].drift = oldDefs[i].drift;
                defs[i].frameCount = 0x10;
                defs[i].frameRate = oldDefs[i].frameRate;
                defs[i].spinSpeed = defaultSpinSpeed;   /* 0x100c7568 */
            }
        }
        else {
            fread(version, 4, 1, fp);
            if (strcmp(version, FILE_CURRENT_VERSION) == 0) {   /* 0x100c7574 */
                n = (size - 8) / sizeof(SEmitterDefData);
                defs = (SEmitterDefData*)malloc(n * sizeof(SEmitterDefData));
                if (defs == NULL) {
                    stfdebug("Error allocating emitter definition data buffer.\n");
                    goto done;
                }
                if (fread(defs, sizeof(SEmitterDefData), n, fp) != n) {
                    stfdebug("Error reading emitter definition data file.\n");
                    free(defs);
                    goto done;
                }
            }
            else switch (atoi(version)) {
            case 101:
                n = (size - 8) / sizeof(EmitterDefData101);
                old101 = (EmitterDefData101*)malloc(n * sizeof(EmitterDefData101));
                if (old101 == NULL) {
                    stfdebug("Error allocating emitter definition data buffer.\n");
                    goto done;
                }
                if (fread(old101, sizeof(EmitterDefData101), n, fp) != n) {
                    stfdebug("Error reading emitter definition data file.\n");
                    goto done;
                }
                defs = (SEmitterDefData*)malloc(n * sizeof(SEmitterDefData));
                if (defs == NULL) {
                    stfdebug("Error allocating emitter definition data buffer.\n");
                    goto done;
                }
                for (i = 0; i < n; i++) {
                    strcpy(defs[i].name, old101[i].name);
                        strcpy(defs[i].textureFile, old101[i].textureFile);
                    defs[i].useDagAxes = old101[i].useDagAxes;
                    defs[i].noDepthWrite = old101[i].noDepthWrite;
                    defs[i].additive = 0;
                    defs[i].alongAxis = 0;
                    defs[i].followEmitter = old101[i].followEmitter;
                    defs[i].duration = old101[i].duration;
                    defs[i].particleLife = old101[i].particleLife;
                    defs[i].beginCount = old101[i].beginCount;
                    defs[i].stepCount = old101[i].stepCount;
                    defs[i].stepRate = old101[i].stepRate;
                    defs[i].startDelay = old101[i].startDelay;
                    defs[i].fadeInTime = old101[i].fadeInTime;
                    defs[i].fadeOutTime = old101[i].fadeOutTime;
                    defs[i].growTime = old101[i].growTime;
                    defs[i].shrinkTime = old101[i].shrinkTime;
                    defs[i].fullCountDistance = old101[i].fullCountDistance;
                    defs[i].maxAlpha = defaultMaxAlpha;   /* 0x100c74f4 */
                    defs[i].shape = old101[i].shape;
                    defs[i].radius = old101[i].radius;
                    defs[i].radius2 = defaultRadius2;   /* 0x100c74fc */
                    defs[i].height = old101[i].height;
                    defs[i].offsetZ = old101[i].offsetZ;
                    defs[i].offsetX = old101[i].offsetX;
                    defs[i].offsetY = old101[i].offsetY;
                    defs[i].tiltX = defaultTiltX;   /* 0x100c7510 */
                    defs[i].tiltY = defaultTiltY;   /* 0x100c7514 */
                    defs[i].size = old101[i].size;
                    defs[i].depthOffset = defaultDepthOffset;   /* 0x100c751c */
                    defs[i].startRed = 0xff;
                    defs[i].startGreen = 0xff;
                    defs[i].startBlue = 0xff;
                    defs[i].endRed = 0xff;
                    defs[i].endGreen = 0xff;
                    defs[i].endBlue = 0xff;
                    defs[i].speedZMin = old101[i].speedZ;
                    defs[i].speedZMax = old101[i].speedZ;
                    defs[i].accelZ = old101[i].accelZ;
                    defs[i].speedXMin = old101[i].speedX;
                    defs[i].speedXMax = old101[i].speedX;
                    defs[i].accelX = old101[i].accelX;
                    defs[i].speedYMin = old101[i].speedY;
                    defs[i].speedYMax = old101[i].speedY;
                    defs[i].accelY = old101[i].accelY;
                    defs[i].speedOutMin = old101[i].speedOut;
                    defs[i].speedOutMax = old101[i].speedOut;
                    defs[i].accelOut = old101[i].accelOut;
                    defs[i].speedAroundMin = old101[i].speedAround;
                    defs[i].speedAroundMax = old101[i].speedAround;
                    defs[i].accelAround = old101[i].accelAround;
                    defs[i].gravity = old101[i].gravity;
                    defs[i].drift = old101[i].drift;
                    defs[i].frameCount = old101[i].frameCount;
                    defs[i].frameRate = old101[i].frameRate;
                    defs[i].spinSpeed = old101[i].spinSpeed;
                }
                break;
            case 102:
                n = (size - 8) / sizeof(EmitterDefData102);
                old102 = (EmitterDefData102*)malloc(n * sizeof(EmitterDefData102));
                if (old102 == NULL) {
                    stfdebug("Error allocating emitter definition data buffer.\n");
                    goto done;
                }
                if (fread(old102, sizeof(EmitterDefData102), n, fp) != n) {
                    stfdebug("Error reading emitter definition data file.\n");
                    goto done;
                }
                defs = (SEmitterDefData*)malloc(n * sizeof(SEmitterDefData));
                if (defs == NULL) {
                    stfdebug("Error allocating emitter definition data buffer.\n");
                    goto done;
                }
                for (i = 0; i < n; i++) {
                    strcpy(defs[i].name, old102[i].name);
                        strcpy(defs[i].textureFile, old102[i].textureFile);
                    defs[i].useDagAxes = old102[i].useDagAxes;
                    defs[i].noDepthWrite = old102[i].noDepthWrite;
                    defs[i].additive = 0;
                    defs[i].alongAxis = 0;
                    defs[i].followEmitter = old102[i].followEmitter;
                    defs[i].duration = old102[i].duration;
                    defs[i].particleLife = old102[i].particleLife;
                    defs[i].beginCount = old102[i].beginCount;
                    defs[i].stepCount = old102[i].stepCount;
                    defs[i].stepRate = old102[i].stepRate;
                    defs[i].startDelay = old102[i].startDelay;
                    defs[i].fadeInTime = old102[i].fadeInTime;
                    defs[i].fadeOutTime = old102[i].fadeOutTime;
                    defs[i].growTime = old102[i].growTime;
                    defs[i].shrinkTime = old102[i].shrinkTime;
                    defs[i].fullCountDistance = old102[i].fullCountDistance;
                    defs[i].maxAlpha = defaultMaxAlpha;   /* 0x100c74f4 */
                    defs[i].shape = old102[i].shape;
                    defs[i].radius = old102[i].radius;
                    defs[i].radius2 = defaultRadius2;   /* 0x100c74fc */
                    defs[i].height = old102[i].height;
                    defs[i].offsetZ = old102[i].offsetZ;
                    defs[i].offsetX = old102[i].offsetX;
                    defs[i].offsetY = old102[i].offsetY;
                    defs[i].tiltX = defaultTiltX;   /* 0x100c7510 */
                    defs[i].tiltY = defaultTiltY;   /* 0x100c7514 */
                    defs[i].size = old102[i].size;
                    defs[i].depthOffset = old102[i].depthOffset;
                    defs[i].startRed = 0xff;
                    defs[i].startGreen = 0xff;
                    defs[i].startBlue = 0xff;
                    defs[i].endRed = 0xff;
                    defs[i].endGreen = 0xff;
                    defs[i].endBlue = 0xff;
                    defs[i].speedZMin = old102[i].speedZMin;
                    defs[i].speedZMax = old102[i].speedZMax;
                    defs[i].accelZ = old102[i].accelZ;
                    defs[i].speedXMin = old102[i].speedXMin;
                    defs[i].speedXMax = old102[i].speedXMax;
                    defs[i].accelX = old102[i].accelX;
                    defs[i].speedYMin = old102[i].speedYMin;
                    defs[i].speedYMax = old102[i].speedYMax;
                    defs[i].accelY = old102[i].accelY;
                    defs[i].speedOutMin = old102[i].speedOutMin;
                    defs[i].speedOutMax = old102[i].speedOutMax;
                    defs[i].accelOut = old102[i].accelOut;
                    defs[i].speedAroundMin = old102[i].speedAroundMin;
                    defs[i].speedAroundMax = old102[i].speedAroundMax;
                    defs[i].accelAround = old102[i].accelAround;
                    defs[i].gravity = old102[i].gravity;
                    defs[i].drift = old102[i].drift;
                    defs[i].frameCount = old102[i].frameCount;
                    defs[i].frameRate = old102[i].frameRate;
                    defs[i].spinSpeed = old102[i].spinSpeed;
                }
                break;
            case 103:
                n = (size - 8) / sizeof(EmitterDefData103);
                old103 = (EmitterDefData103*)malloc(n * sizeof(EmitterDefData103));
                if (old103 == NULL) {
                    stfdebug("Error allocating emitter definition data buffer.\n");
                    goto done;
                }
                if (fread(old103, sizeof(EmitterDefData103), n, fp) != n) {
                    stfdebug("Error reading emitter definition data file.\n");
                    goto done;
                }
                defs = (SEmitterDefData*)malloc(n * sizeof(SEmitterDefData));
                if (defs == NULL) {
                    stfdebug("Error allocating emitter definition data buffer.\n");
                    goto done;
                }
                for (i = 0; i < n; i++) {
                    strcpy(defs[i].name, old103[i].name);
                        strcpy(defs[i].textureFile, old103[i].textureFile);
                    defs[i].useDagAxes = old103[i].useDagAxes;
                    defs[i].noDepthWrite = old103[i].noDepthWrite;
                    defs[i].additive = 0;
                    defs[i].alongAxis = old103[i].alongAxis;
                    defs[i].followEmitter = old103[i].followEmitter;
                    defs[i].duration = old103[i].duration;
                    defs[i].particleLife = old103[i].particleLife;
                    defs[i].beginCount = old103[i].beginCount;
                    defs[i].stepCount = old103[i].stepCount;
                    defs[i].stepRate = old103[i].stepRate;
                    defs[i].startDelay = old103[i].startDelay;
                    defs[i].fadeInTime = old103[i].fadeInTime;
                    defs[i].fadeOutTime = old103[i].fadeOutTime;
                    defs[i].growTime = old103[i].growTime;
                    defs[i].shrinkTime = old103[i].shrinkTime;
                    defs[i].fullCountDistance = old103[i].fullCountDistance;
                    defs[i].maxAlpha = defaultMaxAlpha;   /* 0x100c74f4 */
                    defs[i].shape = old103[i].shape;
                    defs[i].radius = old103[i].radius;
                    defs[i].radius2 = old103[i].radius2;
                    defs[i].height = old103[i].height;
                    defs[i].offsetZ = old103[i].offsetZ;
                    defs[i].offsetX = old103[i].offsetX;
                    defs[i].offsetY = old103[i].offsetY;
                    defs[i].tiltX = old103[i].tiltX;
                    defs[i].tiltY = old103[i].tiltY;
                    defs[i].size = old103[i].size;
                    defs[i].depthOffset = old103[i].depthOffset;
                    defs[i].startRed = 0xff;
                    defs[i].startGreen = 0xff;
                    defs[i].startBlue = 0xff;
                    defs[i].endRed = 0xff;
                    defs[i].endGreen = 0xff;
                    defs[i].endBlue = 0xff;
                    defs[i].speedZMin = old103[i].speedZMin;
                    defs[i].speedZMax = old103[i].speedZMax;
                    defs[i].accelZ = old103[i].accelZ;
                    defs[i].speedXMin = old103[i].speedXMin;
                    defs[i].speedXMax = old103[i].speedXMax;
                    defs[i].accelX = old103[i].accelX;
                    defs[i].speedYMin = old103[i].speedYMin;
                    defs[i].speedYMax = old103[i].speedYMax;
                    defs[i].accelY = old103[i].accelY;
                    defs[i].speedOutMin = old103[i].speedOutMin;
                    defs[i].speedOutMax = old103[i].speedOutMax;
                    defs[i].accelOut = old103[i].accelOut;
                    defs[i].speedAroundMin = old103[i].speedAroundMin;
                    defs[i].speedAroundMax = old103[i].speedAroundMax;
                    defs[i].accelAround = old103[i].accelAround;
                    defs[i].gravity = old103[i].gravity;
                    defs[i].drift = old103[i].drift;
                    defs[i].frameCount = old103[i].frameCount;
                    defs[i].frameRate = old103[i].frameRate;
                    defs[i].spinSpeed = old103[i].spinSpeed;
                }
                break;
            case 104:
                n = (size - 8) / sizeof(EmitterDefData104);
                old104 = (EmitterDefData104*)malloc(n * sizeof(EmitterDefData104));
                if (old104 == NULL) {
                    stfdebug("Error allocating emitter definition data buffer.\n");
                    goto done;
                }
                if (fread(old104, sizeof(EmitterDefData104), n, fp) != n) {
                    stfdebug("Error reading emitter definition data file.\n");
                    goto done;
                }
                defs = (SEmitterDefData*)malloc(n * sizeof(SEmitterDefData));
                if (defs == NULL) {
                    stfdebug("Error allocating emitter definition data buffer.\n");
                    goto done;
                }
                for (i = 0; i < n; i++) {
                    strcpy(defs[i].name, old104[i].name);
                        strcpy(defs[i].textureFile, old104[i].textureFile);
                    defs[i].useDagAxes = old104[i].useDagAxes;
                    defs[i].noDepthWrite = old104[i].noDepthWrite;
                    defs[i].additive = 0;
                    defs[i].alongAxis = old104[i].alongAxis;
                    defs[i].followEmitter = old104[i].followEmitter;
                    defs[i].duration = old104[i].duration;
                    defs[i].particleLife = old104[i].particleLife;
                    defs[i].beginCount = old104[i].beginCount;
                    defs[i].stepCount = old104[i].stepCount;
                    defs[i].stepRate = old104[i].stepRate;
                    defs[i].startDelay = old104[i].startDelay;
                    defs[i].fadeInTime = old104[i].fadeInTime;
                    defs[i].fadeOutTime = old104[i].fadeOutTime;
                    defs[i].growTime = old104[i].growTime;
                    defs[i].shrinkTime = old104[i].shrinkTime;
                    defs[i].fullCountDistance = old104[i].fullCountDistance;
                    defs[i].maxAlpha = old104[i].maxAlpha;
                    defs[i].shape = old104[i].shape;
                    defs[i].radius = old104[i].radius;
                    defs[i].radius2 = old104[i].radius2;
                    defs[i].height = old104[i].height;
                    defs[i].offsetZ = old104[i].offsetZ;
                    defs[i].offsetX = old104[i].offsetX;
                    defs[i].offsetY = old104[i].offsetY;
                    defs[i].tiltX = old104[i].tiltX;
                    defs[i].tiltY = old104[i].tiltY;
                    defs[i].size = old104[i].size;
                    defs[i].depthOffset = old104[i].depthOffset;
                    defs[i].startRed = old104[i].startRed;
                    defs[i].startGreen = old104[i].startGreen;
                    defs[i].startBlue = old104[i].startBlue;
                    defs[i].endRed = old104[i].endRed;
                    defs[i].endGreen = old104[i].endGreen;
                    defs[i].endBlue = old104[i].endBlue;
                    defs[i].speedZMin = old104[i].speedZMin;
                    defs[i].speedZMax = old104[i].speedZMax;
                    defs[i].accelZ = old104[i].accelZ;
                    defs[i].speedXMin = old104[i].speedXMin;
                    defs[i].speedXMax = old104[i].speedXMax;
                    defs[i].accelX = old104[i].accelX;
                    defs[i].speedYMin = old104[i].speedYMin;
                    defs[i].speedYMax = old104[i].speedYMax;
                    defs[i].accelY = old104[i].accelY;
                    defs[i].speedOutMin = old104[i].speedOutMin;
                    defs[i].speedOutMax = old104[i].speedOutMax;
                    defs[i].accelOut = old104[i].accelOut;
                    defs[i].speedAroundMin = old104[i].speedAroundMin;
                    defs[i].speedAroundMax = old104[i].speedAroundMax;
                    defs[i].accelAround = old104[i].accelAround;
                    defs[i].gravity = old104[i].gravity;
                    defs[i].drift = old104[i].drift;
                    defs[i].frameCount = old104[i].frameCount;
                    defs[i].frameRate = old104[i].frameRate;
                    defs[i].spinSpeed = old104[i].spinSpeed;
                }
                break;
            default:
                stfdebug("Invalid version number in emitter definition data file\n");
                goto done;
            }
        }
        *count = n;
        *data = defs;
        result = 0;
done:
        if (oldDefs != NULL)
            free(oldDefs);
        if (old101 != NULL)
            free(old101);
        if (old102 != NULL)
            free(old102);
        if (old103 != NULL)
            free(old103);
        if (old104 != NULL)
            free(old104);
        fclose(fp);
    }
    return result;
}
