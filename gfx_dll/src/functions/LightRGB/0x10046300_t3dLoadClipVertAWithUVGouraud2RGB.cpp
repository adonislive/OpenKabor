/* 0x10046300 _t3dLoadClipVertAWithUVGouraud2RGB: gives the corners of a polygon that is cut at the edge of the screen their light, each by its
   own normal: the color the caller gives (255 is full light), and that of the context's directional lights (flags 0x200000) and point lights
   (0x40), but the torch's. It is worked out for the points in the world, then copied to the points in the camera's directions, and their
   places in the texture with it; that is all it does more than _t3dLoadClipVertAWithGouraud2RGB 0x100452d0. A light with several frames
   goes on to its next one here when that is due, unless it is suspended (flag 8). Gives 1. The DLL's own mistake: for a light with
   several frames, skipFrames and an update interval of 0 it divides by 0, which ends the game. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "LightRGB.h"
extern "C" {
#include "Lightapi.h"
}

int _t3dLoadClipVertAWithUVGouraud2RGB(T3D_RENDERCONTEXT* context, int count, int r, int g, int b, unsigned int flags)
{
    T3DPoint* point;
    T3DPoint* end;
    T3DPoint* out;
    WorldLight** lights;
    WorldLight** lastLight;
    WorldLight* light;
    T3D_LIGHTINSTANCE* source;
    T3D_LIGHTDEFINITION* definition;
    float x, y, z;                      /* where the light is; for a directional one, the way it shines */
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
    lastLight = context->lights + context->lightCount;
    lights = context->lights;
    for (; lights < lastLight; lights++) {
        light = *lights;
        switch (light->type) {
        case 0x1F:
            if (flags & 0x200000) {
                x = ((DirectionalLight*)light)->normal.x;
                y = ((DirectionalLight*)light)->normal.y;
                z = ((DirectionalLight*)light)->normal.z;
                source = ((DirectionalLight*)light)->light;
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
                for (point = context->clipVertWorld; point < end; point++) {
                    shine = -(x * point->normal.x + y * point->normal.y + z * point->normal.z);
                    if (shine > 0.0f) {
                        point->r += (int)(shine * color.red * 255.0f);
                        point->g += (int)(shine * color.green * 255.0f);
                        point->b += (int)(shine * color.blue * 255.0f);
                    }
                }
            }
            break;
        case 0x1E:
            if ((flags & 0x40) && (T3D_POINTLIGHT*)light != context->torchPointLight) {
                x = ((T3D_POINTLIGHT*)light)->position.x;
                y = ((T3D_POINTLIGHT*)light)->position.y;
                z = ((T3D_POINTLIGHT*)light)->position.z;
                source = ((T3D_POINTLIGHT*)light)->light;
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
                scale = ((T3D_POINTLIGHT*)light)->radiusOfInfluence;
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
                        shine = t3dFloatInvSqrt(distanceSquared) * (dx * point->normal.x + dy * point->normal.y + dz * point->normal.z);
                        if (shine > 0.0f) {
                            shine = shine / (distanceSquared + 1.0f);
                            point->r += (int)(shine * color.red * 255.0f);
                            point->g += (int)(shine * color.green * 255.0f);
                            point->b += (int)(shine * color.blue * 255.0f);
                        }
                    }
                }
            }
            break;
        }
    }
    for (out = context->clipVertA, point = context->clipVertWorld; point < end; point++, out++) {
        out->r = point->r;
        out->g = point->g;
        out->b = point->b;
        out->u = point->u;
        out->v = point->v;
    }
    return 1;
}
