/* 0x10046c00 _t3dPaint2DSprite: draws an actor whose sprite, the one the render context has at the moment, is a 2D sprite; number points
   to the actor's number. If the sprite is animated and its time has come, it goes on to the next frame. The picture is the one for the
   pitch and the heading it is seen from; its four corners are turned to the eye and go to t3dDeferPolygon 0x10066740. An actor is drawn
   only once in a picture. Gives what t3dDeferPolygon gives, or 1 when there is nothing to draw. The DLL's own mistakes: when the eye is
   less than 0.01 from the sprite but not exactly at it, the polygon's normal is made with a value that was never set; and with skipFrames
   and an update interval of 0 it divides by 0, which ends the game. The name is as in
   the Mac symbols. */
// COMPILE_FLAGS: /O2
#include "Paint2ds.h"

extern "C" int _t3dPaint2DSprite(T3D_WORLD* world, T3D_RENDERCONTEXT* context, unsigned int* number)
{
    int result = 1;
    int lit = context->field_288 != 0;      /* never: nothing sets it (T3ddev.h) */
    float toZ0 = context->worldToEye[0][2], toZ1 = context->worldToEye[1][2], toZ2 = context->worldToEye[2][2];
    float toX0 = context->worldToClipX[0], toX1 = context->worldToClipX[1], toX2 = context->worldToClipX[2];
    float toY0 = context->worldToClipY[0], toY1 = context->worldToClipY[1], toY2 = context->worldToClipY[2];
    T3D_ACTORINSTANCE* actor = (T3D_ACTORINSTANCE*)world->actorInstanceList[*number];
    Sprite2D* sprite = (Sprite2D*)context->sprite;
    T3D_LOCATION* location = &actor->location;
    Sprite2DDefinition* definition = sprite->definition;
    T3D_RENDERINFO* renderInfo = &sprite->renderInfo;
    unsigned int method;
    int h, p, r;
    float sh, ch, sp, cp, sr, cr, srsp, crsp;
    float m00, m01, m02, m10, m11, m12, m20, m21, m22;      /* the sprite's axes in the world */
    float n00, n01, n02, n10, n11, n12, n20, n21, n22;      /* the turned picture's axes in the sprite's */
    float offsetX, offsetY, offsetZ;
    float x, y, z;                                          /* the sprite, seen from the camera, by the axes of the world */
    float eyeX, eyeY, eyeZ;                                 /* the eye, seen from the sprite */
    float xx, yy, zz;
    double oldRow0, oldRow1;
    float flat, inverseFlat;                                /* by eyeX and eyeY alone: the distance squared, and 1 / the distance */
    float distance, inverse;                                /* the same with eyeZ */
    float angle;
    int exact;
    unsigned int late;
    SpritePitch* pitch;
    SpritePitch* lastPitch;
    SpriteHeading* heading;
    SpriteHeading* lastHeading;
    T3DPoint* points;
    T3DPoint* point;
    T3DPoint* out;
    T3DPoint* end;
    T3D_XYZ center;
    float width, height, depth;
    int kept;

    if (actor->lastRenderNumber == _t3dgGlobals.device.renderNumber)
        return result;
    method = renderInfo->renderMethod;
    if (method & 0x80000000)
        method = context->userDefinedRenderMethods[method & 0x7FFFFFFF];
    method &= ~0x20;                        /* light by each point's own normal (GOURAUD2, Renderinfo.h): these points have none */
    if (!method)
        goto done;
    if (lit && (method & 0xFF00))
        method = method & ~0xFF00 | 0x400;  /* any texture as TEXTURE4 */

    h = (int)location->heading & 511;
    p = (int)location->pitch & 511;
    r = (int)location->roll & 511;
    sh = t3dg_pMathVars->sine[h];
    ch = t3dg_pMathVars->cosine[h];
    sp = -t3dg_pMathVars->sine[p];
    cp = t3dg_pMathVars->cosine[p];
    sr = t3dg_pMathVars->sine[r];
    cr = t3dg_pMathVars->cosine[r];
    srsp = (sr * sp);
    crsp = (cr * sp);
    m00 = (cp * ch);
    m01 = (cp * sh);
    m02 = -sp;
    m10 = (srsp * ch) - (cr * sh);
    m11 = (cr * ch) + (srsp * sh);
    m12 = (sr * cp);
    m20 = (crsp * ch) + (sr * sh);
    m21 = (crsp * sh) - (sr * ch);
    m22 = (cr * cp);

    offsetX = context->minusCameraX;
    offsetY = context->minusCameraY;
    offsetZ = context->minusCameraZ;
    x = offsetX + location->position.x;
    y = offsetY + location->position.y;
    z = offsetZ + location->position.z;
    eyeX = -(x * m00 + y * m01 + z * m02);
    eyeY = -(x * m10 + y * m11 + z * m12);
    eyeZ = -(x * m20 + y * m21 + z * m22);

    if (definition->numFrames > 1 && sprite->nextUpdateTime < world->time && !(sprite->flags & 8)) {
        if (sprite->skipFrames) {
            unsigned int delay = sprite->updateInterval;

            late = context->time - sprite->nextUpdateTime;
            if (late > delay * 16) {
                unsigned int steps = late / delay;

                sprite->currentFrame += steps + 1;
                sprite->currentFrame %= definition->numFrames;
                late -= steps * delay;
            } else {
                while (late > delay) {
                    sprite->currentFrame++;
                    if (sprite->currentFrame >= definition->numFrames)
                        sprite->currentFrame = 0;
                    late -= delay;
                }
                sprite->currentFrame++;
                if (sprite->currentFrame >= definition->numFrames)
                    sprite->currentFrame = 0;
            }
            sprite->nextUpdateTime = context->time - late + delay;
        } else {
            sprite->currentFrame++;
            if (sprite->currentFrame >= definition->numFrames)
                sprite->currentFrame = 0;
            sprite->nextUpdateTime = sprite->updateInterval + world->time;
        }
    }

    yy = eyeY * eyeY;
    flat = eyeX * eyeX + yy;
    inverseFlat = t3dFloatInvSqrt(flat);
    pitch = definition->pitchViews;
    if (definition->numPitchViews > 1) {
        if (flat > 0.0001) {
            angle = t3dAngleArcTangentFloat(eyeZ, inverseFlat * flat, &exact);
            if (angle > 256.0f)
                angle -= 512.0f;
        } else if (eyeZ > 0.0f)
            angle = 128.0f;                 /* from straight above; 512 to the circle */
        else
            angle = -128.0f;                /* from straight below */
        lastPitch = pitch + definition->numPitchViews - 1;
        while (pitch < lastPitch && angle >= pitch->lastAngle)
            pitch++;
    }
    if (pitch->numHeadingViews == 1) {
        renderInfo->simpleSprite = *pitch->headingViews->bmInfoList[sprite->currentFrame];
    } else {
        if (flat > 0.0001)
            angle = t3dAngleArcTangentFloat(eyeY, -eyeX, &exact);
        else
            angle = 0.0f;
        heading = pitch->headingViews;
        lastHeading = heading + pitch->numHeadingViews - 1;
        while (heading < lastHeading && angle >= heading->lastAngle)
            heading++;
        renderInfo->simpleSprite = *heading->bmInfoList[sprite->currentFrame];
    }

    points = context->clipVertWorld;
    if (context->maxClipVertices < 10) {    /* never: t3dCreateRenderContext 0x1005ec10 makes room for 32 */
        _t3dDestroyClippingLists(context);
        result = _t3dCreateClippingLists(context, 26);
        if (result < 0)
            goto done;
    }
    zz = eyeZ * eyeZ;
    distance = zz + flat;
    center = sprite->centerOffset;
    if (!pitch->topOrBottom) {
        if (distance > 0.0001) {
            inverse = t3dFloatInvSqrt(distance);
            n00 = inverse * eyeX;
            n01 = inverse * eyeY;
            n02 = inverse * eyeZ;
            n12 = 0.0f;
            if (flat > 0.0001) {
                n10 = -(inverseFlat * eyeY);
                n11 = inverseFlat * eyeX;
                n20 = -(n00 * inverseFlat * eyeZ);
                n21 = -(n01 * inverseFlat * eyeZ);
                n22 = inverse / inverseFlat;
            } else {
                n10 = 0.0f;
                n11 = 1.0f;
                n20 = -(inverse * eyeZ);
                n21 = 0.0f;
                n22 = 0.0f;
            }
        }
        width = definition->horizontalScale * actor->scaleFactor;
        height = definition->verticalScale * actor->scaleFactor;
        point = points;
        point->x = center.x;
        point->y = center.y - width;
        point->z = center.z - height;
        point++;
        point->x = center.x;
        point->y = center.y - width;
        point->z = center.z + height;
        point++;
        point->x = center.x;
        point->y = center.y + width;
        point->z = center.z + height;
        point++;
        point->x = center.x;
        point->y = center.y + width;
        point->z = center.z - height;
    } else {
        if (distance > 0.0001) {
            inverse = t3dFloatInvSqrt(distance);
            yy = zz + yy;
            n10 = 0.0f;
            n20 = inverse * eyeX;
            n21 = inverse * eyeY;
            n22 = eyeZ < 0.0f ? -(inverse * eyeZ) : inverse * eyeZ;
            if (yy > 0.0001) {
                xx = t3dFloatInvSqrt(yy);
                n00 = inverse / xx;
                n01 = -(xx * n21 * eyeX);
                n02 = -(xx * n22 * eyeX);
                n11 = eyeZ < 0.0f ? -(xx * eyeZ) : xx * eyeZ;
                n12 = -(xx * eyeY);
            } else {
                n02 = -n22;
                n11 = 1.0f;
                n00 = 0.0f;
                n01 = 0.0f;
                n12 = 0.0f;
            }
        }
        depth = definition->depthScale * actor->scaleFactor;
        width = definition->horizontalScale * actor->scaleFactor;
        point = points;
        if (eyeZ >= 0.0f) {
            point->x = center.x + depth;
            point->y = center.y - width;
            point->z = center.z;
            point++;
            point->x = center.x - depth;
            point->y = center.y - width;
            point->z = center.z;
            point++;
            point->x = center.x - depth;
            point->y = center.y + width;
            point->z = center.z;
            point++;
            point->x = center.x + depth;
            point->y = center.y + width;
            point->z = center.z;
        } else {
            point->x = center.x - depth;
            point->y = center.y - width;
            point->z = center.z;
            point++;
            point->x = center.x + depth;
            point->y = center.y - width;
            point->z = center.z;
            point++;
            point->x = center.x + depth;
            point->y = center.y + width;
            point->z = center.z;
            point++;
            point->x = center.x - depth;
            point->y = center.y + width;
            point->z = center.z;
        }
    }
    if (distance > 0.0001) {
        eyeX = m02;
        eyeY = m12;
        oldRow0 = m00;
        oldRow1 = m10;
        m00 = n00 * m00 + n01 * m10 + n02 * m20;
        m10 = (n10 * oldRow0) + (n11 * m10) + (n12 * m20);
        m20 = (n20 * oldRow0) + (n21 * oldRow1) + (n22 * m20);
        oldRow0 = m01;
        oldRow1 = m11;
        m01 = (n00 * m01) + (n01 * m11) + (n02 * m21);
        m11 = (n10 * oldRow0) + (n11 * m11) + (n12 * m21);
        m21 = (n20 * oldRow0) + (n21 * oldRow1) + (n22 * m21);
        m02 = (n00 * m02) + (n01 * m12) + (n02 * m22);
        m12 = (n10 * eyeX) + (n11 * m12) + (n12 * m22);
        m22 = (n20 * eyeX) + (n21 * eyeY) + (n22 * m22);
    }
    for (point = points; point < points + 4; point++) {
        float px = point->x, py = point->y, pz = point->z;

        point->x = px * m00 + py * m10 + pz * m20 + location->position.x;
        point->y = px * m01 + py * m11 + pz * m21 + location->position.y;
        point->z = px * m02 + py * m12 + pz * m22 + location->position.z;
    }
    /* TEXTURE5, TEXTURE4 and TEXTURE2: the whole picture on the four corners */
    if ((method & 0xFF00) == 0x500 || (method & 0xFF00) == 0x400 || (method & 0xFF00) == 0x200) {
        points[0].u = 0.0f;
        points[0].v = 0.0f;
        points[1].u = 0.0f;
        points[1].v = 1.0f;
        points[2].u = 1.0f;
        points[2].v = 1.0f;
        points[3].u = 1.0f;
        points[3].v = 0.0f;
    }
    out = context->clipVertA;
    point = context->clipVertWorld;
    end = out + 4;
    for (; out < end; out++, point++) {
        float px = offsetX + point->x, py = offsetY + point->y, pz = offsetZ + point->z;

        out->x = px * toX0 + py * toX1 + pz * toX2;
        out->y = px * toY0 + py * toY1 + pz * toY2;
        out->z = px * toZ0 + py * toZ1 + pz * toZ2;
    }
    if (distance != 0.0f) {
        context->normal.x = -(inverse * x);
        context->normal.y = -(inverse * y);
        context->normal.z = -(inverse * z);
    } else {
        context->normal.x = 0.0f;
        context->normal.y = 0.0f;
        context->normal.z = 0.0f;
    }
    kept = t3dDeferPolygon(context, NULL, 4, renderInfo, method);
    if (kept > 0)
        context->polygonCount++;
    result = kept;      /* kept in a variable of its own: with result alone VC6 gives the actor another register */
done:
    actor->lastRenderNumber = _t3dgGlobals.device.renderNumber;
    return result;
}
