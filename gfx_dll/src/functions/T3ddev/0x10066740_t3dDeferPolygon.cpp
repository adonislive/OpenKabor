/* 0x10066740 t3dDeferPolygon: cuts a polygon to what the camera sees, lights it and keeps it as triangles that are drawn later. Its points are
   those of polygon; without one, the count points that the render context's clipping lists hold already. flags is the render method
   (Renderinfo.h); with 0x40000000 the points in those lists have their colors already and are not lit. Where the texture has a palette of
   finer textures, up to three more triangles lie over each one, one for each finer texture at its corners. When a table is full, what
   waits is drawn first. Gives 1; 0 when the camera sees nothing of it or there is still no room; -1 when the texture is of an unknown
   kind, or for a colored polygon with a texture that has more points than the clipping lists have room for (_t3dClipPolygonXYZUVIRGB
   0x10043030; the DLL's own have 3 or 4).
   A directional light with several frames goes on to its next one here when that is due.
   The DLL's own mistakes: the test for room in deferred_polygon_table (15000) counts one place for each triangle, not the up to three more. When
   the table is nearly full, those are written past its end, over d3d_additive_point_vertex_count and the points of the solid lines. And for a
   directional light with several frames, skipFrames and an update interval of 0 it divides by 0, which ends the game. */
// COMPILE_FLAGS: /O2
#include "T3ddev.h"
extern "C" {
#include "Lightapi.h"
}
#include "Renderinfo.h"
extern "C" {
#include "Ssprite.h"
}

extern "C" int t3dDeferPolygon(T3D_RENDERCONTEXT* context, T3D_POLYGON* polygon, int count, T3D_RENDERINFO* renderInfo, unsigned int flags)
{
    int result = 1;
    T3D_tagBMINFO* texture = NULL;
    int bTextured = (flags & 0xFF00) != 0;
    int bAlphaTest = flags & 0x80;
    int bColored = flags & 0x40000000;
    int bAdditive = 0;
    int bTransparent, bTint, bLit, bPointNormals;
    int red, green, blue, alpha, blend, pointCount, i;
    float scaleX, scaleY, centerX, centerY, scaleZ, nearZ, rhw;
    T3DPoint* points;
    T3DPoint* end;
    D3DTLVERTEX2* vertex;
    T3DDeferredPolygon* deferred;
    unsigned int palette;
    int fog;

    switch (renderInfo->kind) {
    case 0:
        bTransparent = flags & 0x1000000;
        if (bTransparent)
            bAdditive = flags & 0x100000;
        else
            bAdditive = 0;
        bTint = 0;
        break;
    case 1:
        bTransparent = 0;
        bAdditive = 0;
        if (renderInfo->flags & 1)
            bTint = 1;
        break;
    case 2:
        bTransparent = 1;
        bAdditive = 0;
        if (renderInfo->flags & 1)
            bTint = 1;
        break;
    case 3:
        bTransparent = 1;
        bAdditive = 1;
        if (renderInfo->flags & 1)
            bTint = 1;
        break;
    }
    if (!bColored) {
        bLit = 1;
        if (flags & 0x40)
            bPointNormals = flags & 0x20;           /* each point has its own normal; else one for the whole polygon */
        else
            bPointNormals = 0;
    } else {
        bLit = 0;
        bPointNormals = 0;
    }
    if (bLit) {
        switch (flags & 0x1C) {                     /* the light its points have to begin with */
        case 4:
            red = 255;
            green = 255;
            blue = 255;
            break;
        case 0:
            red = 0;
            green = 0;
            blue = 0;
            break;
        case 8:
            red = (int)(renderInfo->constantIntensity * 255.0f);
            green = red;
            blue = red;
            break;
        case 0x10:
            red = (int)(context->ambientRed * 255.0f);
            green = (int)(context->ambientGreen * 255.0f);
            blue = (int)(context->ambientBlue * 255.0f);
            break;
        case 0x14:
            red = (int)(context->ambientRed * renderInfo->ambientScaler * 255.0f);
            green = (int)(context->ambientGreen * renderInfo->ambientScaler * 255.0f);
            blue = (int)(context->ambientBlue * renderInfo->ambientScaler * 255.0f);
            break;
        }
        if (flags & 0x200000) {
            if (!(flags & 0x20)) {
                WorldLight** light = context->lights;
                WorldLight** lastLight = light + context->lightCount;

                for (; light < lastLight; light++) {
                    DirectionalLight* current = (DirectionalLight*)*light;
                    T3D_COLOR color;
                    float angle;
                    T3D_LIGHTINSTANCE* source;
                    T3D_LIGHTDEFINITION* definition;

                    if (current->type != 0x1F)
                        break;
                    source = current->light;
                    definition = source->definition;
                    if (definition->numFrames > 1) {
                        if (source->nextUpdateTime < context->time && !(source->flags & 8)) {
                            if (source->skipFrames) {
                                unsigned int delay = source->updateInterval;
                                unsigned int late = context->time - source->nextUpdateTime;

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
                                source->nextUpdateTime = context->time + delay - late;
                            } else {
                                source->currentFrame++;
                                if (source->currentFrame >= definition->numFrames)
                                    source->currentFrame = 0;
                                source->nextUpdateTime = source->updateInterval + context->time;
                            }
                        }
                        if (source->definition->colors)
                            color = source->definition->colors[source->currentFrame];
                        else {
                            float intensity = source->definition->intensity.list[source->currentFrame];

                            color.red = intensity;
                            color.green = intensity;
                            color.blue = intensity;
                        }
                    } else {
                        if (definition->colors)
                            color = definition->colors[0];
                        else {
                            float intensity = definition->intensity.value;

                            color.red = intensity;
                            color.green = intensity;
                            color.blue = intensity;
                        }
                    }
                    angle = -(context->normal.x * current->normal.x + context->normal.y * current->normal.y + context->normal.z * current->normal.z);
                    if (angle > 0.0f) {
                        int r, g, b;

                        convertFloatToInt(angle * color.red * 255.0f, &r);
                        convertFloatToInt(angle * color.green * 255.0f, &g);
                        convertFloatToInt(angle * color.blue * 255.0f, &b);
                        red += r;
                        green += g;
                        blue += b;
                    }
                }
            } else {
                bLit = 1;
            }
        }
    }

    if (bTextured) {
        if (bLit) {
            if (polygon) {
                if (!bPointNormals) {
                    if (_t3dLoadClipVertAWithXYZUVGouraud1RGB(context, context->polygonPoints, polygon->vertexList, polygon, renderInfo->uvList,
                                                              red, green, blue) < 0) {
                        result = -1;
                        goto done;
                    }
                } else {
                    if (_t3dLoadClipVertAWithXYZUVGouraud2RGB(context, context->polygonPoints, polygon->vertexList, polygon, renderInfo->uvList,
                                                              red, green, blue) < 0) {
                        result = -1;
                        goto done;
                    }
                }
                count = polygon->numVertices;
            } else {
                if (!bPointNormals) {
                    if (_t3dLoadClipVertAWithUVGouraud1RGB(context, count, &context->normal, red, green, blue) < 0) {
                        result = -1;
                        goto done;
                    }
                } else {
                    if (_t3dLoadClipVertAWithUVGouraud2RGB(context, count, red, green, blue, flags) < 0) {
                        result = -1;
                        goto done;
                    }
                }
            }
            pointCount = _t3dClipPolygonXYZUVIRGB(context, count, &points);
            if (pointCount < 0) {
                result = -1;
                goto done;
            }
            if (context->torchRed > 0.0f || context->torchGreen > 0.0f || context->torchBlue > 0.0f) {
                if (!bPointNormals) {
                    if (_t3dCalculateVertexIntensityTorchGouraud1RGB(context, points, pointCount, &context->normal) < 0) {
                        result = -1;
                        goto done;
                    }
                } else {
                    if (_t3dCalculateVertexIntensityTorchGouraud2RGB(context, points, pointCount) < 0) {
                        result = -1;
                        goto done;
                    }
                }
            }
        } else {
            if (bColored) {
                pointCount = _t3dClipPolygonXYZUVIRGB(context, count, &points);
            } else {
                if (polygon) {
                    if (_t3dLoadClipVertAWithXYZUV(context, context->polygonPoints, polygon, renderInfo->uvList) < 0) {
                        result = -1;
                        goto done;
                    }
                    count = polygon->numVertices;
                } else {
                    if (_t3dLoadClipVertAWithUV(context, count) < 0) {
                        result = -1;
                        goto done;
                    }
                }
                pointCount = _t3dClipPolygonXYZUV(context, count, &points);
            }
            if (pointCount < 0) {
                result = -1;
                goto done;
            }
        }
        if (pointCount == 0) {
            result = 0;
            goto done;
        }
        int type = renderInfo->simpleSprite->type;

        switch (type) {
        case 0x1B:
            texture = (T3D_tagBMINFO*)renderInfo->simpleSprite;
            break;
        case 6:
            texture = *((SimpleSprite*)renderInfo->simpleSprite)->currentBMInfo;
            break;
        default:
            result = -1;
            goto done;
        }
    } else {
        if (bLit) {
            if (polygon) {
                if (!bPointNormals) {
                    if (_t3dLoadClipVertAWithXYZGouraud1RGB(context, context->polygonPoints, polygon->vertexList, polygon, red, green, blue) < 0) {
                        result = -1;
                        goto done;
                    }
                } else {
                    if (_t3dLoadClipVertAWithXYZGouraud2RGB(context, context->polygonPoints, polygon->vertexList, polygon, red, green, blue) < 0) {
                        result = -1;
                        goto done;
                    }
                }
                count = polygon->numVertices;
            } else {
                if (!bPointNormals) {
                    if (_t3dLoadClipVertAWithGouraud1RGB(context, count, &context->normal, red, green, blue) < 0) {
                        result = -1;
                        goto done;
                    }
                } else {
                    if (_t3dLoadClipVertAWithGouraud2RGB(context, count, red, green, blue, flags) < 0) {
                        result = -1;
                        goto done;
                    }
                }
            }
            pointCount = _t3dClipPolygonXYZIRGB(context, count, &points);
            if (pointCount < 0) {
                result = -1;
                goto done;
            }
            if (context->torchRed > 0.0f || context->torchGreen > 0.0f || context->torchBlue > 0.0f) {
                if (!bPointNormals) {
                    if (_t3dCalculateVertexIntensityTorchGouraud1RGB(context, points, pointCount, &context->normal) < 0) {
                        result = -1;
                        goto done;
                    }
                } else {
                    if (_t3dCalculateVertexIntensityTorchGouraud2RGB(context, points, pointCount) < 0) {
                        result = -1;
                        goto done;
                    }
                }
            }
        } else {
            if (bColored) {
                pointCount = _t3dClipPolygonXYZIRGB(context, count, &points);
                if (pointCount < 0) {
                    result = -1;
                    goto done;
                }
            } else {
                if (polygon) {
                    if (_t3dLoadClipVertAWithXYZ(context, context->polygonPoints, polygon) < 0) {
                        result = -1;
                        goto done;
                    }
                    count = polygon->numVertices;
                }
                pointCount = _t3dClipPolygonXYZIRGB(context, count, &points);
                if (pointCount < 0) {
                    result = -1;
                    goto done;
                }
            }
        }
        if (pointCount == 0) {
            result = 0;
            goto done;
        }
    }

    scaleX = context->scaleX;
    scaleY = context->scaleY;
    end = points + pointCount;
    if (bTint) {
        T3DPoint* point;

        for (point = points; point < end; point++) {
            point->r = (point->r * renderInfo->color.r) >> 8;
            point->g = (point->g * renderInfo->color.g) >> 8;
            point->b = (point->b * renderInfo->color.b) >> 8;
        }
    }
    switch (renderInfo->kind) {         /* 1, solid with a tint, sets no alpha: it is chance, but only a finer texture over it depends on it */
    case 0:
        if (!bTransparent)
            alpha = 255;
        else if (bAdditive)
            alpha = (((flags >> 16) & 0xF) + 1) * 255 / 16;
        else
            alpha = ((flags >> 16) & 0xF) * 255 / 16;
        break;
    case 2:
    case 3:
        alpha = renderInfo->alpha;
        break;
    }

    switch (_t3dgGlobals.device.type) {
    case T3D_DEVICE_D3D:
        centerX = scaleX + context->left;
        centerY = scaleY + context->top;
        scaleZ = context->scaleZ;
        nearZ = context->nearZ;
        blend = 0;
        if (!bTransparent && !bAlphaTest) {
            if (deferred_polygon_count + pointCount - 2 > 15000) {
                t3dRenderDeferredPolygons();
                if (deferred_polygon_count + pointCount - 2 > 15000) {
                    result = 0;
                    goto done;
                }
            }
            if (d3d_vertex_count + (pointCount - 2) * 3 > 20000) {
                t3dRenderDeferredPolygons();
                if (d3d_vertex_count + (pointCount - 2) * 3 > 20000) {
                    result = 0;
                    goto done;
                }
            }
            if (bTextured) {
                T3DPoint* point;

                g_pD3DVertexBuffer->Lock(d3d_vertex_count * sizeof(D3DTLVERTEX2), pointCount * sizeof(D3DTLVERTEX2), (BYTE**)&vertex,
                                         (d3d_vertex_count ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD) | D3DLOCK_NOSYSLOCK);
                for (point = points; point < end; point++, vertex++) {
                    rhw = 1.0f / point->z;

                    vertex->x = rhw * point->x * scaleX + centerX;
                    vertex->y = centerY - rhw * point->y * scaleY;
                    vertex->z = scaleZ - rhw * nearZ * scaleZ;
                    vertex->rhw = rhw;
                    vertex->color = T3D_RGBA_MAKE(point->r, point->g, point->b, alpha);
                    fog = max(0, min(255, (int)((point->z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                    vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                    vertex->tu = point->u;
                    vertex->tv = point->v;
                }
            } else {
                T3DPoint* point;

                g_pD3DVertexBuffer->Lock(d3d_vertex_count * sizeof(D3DTLVERTEX2), pointCount * sizeof(D3DTLVERTEX2), (BYTE**)&vertex,
                                         (d3d_vertex_count ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD) | D3DLOCK_NOSYSLOCK);
                for (point = points; point < end; point++, vertex++) {
                    rhw = 1.0f / point->z;

                    vertex->x = rhw * point->x * scaleX + centerX;
                    vertex->y = centerY - rhw * point->y * scaleY;
                    vertex->z = scaleZ - rhw * nearZ * scaleZ;
                    vertex->rhw = rhw;
                    vertex->color = T3D_RGBA_MAKE(point->r, point->g, point->b, alpha);
                    fog = max(0, min(255, (int)((point->z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                    vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                }
            }
            g_pD3DVertexBuffer->Unlock();
            for (i = 0; i < pointCount - 2; i++) {
                deferred = &deferred_polygon_table[deferred_polygon_count];
                deferred_polygon_count++;
                deferred->flags = 0;
                deferred->pointCount = 3;
                deferred->indices = &d3d_vertex_index_table[d3d_vertex_index_count];
                deferred->indices[0] = d3d_vertex_count;
                deferred->indices[1] = d3d_vertex_count + i + 1;
                deferred->indices[2] = d3d_vertex_count + i + 2;
                d3d_vertex_index_count += 3;
                deferred->details = 0;
                if (bTextured) {
                    if (texture->bDetailPalette == 1) {
                        palette = texture->detailPalette;
                        if (texture == g_DetailPaletteInfo[palette].texture && g_DetailPaletteInfo[palette].texture) {
                            int height = g_DetailPaletteInfo[palette].height;
                            int width = g_DetailPaletteInfo[palette].width;
                            unsigned char* map = g_DetailPaletteInfo[palette].map;
                            unsigned char a, b, c;
                            DWORD details;

                            a = map[((unsigned int)(int)((float)height * points[0].v) % height) * width
                                    + (unsigned int)(int)((float)width * points[0].u) % width];
                            b = map[((unsigned int)(int)((float)height * points[i + 1].v) % height) * width
                                    + (unsigned int)(int)((float)width * points[i + 1].u) % width];
                            c = map[((unsigned int)(int)((float)height * points[i + 2].v) % height) * width
                                    + (unsigned int)(int)((float)width * points[i + 2].u) % width];
                            deferred->details = 0;
                            deferred->next = texture->polygons;
                            texture->polygons = deferred;
                            mark_texture_as_used(texture);
                            if (a < g_DetailPaletteInfo[palette].count) {
                                T3DDeferredPolygon* detail;
                                int detail0, detail1, detail2;

                                detail = &deferred_polygon_table[deferred_polygon_count];
                                deferred_polygon_count++;
                                detail->flags = 0;
                                detail->pointCount = 3;
                                detail->indices = &d3d_vertex_index_table[d3d_vertex_index_count];
                                detail->indices[0] = d3d_vertex_count;
                                detail->indices[1] = d3d_vertex_count + i + 1;
                                detail->indices[2] = d3d_vertex_count + i + 2;
                                d3d_vertex_index_count += 3;
                                detail0 = a | 0x80;
                                detail1 = b == a ? detail0 : a;
                                detail2 = c == a ? detail0 : a;
                                details = T3D_DETAIL_MAKE(palette + 1, detail0, detail1, detail2);
                                detail->details = *(float*)&details;
                                detail->texture = g_DetailPaletteInfo[palette].details[a].texture;
                                detail->next = g_DetailPaletteInfo[palette].details[a].texture->polygons;
                                g_DetailPaletteInfo[palette].details[a].texture->polygons = detail;
                                mark_texture_as_used(g_DetailPaletteInfo[palette].details[a].texture);
                            }
                            if (b != a && b < g_DetailPaletteInfo[palette].count) {
                                T3DDeferredPolygon* detail;
                                int detail0, detail1, detail2;

                                detail = &deferred_polygon_table[deferred_polygon_count];
                                deferred_polygon_count++;
                                detail->flags = 0;
                                detail->pointCount = 3;
                                detail->indices = &d3d_vertex_index_table[d3d_vertex_index_count];
                                detail->indices[0] = d3d_vertex_count;
                                detail->indices[1] = d3d_vertex_count + i + 1;
                                detail->indices[2] = d3d_vertex_count + i + 2;
                                d3d_vertex_index_count += 3;
                                detail0 = b;
                                detail1 = b | 0x80;
                                detail2 = b == c ? detail1 : b;
                                details = T3D_DETAIL_MAKE(palette + 1, detail0, detail1, detail2);
                                detail->details = *(float*)&details;
                                detail->texture = g_DetailPaletteInfo[palette].details[b].texture;
                                detail->next = g_DetailPaletteInfo[palette].details[b].texture->polygons;
                                g_DetailPaletteInfo[palette].details[b].texture->polygons = detail;
                                mark_texture_as_used(g_DetailPaletteInfo[palette].details[b].texture);
                            }
                            if (c != a && c != b && c < g_DetailPaletteInfo[palette].count) {
                                T3DDeferredPolygon* detail;
                                int detail0, detail1, detail2;

                                detail = &deferred_polygon_table[deferred_polygon_count];
                                deferred_polygon_count++;
                                detail->flags = 0;
                                detail->pointCount = 3;
                                detail->indices = &d3d_vertex_index_table[d3d_vertex_index_count];
                                detail->indices[0] = d3d_vertex_count;
                                detail->indices[1] = d3d_vertex_count + i + 1;
                                detail->indices[2] = d3d_vertex_count + i + 2;
                                d3d_vertex_index_count += 3;
                                detail0 = c;
                                detail1 = c;
                                detail2 = c | 0x80;
                                details = T3D_DETAIL_MAKE(palette + 1, detail0, detail1, detail2);
                                detail->details = *(float*)&details;
                                detail->texture = g_DetailPaletteInfo[palette].details[c].texture;
                                detail->next = g_DetailPaletteInfo[palette].details[c].texture->polygons;
                                g_DetailPaletteInfo[palette].details[c].texture->polygons = detail;
                                mark_texture_as_used(g_DetailPaletteInfo[palette].details[c].texture);
                            }
                        } else {
                            deferred->next = texture->polygons;
                            texture->polygons = deferred;
                            mark_texture_as_used(texture);
                        }
                    } else {
                        deferred->next = texture->polygons;
                        texture->polygons = deferred;
                        mark_texture_as_used(texture);
                    }
                } else {
                    deferred->next = _t3dgGlobals.device.polygons;
                    _t3dgGlobals.device.polygons = deferred;
                }
            }
            d3d_vertex_count += pointCount;
        } else {
            T3DPoint* point;

            if (deferred_trans_polygon_count + pointCount - 2 >= 15000) {
                _t3dRenderBuffer(0);
                t3dRenderDeferredPolygons();
                t3dRenderTransDeferredPolygons();
                _t3dRenderBuffer(1);
                t3dRenderTranslDeferredPolygons();
                if (deferred_trans_polygon_count + pointCount - 2 >= 15000) {
                    result = 0;
                    goto done;
                }
            }
            if (d3d_trans_vertex_count + (pointCount - 2) * 3 > 20000) {
                _t3dRenderBuffer(0);
                t3dRenderDeferredPolygons();
                t3dRenderTransDeferredPolygons();
                _t3dRenderBuffer(1);
                t3dRenderTranslDeferredPolygons();
                if (d3d_trans_vertex_count + (pointCount - 2) * 3 > 20000) {
                    result = 0;
                    goto done;
                }
            }
            if (bTextured) {
                if (!bAdditive) {
                    g_pD3DTransVertexBuffer->Lock(d3d_trans_vertex_count * sizeof(D3DTLVERTEX2), pointCount * sizeof(D3DTLVERTEX2), (BYTE**)&vertex,
                                                  (d3d_trans_vertex_count ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD) | D3DLOCK_NOSYSLOCK);
                    for (point = points; point < end; point++, vertex++) {
                        rhw = 1.0f / point->z;

                        vertex->x = rhw * point->x * scaleX + centerX;
                        vertex->y = centerY - rhw * point->y * scaleY;
                        vertex->z = scaleZ - rhw * nearZ * scaleZ;
                        vertex->rhw = rhw;
                        vertex->color = T3D_RGBA_MAKE(point->r, point->g, point->b, alpha);
                        fog = max(0, min(255, (int)((point->z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                        vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                        vertex->tu = point->u;
                        vertex->tv = point->v;
                    }
                } else {
                    g_pD3DTransVertexBuffer->Lock(d3d_trans_vertex_count * sizeof(D3DTLVERTEX2), pointCount * sizeof(D3DTLVERTEX2), (BYTE**)&vertex,
                                                  (d3d_trans_vertex_count ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD) | D3DLOCK_NOSYSLOCK);
                    for (point = points; point < end; point++, vertex++) {
                        rhw = 1.0f / point->z;

                        vertex->x = rhw * point->x * scaleX + centerX;
                        vertex->y = centerY - rhw * point->y * scaleY;
                        vertex->z = scaleZ - rhw * nearZ * scaleZ;
                        vertex->rhw = rhw;
                        vertex->color = T3D_RGBA_MAKE((point->r * alpha) >> 8, (point->g * alpha) >> 8, (point->b * alpha) >> 8, 255);
                        fog = max(0, min(255, (int)((point->z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                        vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                        vertex->tu = point->u;
                        vertex->tv = point->v;
                    }
                }
            } else {
                if (!bAdditive) {
                    g_pD3DTransVertexBuffer->Lock(d3d_trans_vertex_count * sizeof(D3DTLVERTEX2), pointCount * sizeof(D3DTLVERTEX2), (BYTE**)&vertex,
                                                  (d3d_trans_vertex_count ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD) | D3DLOCK_NOSYSLOCK);
                    for (point = points; point < end; point++, vertex++) {
                        rhw = 1.0f / point->z;

                        vertex->x = rhw * point->x * scaleX + centerX;
                        vertex->y = centerY - rhw * point->y * scaleY;
                        vertex->z = scaleZ - rhw * nearZ * scaleZ;
                        vertex->rhw = rhw;
                        vertex->color = T3D_RGBA_MAKE(point->r, point->g, point->b, alpha);
                        fog = max(0, min(255, (int)((point->z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                        vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                    }
                } else {
                    g_pD3DTransVertexBuffer->Lock(d3d_trans_vertex_count * sizeof(D3DTLVERTEX2), pointCount * sizeof(D3DTLVERTEX2), (BYTE**)&vertex,
                                                  (d3d_trans_vertex_count ? D3DLOCK_NOOVERWRITE : D3DLOCK_DISCARD) | D3DLOCK_NOSYSLOCK);
                    for (point = points; point < end; point++, vertex++) {
                        rhw = 1.0f / point->z;

                        vertex->x = rhw * point->x * scaleX + centerX;
                        vertex->y = centerY - rhw * point->y * scaleY;
                        vertex->z = scaleZ - rhw * nearZ * scaleZ;
                        vertex->rhw = rhw;
                        vertex->color = T3D_RGBA_MAKE((point->r * alpha) >> 8, (point->g * alpha) >> 8, (point->b * alpha) >> 8, 255);
                        fog = max(0, min(255, (int)((point->z - _t3dgGlobals.device.fogStart) * _t3dgGlobals.device.fogScale)));
                        vertex->specular = T3D_RGBA_MAKE(0, 0, 0, 255 - fog);
                    }
                }
            }
            g_pD3DTransVertexBuffer->Unlock();
            if (bTransparent)
                blend = bAdditive ? 4 : 2;
            if (bAlphaTest)
                blend |= 8;
            for (i = 0; i < pointCount - 2; i++) {
                deferred = &deferred_trans_polygon_table[deferred_trans_polygon_count];
                deferred_trans_polygon_count++;
                deferred->flags = blend;
                deferred->pointCount = 3;
                deferred->indices = &d3d_trans_vertex_index_table[d3d_trans_vertex_index_count];
                deferred->indices[0] = d3d_trans_vertex_count;
                deferred->indices[1] = d3d_trans_vertex_count + i + 1;
                deferred->indices[2] = d3d_trans_vertex_count + i + 2;
                d3d_trans_vertex_index_count += 3;
                deferred->details = 0;
                if (bTextured) {
                    if (blend == 8) {
                        deferred->next = texture->transPolygons;
                        deferred->texture = texture;
                        texture->transPolygons = deferred;
                    } else {
                        deferred->next = texture->translPolygons;
                        deferred->texture = texture;
                        texture->translPolygons = deferred;
                    }
                    mark_texture_as_used(texture);
                } else {
                    deferred->next = _t3dgGlobals.device.translPolygons;
                    deferred->texture = NULL;
                    _t3dgGlobals.device.translPolygons = deferred;
                }
            }
            d3d_trans_vertex_count += pointCount;
        }
        break;
    }
done:
    return result;
}
