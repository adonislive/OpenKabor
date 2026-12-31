/* t3dParseBinaryRenderInfo.h -- the reader of how a surface is drawn (the record is Renderinfo.h's), _t3dParseBinaryRenderInfo
   0x1002c1a0, for the fragment readers that call it. */
#ifndef T3DPARSEBINARYRENDERINFO_H
#define T3DPARSEBINARYRENDERINFO_H

#include "WorldFile.h"
#include "Renderinfo.h"

int __cdecl _t3dParseBinaryRenderInfo(T3D_BINARYLOADCONTEXT* file, char** at, T3D_RENDERINFO* to);    /* 0x1002c1a0 */

#endif
