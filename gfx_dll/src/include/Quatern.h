/* Quatern.h -- the quaternion functions' shared parts. "Quatern" is a hint from the Mac client's file list
   (SRC/support/Quatern.c); nothing in this DLL names the file. Angles are 512 to the circle.
   A quaternion of length 1 stands for a turn: w is the cosine of half the angle, and x, y, z are the axis times the sine of half the angle.
   All four parts with the other sign stand for the same turn. It turns a point the way t3dRotatePointCCWAboutQuaternion 0x1007d6c0 does:
   around the z axis, x goes towards y. The DLL uses them for the frames of tracks and the parts of hierarchical sprites; eqgame calls none
   of these functions. */
#ifndef QUATERN_H
#define QUATERN_H

/* w first: t3dMultQuaternion and t3dEulerToQuaternion put the product of the cosines there. A record and not four
   loose floats: t3dSlerpQuaternions (0x1007d7e0) copies one whole. */
typedef struct T3D_QUATERNION {         /* the name is the Mac and PPC clients' */
    float w;                            /* 0x00 */
    float x;                            /* 0x04 */
    float y;                            /* 0x08 */
    float z;                            /* 0x0C */
} T3D_QUATERNION;

float t3dFloatSine(float angle);                                                                    /* 0x1007c0a0 */
float t3dFloatCosine(float angle);                                                                  /* 0x1007c130 */
float t3dFloatSqrt(float x);                                                                        /* 0x1007c220 */
float t3dAngleArcTangentFloat(float y, float x, int* exact);                                        /* 0x1007be70 */
int t3dCalculateAccurateHeadingPitchRollFromCoefficients(float m[3][3], float* heading, float* pitch, float* roll); /* 0x1007c4f0 */
void t3dEulerToQuaternion(float pitch, float roll, float heading, T3D_QUATERNION* to);              /* 0x1007cf10 */
void t3dQuaternionToEuler(T3D_QUATERNION* q, float* pitch, float* roll, float* heading);            /* 0x1007d2e0 */

#endif
