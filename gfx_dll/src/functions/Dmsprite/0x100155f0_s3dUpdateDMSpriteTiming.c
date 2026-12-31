/* 0x100155f0 s3dUpdateDMSpriteTiming: moves the sprite's two tracks on to the time `now`; a track with flag 8 is left as it is. */
#include "Dmsprite.h"

void __cdecl s3dUpdateDMSpriteTiming(S3D_DMSPRITEINSTANCE* sprite, unsigned int now)   /* 0x100155f0 */
{
    DMTrack* track = sprite->dmTrack;
    DMRGBTrack* colors = sprite->dmRGBTrack;

    if (track && !(track->flags & 8)) {
        if (track->definition->data)
            _s3dUpdateDMTrackTimingInfo(&track->timing, track->definition->data->numFrames, now);
        else
            _s3dUpdateDMTrackTimingInfo(&track->timing, track->definition->data2->numFrames, now);
    }
    if (colors && !(colors->flags & 8))
        _s3dUpdateDMTrackTimingInfo(&colors->timing, colors->definition->numFrames, now);
}
