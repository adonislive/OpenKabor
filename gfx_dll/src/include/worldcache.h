/* worldcache.h -- the writer that puts a world's actors down as the bytes the binary scanner of the parser reads (Scanbin), and, with
   texcache.h, the textures kept in cache files. "worldcache" is a hint from the Mac client's file list (SRC/newparse/worldcache.c);
   nothing in this DLL names the file. */
#ifndef WORLDCACHE_H
#define WORLDCACHE_H

#include <windows.h>
#include <stdio.h>
#include "Actor.h"
#include "texcache.h"

typedef struct EnvironmentWriter {          /* the file being written; our name (initEnvironmentWriter 0x1003ff10) */
    T3D_WORLD* world;                       /* 0x00 */
    FILE* file;                             /* 0x04 */
    long start;                             /* 0x08 where it stood when the writing began; nothing in the DLL reads it */
} EnvironmentWriter;

int __cdecl initEnvironmentWriter(EnvironmentWriter* writer, FILE* file);                            /* 0x1003ff10 */
int __cdecl writeEnvironmentFileHeader(EnvironmentWriter* writer);                                   /* 0x1003ff30 */
int __cdecl writeTokenToEnvironmentFile(EnvironmentWriter* writer, int token);                       /* 0x1003ff60 */
int __cdecl writeIntegerToEnvironmentFile(EnvironmentWriter* writer, int value);                     /* 0x1003fff0 */
int __cdecl writeFloatToEnvironmentFile(EnvironmentWriter* writer, float value);                     /* 0x100400a0 */
int __cdecl writeStringToEnvironmentFile(EnvironmentWriter* writer, const char* text, int count);    /* 0x100400e0 */
int __cdecl writeUserDataToEnvironmentFile(EnvironmentWriter* writer, const char* data, int count);  /* 0x100401c0 */
int __cdecl writeEndToEnvironmentFile(EnvironmentWriter* writer);                                    /* 0x100402f0 */
int __cdecl saveActorInstanceToEnvironment(EnvironmentWriter* writer, T3D_ACTORINSTANCE* actor);     /* 0x1003fb20 */
void __cdecl writeVolumeDataToEnvironmentFile(EnvironmentWriter* writer, Volume* volume);            /* 0x1003fd20 */

/* The three below stand in the DLL as functions of their own too, and other functions have their code in them; the names of the copies
   are ours. */

/* a token: one byte, two from 128 on */
static __inline int writeToken(EnvironmentWriter* writer, int token)   /* 0x1003ff60 */
{
    unsigned char bytes[2];

    if (token < 128) {
        bytes[0] = token;
        return fwrite(bytes, 1, 1, writer->file) == 1 ? 0 : -49858;
    }
    bytes[0] = token / 256 + 128;
    bytes[1] = token % 256;
    return fwrite(bytes, 1, 2, writer->file) == 2 ? 0 : -49858;
}

/* how many characters there are, and the characters with an 8-byte key on them. The length has its low byte first, but the scanner
   reads the high one first after the token 0x98 (USERDATA), and only one byte after the token 4 (a name), so a string of 256 characters
   or more comes back wrong: the DLL's own mistake. */
extern const unsigned char _t3dWldFileStringMask[8]; /* 0x100c7418: the key */

static __inline void writeCharacters(EnvironmentWriter* writer, const char* text, int count)   /* 0x100400e0 */
{
    unsigned char block[8];
    unsigned char length;
    int used = 0;
    int i;

    length = count % 256;
    fwrite(&length, 1, 1, writer->file);
    length = count / 256;
    if (length)
        fwrite(&length, 1, 1, writer->file);
    for (i = 0; i < count; i++) {
        block[used] = _t3dWldFileStringMask[used] ^ *text++;   /* 0x100c7418 */
        used++;
        if (used >= sizeof(block)) {
            fwrite(block, 1, sizeof(block), writer->file);
            used = 0;
        }
    }
    if (used > 0)
        fwrite(block, 1, used, writer->file);
}

/* the actors of a world, without the one each definition keeps (defaultInstance) */
static __inline int saveActors(FILE* file, T3D_WORLD* world)   /* 0x1003fa90 */
{
    EnvironmentWriter writer;
    void** list;
    T3D_ACTORINSTANCE* actor;
    unsigned int i;
    int result;

    writer.world = world;
    initEnvironmentWriter(&writer, file);
    writeEnvironmentFileHeader(&writer);
    list = world->actorInstanceList;
    for (i = 0; i < world->numActorInstances; list++, i++) {
        actor = (T3D_ACTORINSTANCE*)*list;
        if (actor->type == 0x18 && actor != actor->definition->defaultInstance) {
            result = saveActorInstanceToEnvironment(&writer, actor);
            if (result)
                return result;
        }
    }
    writeEndToEnvironmentFile(&writer);
    return 0;
}

#endif
