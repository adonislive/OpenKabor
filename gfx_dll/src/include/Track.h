/* Track.h -- tracks: a definition holds the frames of one moving part, a track plays them. "Track" is a hint from the Mac
   client's file list (SRC/database/Track.c); nothing in this DLL names the file. The messages of _t3dDefineTrack 0x10023d60
   have the words "tag" and "default instance"; the other meanings come from the exported functions that use a field. */
#ifndef TRACK_H
#define TRACK_H

#include "Quatern.h"
#include "World.h"

typedef struct _T3D_FRAMETRANSFORM {        /* a frame as it is; the name is the Mac and PPC clients' (_t3dDefineTrack) */
    T3D_QUATERNION rotation;                /* 0x00 */
    T3D_XYZ position;                       /* 0x10 */
    float scale;                            /* 0x1C */
} T3D_FRAMETRANSFORM;

typedef struct S3D_PFRAMETRANSFORM {        /* a frame in half the room; the name is the Mac and PPC clients' (_t3dDefineTrack2) */
    short rotation[4];                      /* 0x00 the quaternion, in 1/16384 */
    short position[3];                      /* 0x08 in 1/256 */
    unsigned short scale;                   /* 0x0E in 1/256 */
} S3D_PFRAMETRANSFORM;

typedef struct _T3D_TRACKTIMING {           /* how far a track has been played; the DAGs of the hierarchical sprites have one too. The
                                               name is the Mac and PPC clients' (_t3dUpdateTrackFrame) */
    unsigned short fromFrame;               /* 0x00 */
    unsigned short toFrame;                 /* 0x02 */
    float interpolationValue;               /* 0x04 0 to 1 */
    unsigned int updateInterval;            /* 0x08 how long a frame lasts, in milliseconds; 1000 at first */
    unsigned int updateTime;                /* 0x0C when it was last moved on; in a new track the world's time + updateInterval */
    int timeThisFrame;                      /* 0x10 time spent in the frame */
    float speed;                            /* 0x14 below 0: reverse */
    unsigned int numCycles;                 /* 0x18 cycles done */
    unsigned int interpolate : 1;           /* 0x1C */
    unsigned int oneCycle : 1;
} T3D_TRACKTIMING;

typedef struct T3D_TRACKINSTANCE T3D_TRACKINSTANCE;

typedef struct TrackFrames {                /* the frames of a definition, as they are; our name */
    unsigned int numFrames;                 /* 0x00 */
    T3D_FRAMETRANSFORM* frames;             /* 0x04 */
    T3D_TRACKINSTANCE* defaultInstance;     /* 0x08 */
} TrackFrames;

typedef struct PackedTrackFrames {          /* the same, packed; our name */
    unsigned int numFrames;                 /* 0x00 */
    S3D_PFRAMETRANSFORM* frames;            /* 0x04 */
    T3D_TRACKINSTANCE* defaultInstance;     /* 0x08 */
} PackedTrackFrames;

typedef struct T3D_TRACKDEFINITION {        /* the name is the Mac and PPC clients' */
    int type;                               /* 0x00 always 0x15 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C 1: in the dictionary, 0x20: the memory is the caller's */
    int shareCount;                         /* 0x10 how many use it */
    TrackFrames* frames;                    /* 0x14 one of these two is 0 */
    PackedTrackFrames* packedFrames;        /* 0x18 */
} T3D_TRACKDEFINITION;

struct T3D_TRACKINSTANCE {                  /* the name is the Mac and PPC clients' */
    int type;                               /* 0x00 always 0x16 */
    int number;                             /* 0x04 its place in the world's list */
    char* tag;                              /* 0x08 */
    unsigned int flags;                     /* 0x0C as in the definition */
    int shareCount;                         /* 0x10 how many use it */
    T3D_TRACKDEFINITION* definition;        /* 0x14 */
    T3D_TRACKTIMING timing;                 /* 0x18 */
};
#endif
