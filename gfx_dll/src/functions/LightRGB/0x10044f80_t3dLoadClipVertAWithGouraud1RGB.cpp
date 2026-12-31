/* 0x10044f80 _t3dLoadClipVertAWithGouraud1RGB: gives the corners of a polygon that is cut at the edge of the screen their light: the
   color the caller gives, and that of each point light the context has, but the torch's, with one normal for all corners. The light is
   worked out for the points in the world, then copied to the points in the camera's directions. A light with several frames goes on to
   its next one here when that is due, unless it is suspended (flag 8). In r, g and b 255 is full light. Gives 1. The DLL's own mistake:
   for a light with several frames, skipFrames and an update interval of 0 it divides by 0, which ends the game. The name is as in the Mac
   symbols. */
// COMPILE_FLAGS: /O2
#include "LightRGB.h"
extern "C" {
#include "Lightapi.h"
}

int _t3dLoadClipVertAWithGouraud1RGB(T3D_RENDERCONTEXT* context, int count, T3D_XYZ* normal, int r, int g, int b)
{
    T3DPoint* point;
    T3DPoint* end;
    T3DPoint* out;
    WorldLight** lights;
    WorldLight** lastLight;
    T3D_POINTLIGHT* light;
    T3D_LIGHTINSTANCE* source;
    T3D_LIGHTDEFINITION* definition;
    float nx, ny, nz;                   /* the polygon's normal */
    float x, y, z;                      /* where the light is */
    float dx, dy, dz;
    float distanceSquared, scale, shine, intensity;
    T3D_COLOR color;
    unsigned int late;                  /* how long ago the light's next frame was due */

    end = context->clipVertWorld + count;
    point = context->clipVertWorld;
    for (; point < end; point++) {
        point->r = r;
        point->g = g;
        point->b = b;
    }
    nx = normal->x;
    ny = normal->y;
    nz = normal->z;
    lastLight = context->lights + context->lightCount;
    lights = context->lights;
    for (; lights < lastLight; lights++) {
        light = (T3D_POINTLIGHT*)*lights;
        if (light->type == 0x1E && light != context->torchPointLight) {
            x = light->position.x;
            y = light->position.y;
            z = light->position.z;
            source = light->light;
            definition = source->definition;
            if (definition->numFrames > 1) {
                if (source->nextUpdateTime < context->time && !(source->flags & 8)) {
                    if (source->skipFrames) {
                        unsigned int delay = source->updateInterval;

                        late = context->time - source->nextUpdateTime;
                        if (late > delay * 16) {
                            unsigned int steps = late / delay;

                            source->currentFrame += steps + 1;
                            source->currentFrame %= definition->numFrames;
                            late -= steps * delay;
                        } else {
                            while (late > delay) {
                                source->currentFrame++;
                                if (source->currentFrame >= definition->numFrames)
                                    source->currentFrame = 0;
                                late -= delay;
                            }
                            source->currentFrame++;
                            if (source->currentFrame >= definition->numFrames)
                                source->currentFrame = 0;
                        }
                        source->nextUpdateTime = context->time - late + delay;
                    } else {
                        source->currentFrame++;
                        if (source->currentFrame >= definition->numFrames)
                            source->currentFrame = 0;
                        source->nextUpdateTime = source->updateInterval + context->time;
                    }
                }
                if (definition->colors)
                    color = definition->colors[source->currentFrame];
                else {
                    intensity = definition->intensity.list[source->currentFrame];
                    color.red = intensity;
                    color.green = intensity;
                    color.blue = intensity;
                }
            } else {
                if (definition->colors)
                    color = definition->colors[0];
                else {
                    intensity = definition->intensity.value;
                    color.red = intensity;
                    color.green = intensity;
                    color.blue = intensity;
                }
            }
            scale = light->radiusOfInfluence;
            scale = scale * scale * 0.05f;
            color.red *= scale;
            color.green *= scale;
            color.blue *= scale;
            for (point = context->clipVertWorld; point < end; point++) {
                dx = x - point->x;
                dy = y - point->y;
                dz = z - point->z;
                distanceSquared = dx * dx + dy * dy + dz * dz;
                if (distanceSquared > 0.000061035163f) {      /* nearer it lies on the point and has no direction */
                    shine = t3dFloatInvSqrt(distanceSquared) * (dx * nx + dy * ny + dz * nz);
                    if (shine > 0.0f) {
                        shine = shine / (distanceSquared + 1.0f);
                        point->r += (int)(shine * color.red * 255.0f);
                        point->g += (int)(shine * color.green * 255.0f);
                        point->b += (int)(shine * color.blue * 255.0f);
                    }
                }
            }
        }
    }
    for (out = context->clipVertA, point = context->clipVertWorld; point < end; point++, out++) {
        out->r = point->r;
        out->g = point->g;
        out->b = point->b;
    }
    return 1;
}
