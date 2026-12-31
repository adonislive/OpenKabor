/* 0x10045810 _t3dLoadClipVertAWithXYZUVGouraud1RGB: as _t3dLoadClipVertAWithXYZGouraud1RGB 0x10044800, and the points get their texture
   places, taken from uv in order. Never used, as that one. Always gives 1. The DLL's own mistake: for a light with several frames,
   skipFrames and an update interval of 0 it divides by 0, which ends the game. The name is as in the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "LightRGB.h"
extern "C" {
#include "Lightapi.h"
}

int _t3dLoadClipVertAWithXYZUVGouraud1RGB(T3D_RENDERCONTEXT* context, T3D_XYZ* vertices, T3D_XYZ* world, T3D_POLYGON* polygon, void* uv, int r, int g, int b)
{
    T3DPoint* point;
    T3DPoint* end;
    T3DPoint* out;
    float (*texture)[2];
    unsigned int* number;
    unsigned int* lastNumber;
    int count, i;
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
    unsigned int next;

    point = context->clipVertWorld;
    out = context->clipVertA;
    count = polygon->numVertices;
    number = polygon->vertexIndexList;
    lastNumber = number + count;
    for (; number < lastNumber; number++) {
        i = *number;
        out->x = vertices[i].x;
        out->y = vertices[i].y;
        out->z = vertices[i].z;
        point->x = world[i].x;
        point->y = world[i].y;
        point->z = world[i].z;
        point->r = r;
        point->g = g;
        point->b = b;
        out++;
        point++;
    }
    nx = polygon->plane.normal.x;
    ny = polygon->plane.normal.y;
    nz = polygon->plane.normal.z;
    end = context->clipVertWorld + count;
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
                        next = delay - late;
                        if (next >= 0)                  /* always: next is unsigned; without the two tests the registers differ */
                            next += context->time;
                        source->nextUpdateTime = next;
                    } else {
                        source->currentFrame++;
                        if (source->currentFrame >= definition->numFrames)
                            source->currentFrame = 0;
                        next = source->updateInterval;
                        if (next >= 0)
                            next += context->time;
                        source->nextUpdateTime = next;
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
    texture = (float (*)[2])uv;
    for (out = context->clipVertA, point = context->clipVertWorld; point < end; point++, out++) {
        out->r = point->r;
        out->g = point->g;
        out->b = point->b;
        out->u = (*texture)[0];
        out->v = (*texture)[1];
        texture++;
    }
    return 1;
}
