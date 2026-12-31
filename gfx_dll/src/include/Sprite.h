/* Sprite.h -- all kinds of sprites in one header, for the functions that take any of them. It has no struct of its own: each kind is in the
   header it includes. "Sprite" is a hint from the Mac client's file list (SRC/database/Sprite.c); nothing in this DLL names the file. */
#ifndef SPRITE_H
#define SPRITE_H

#include "Zoneapi.h"
#include "2dsprite.h"
#include "3dsprite.h"
#include "Csprite.h"
#include "Dmsprite.h"
#include "Hsprite.h"

/* The type of a sprite: Object.h has the list. What stands in a sprite's place can also be a particle cloud (0x4d; in a definition the
   cloud's definition, 0x4c, the only one of the two that the functions of this folder know) or nothing (0). */

#endif
