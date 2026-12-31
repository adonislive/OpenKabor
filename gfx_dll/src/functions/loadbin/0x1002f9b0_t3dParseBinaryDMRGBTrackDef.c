/* 0x1002f9b0 _t3dParseBinaryDMRGBTrackDef: fragment type 0x32, a color track's definition. While s3dgn_PatchLighting is set
   (s3dParsePatchLighting 0x10030180), colors for which there is a mesh or a track already go into that, when the number of vertices agrees.
   For a tag that starts with R it is the mesh whose tag has "_DMSPRITEDEF" in the place of the last 11 characters (as many as "_DMTRACKDEF"
   has); for one that starts with P the color track whose tag is the rest from the third character on. The DLL's own mistakes: the
   function then returns a variable it has not set, and `name`, where the other tag is put together, has 256 places, which is not tested. */
#include <string.h>
#include "WorldFile.h"
#include "Dmsprite.h"

typedef struct BinaryDMRGBTrackDef {
    int tag;
    unsigned int flags;                 /* 0x04: 1: the colors have an alpha */
    unsigned int numColors;             /* 0x08: how many in a frame */
    unsigned int numFrames;             /* 0x0C */
    int updateInterval;                 /* 0x10 */
    int firstFrame;                     /* 0x14 */
    unsigned int colors[1];             /* 0x18 */
} BinaryDMRGBTrackDef;

extern int s3dgn_PatchLighting;   /* 0x102089cc */

void* __cdecl t3dAllocateMemory(unsigned int size);                                 /* 0x10081140 */
void __cdecl t3dFreeMemory(void* memory);                                                /* 0x100813a0 */
unsigned int __cdecl s3dGetDMSpriteDefinitionNumVertices(void* definition);   /* 0x10014590 */
int __cdecl s3dPatchDMSpriteDefLighting(void* definition, unsigned int* colors);   /* 0x10015cf0 */
int __cdecl s3dPatchDMTrackDefLighting(DMRGBTrackDefinition* definition, unsigned int* colors);   /* 0x10015d70 */
T3D_OBJECT* __cdecl s3dDefineDMRGBTrack(T3D_WORLD* world, const char* tag, unsigned int count, unsigned int frames, int first, unsigned int interval,
                                             unsigned int** list);   /* 0x10015230 */

T3D_OBJECT* __cdecl _t3dParseBinaryDMRGBTrackDef(T3D_BINARYLOADCONTEXT* file)   /* 0x1002f9b0 */
{
    BinaryDMRGBTrackDef* fragment = (BinaryDMRGBTrackDef*)file->fragment;
    unsigned int* data = fragment->colors;
    unsigned int** frames = 0;
    int patched = 0;
    T3D_OBJECT* definition;
    unsigned int i;

    if (fragment->numFrames > 0) {
        frames = (unsigned int**)t3dAllocateMemory(fragment->numFrames * sizeof(*frames));
        if (!frames)
            return 0;
        for (i = 0; i < fragment->numFrames; i++) {
            frames[i] = data;
            data += fragment->numColors;
        }
    }
    if (s3dgn_PatchLighting) {
        char name[256];
        const char* tag = getFragmentTag(file, fragment->tag);

        if (tag) {
            if (tag[0] == 'R') {
                if (strlen(tag) > 12) {
                    void* sprite;
                    strcpy(name, tag);
                    strcpy(name + strlen(tag) - 11, "_DMSPRITEDEF");
                    sprite = t3dGetPointerFromDictionary(file->world, name);
                    if (sprite && fragment->numColors == s3dGetDMSpriteDefinitionNumVertices(sprite)) {
                        patched = 1;
                        s3dPatchDMSpriteDefLighting(sprite, frames[0]);
                    }
                }
            } else if (tag[0] == 'P') {
                if (strlen(tag) > 2) {
                    DMRGBTrackDefinition* track;
                    strcpy(name, tag + 2);
                    track = (DMRGBTrackDefinition*)t3dGetPointerFromDictionary(file->world, name);
                    if (track && fragment->numColors == track->numDeformationsPerFrame) {
                        patched = 1;
                        s3dPatchDMTrackDefLighting(track, frames[0]);
                    }
                }
            }
        }
    }
    if (!s3dgn_PatchLighting || !patched) {
        definition = s3dDefineDMRGBTrack(file->world, getFragmentTag(file, fragment->tag), fragment->numColors,
                                         fragment->numFrames, fragment->firstFrame, fragment->updateInterval, frames);
        if (definition) {
            if (fragment->flags & 1)
                definition->flags |= 0x800000;      /* the colors have an alpha */
            if (file->loadFlags)
                definition->flags |= 0x10;
        }
    }
    if (fragment->numFrames > 0)
        t3dFreeMemory(frames);
    return definition;
}
