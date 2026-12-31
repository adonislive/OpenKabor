/* COMPILE_FLAGS: /O2 */
/* 0x100371e0 _t3dParseTokenStream: reads a world written as text, or as the same words in bytes (Scanbin), token by token, and makes what it
   describes; returns 0, or 1 for a text that breaks the grammar or when something in it can't be made. After such an error the lists and
   names of the group it stopped in are not freed. The machine is the one MKS yacc writes (yyparse), with its state in locals;
   the names of its tables are the Mac client's. The case numbers are yacc's rules, which stand in the order of the grammar from the last
   one up. A rule's inner braces are the grammar's, the outer ones yacc's. Braces, the do .. while (0) of YYRETURN and == NULL leave no
   code of their own, but the compiler counts them: they decide where it stops building in the lists' functions (rule 439) and in which
   order it multiplies (rule 455), so the original's had about as much of them.
   The words behind or above a case are what its rule reads, taken from yacc's tables and named as in the scanner (_t3dScanAsciiGetToken 0x10030500):
   n is a whole number, x a number with a point or an exponent (a whole number is an error there), text a name or a string; [ ] may be
   missing, | is a choice, ... means one or more, and {} is the place of a rule that reads nothing and only acts there. The words in small
   letters stand for several rules. Rules 568 to 603 have no action and no case; what 588 and 591 read stands at rules 151 and 147.
   yypvt[0] is the value of the last thing a rule reads (for {} the last before it), yypvt[-1] that of the one before it, and so on; [ ] and
   {} count too. yyval is the rule's own value; without an assignment it is that of the first thing it reads, and for a rule that reads
   nothing whatever is left in that place of the stack. A value that is only handed on is copied as .i, be it a name, a number like x or an
   address.
   "out of memory" is said of a list that still has items or needs more than 100 MB (newListNorm 0x1003e080), and of one that can't grow;
   everything else that is short of memory ends the program in t3dAllocateMemory 0x10081140. */
#include <malloc.h>
#include <math.h>
#include <string.h>
#include "T3dparse.h"
#include "WorldFile.h"
#include "T3dxyz.h"
#include "T3dbminfo.h"

/* Renderinfo.h's record, written out here: with its T3D_XYZ and T3D_RGB in it this function has other bytes */
typedef struct RenderVector {           /* x, y and z. Our name; with T3D_XYZ here _t3dParseTokenStream (0x100371e0) has other bytes */
    float xyz[3];
} RenderVector;

typedef struct T3D_RENDERINFO {
    int type;                           /* 0x37 */
    unsigned int renderMethod;          /* 0x04: its bits: Renderinfo.h */
    float constantIntensity;            /* 0x08 */
    float ambientScaler;                /* 0x0C: how much of the ambient light it takes */
    char pad_10[0x18 - 0x10];           /* 0x10: flags and color there; 0 here */
    unsigned char kind;                 /* 0x18: 0: by the render method; set to 0 here */
    char pad_19;                        /* 0x19: alpha there; 0 here */
    unsigned char pen;                  /* 0x1A: a color of the palette */
    char pad_1B;
    T3D_OBJECT* simpleSprite;           /* 0x1C: its texture */
    RenderVector uvOrigin;              /* 0x20 */
    RenderVector uAxis;                 /* 0x2C */
    RenderVector vAxis;                 /* 0x38 */
    float* uvList;                      /* 0x44: u and v of each vertex */
    int field_48;                       /* 0x48: as in Renderinfo.h: nothing reads it */
    int twoSided;                       /* 0x4C */
} T3D_RENDERINFO;

#include "Zoneapi.h"
#include "Geom.h"
#include "Csprite.h"
#include "Track.h"
#include "Ssprite.h"
#include "Materapi.h"
#include "Hsprite.h"

/* A record with a header's name in its comment is a copy of the one there: with Dmsprite.h next to Csprite.h or Hsprite.h this function
   is 8 bytes longer, and 2dsprite.h brings Renderinfo.h with it. The other names are ours, or the parser's words. */
typedef struct T3D_UV {                 /* RenderFunctions.h */
    float u, v;
} T3D_UV;

typedef struct Color {                  /* T3drgb.h's T3D_RGB; under that name 8 bytes of this function are other ones */
    unsigned char b, g, r, a;
} Color;

typedef struct SpritePitch {            /* 0x10 bytes; 2dsprite.h */
    float lastAngle;
    int topOrBottom;                    /* 0x04: the parser's word is TOPORBOTTOMVIEW */
    unsigned int numHeadingViews;       /* 0x08 */
    struct SpriteHeading* headingViews; /* 0x0C */
} SpritePitch;

typedef struct SpriteHeading {          /* 8 bytes; 2dsprite.h */
    float lastAngle;
    T3D_OBJECT*** bmInfoList;           /* 0x04: one for each frame */
} SpriteHeading;

typedef struct ProximalRegion {         /* 0xC bytes; PROXIMALREGION, a region and a number. Nothing reads the list of them */
    int field_00;                       /* always 1; nothing in the DLL reads it */
    int regionNumber;                   /* 0x04 */
    float field_08;                     /* 0x08: the file's second number for the region; nothing reads it */
} ProximalRegion;

typedef struct VisNode {                /* 0x20 bytes; the parser's word: a node of a region's own tree. World.h's WorldNode, with a list in place
                                           of the region's number */
    T3D_PLANAREQUATION plane;
    struct VisNode* front;              /* 0x10 */
    struct VisNode* back;               /* 0x14 */
    VisibleList* visibleList;           /* 0x18 */
    int pad_1C;                         /* 0x1C: not set; nothing uses it */
} VisNode;

typedef struct S3D_DMSPRITEDEFINITION { /* Dmsprite.h; only what is used here */
    char pad_00[0x0C];
    unsigned int flags;                 /* 0x0C: 0x200000: its colors have an alpha */
} S3D_DMSPRITEDEFINITION;

typedef struct DMRGBTrackDefinition {   /* Dmsprite.h; only what is used here */
    char pad_00[0x0C];
    unsigned int flags;                 /* 0x0C: 0x800000: its colors have an alpha */
} DMRGBTrackDefinition;

typedef struct S3D_SEGMENTCHAIN {       /* 4 bytes; a SEGMENTCHAIN of NUMVERTEXCHAINS. The name is the PPC client's. s3dDefineDMSprite doesn't
                                           use the list, and the loader of binary files (0x1002ef40) only hands it on, so what the three say is not
                                           known */
    unsigned char field_00;             /* 1 when the file's first number is not 0 */
    unsigned char field_01;             /* the second number - 1 */
    unsigned short field_02;            /* the third number - 1 */
} S3D_SEGMENTCHAIN;

typedef struct S3D_DMSPRITEOP {         /* 0x0C bytes; Dmsprite.h: a step to a coarser mesh; the parser's words are MESHOP_SW, _FA, _VA and _EL */
    int type;                           /* 1: a corner of a face moves to another vertex, 2: a face goes, 3: a vertex goes, 4: a distance */
    union { int index; float distance; } operand;   /* 0x04: the face or vertex; for 4 the distance */
    unsigned short corner;              /* 0x08 */
    unsigned short vertex;              /* 0x0A: the vertex the corner moves to */
} S3D_DMSPRITEOP;

typedef struct DMSkinRun {              /* 4 bytes; Dmsprite.h: a run of vertices that follow one DAG */
    unsigned short count;
    unsigned short dag;                 /* 0x02 */
} DMSkinRun;

typedef struct DMMaterialRun {          /* 4 bytes; Dmsprite.h: a run of faces or vertices with one material */
    unsigned short count;
    unsigned short material;            /* 0x02 */
} DMMaterialRun;

typedef struct S3D_DMFACE {             /* 0x10 bytes; Dmsprite.h */
    int type;                           /* 0x4b */
    unsigned int material;              /* 0x04 */
    unsigned short flags;               /* 0x08: 0x10: passable */
    unsigned short vertex1, vertex2, vertex3;   /* 0x0A: an array there; as an array this function has other bytes */
} S3D_DMFACE;

typedef struct S3D_DMFACE2 {            /* 8 bytes; Dmsprite.h */
    unsigned short flags;               /* 0x10: passable */
    unsigned short vertex1, vertex2, vertex3;   /* 0x02: an array there, as in S3D_DMFACE */
} S3D_DMFACE2;

typedef union YYSTYPE {                 /* 0x10 bytes */
    int i;
    unsigned int u;
    float f;
    char* s;
    void* p;
    List* list;
    unsigned char c;
    short n;
    Color color;
    int pair[2];
    void* pointers[2];
    T3D_UV uv;
    T3D_XYZ v;
    T3D_PLANAREQUATION plane;
    T3D_RENDERINFO* render;
    SimpleSprite* sprite;
    T3D_POLYGON* node;
    T3D_REGION* region;
    T3D_XYZ* vector;
    S3D_SEGMENTCHAIN chain;
    S3D_DMSPRITEOP op;
    ProximalRegion* proximal;
    LevelOfDetail* level;
    T3D_LOCATION* location;
    Sphere* sphere;
    T3D_XYZSPHERE* xyzSphere;
    S3D_DMFACE* face;
    S3D_DMFACE2* face2;
} YYSTYPE;

/* yacc's tables; T3dparse_data.c has these */
extern short yydef[0x108];              /* 0x100f1ce4 */
extern short yyex[0x2D8];               /* 0x100f1ef4 */
extern short yyact[0x3A0];              /* 0x100f24a4 */
extern short yypact[0x301];             /* 0x100f2be4 */
extern short yygo[0x550];               /* 0x100f31e8 */
extern short yypgo[0x25E];              /* 0x100f3c88 */
extern short yyrlen[604];               /* 0x100f4144 */
extern int yyssize;                     /* 0x100f4600 */

#define YYSSIZE 150                     /* the room of the two stacks, as in yyssize */
#define YYDELTA 0x277                   /* a state past the end of yypact is always reduced, by the rule state - YYDELTA */
#define YYERRCODE 0x545F4433            /* the error token; yyact holds shorts, so none is this: after a wrong word the parser always gives up */
#define YYQYYP yyq[yyq - yyp]
#define yyneg(n) (-1 - (n))
#define yylex() lex->getToken(lex)
#define yylval (*(YYSTYPE*)parser->tokenValue)
#define yyerror(s) _t3dParseError(parser, "parser: %s", s)
#define YYRETURN(val) do { yyretval = (val); goto yyReturn; } while (0)
#define YYABORT YYRETURN(1)
#define YYACCEPT YYRETURN(0)

extern T3D_PLANAREQUATION InvalidPlanarEquation;     /* 0x10209b60: four times 0: no plane was given */
extern T3D_LOCATION DefActorLocation;                /* 0x10209b40: all 0: no place was given */
extern Sphere DefActorRenderVolume;                  /* 0x10209b30: type 0: none */
extern float (*t3dFloatInvSqrt)(float x);            /* 0x10a50f50: 1 / the square root; name as in the Mac symbols */

int __cdecl t3dSetWorldDefaultPaletteFileName(T3D_WORLD* world, const char* name);                  /* 0x10025fb0 */
int __cdecl t3dSetWorldUserData(T3D_WORLD* world, void* data);                                      /* 0x1005ace0 */
void* __cdecl t3dDefineLight(T3D_WORLD* world, const char* tag, unsigned int count, float* intensities, unsigned int current,
                             int time, int skip);                                                   /* 0x10019670 */
int __cdecl t3dSetLightDefinitionColorIntensityList(void* definition, void* colors);                /* 0x10019a50 */
void __cdecl s3dSetWorldConstantAmbient(T3D_WORLD* world, unsigned int* color);                     /* 0x10028740 */
float __cdecl _t3dParseCompute2DSpriteBoundingRadius(const T3D_XYZ* center, const float* size, float depth);   /* 0x1003e950 */
void* __cdecl _t3dDefine2DSprite(T3D_WORLD* world, const char* tag, unsigned int frames, unsigned int count, SpritePitch* pitches,
                                 float horizontal, float vertical, float depth, T3D_RENDERINFO* render, unsigned int first,
                                 unsigned int interval, unsigned int skip, T3D_XYZ* center, void* volume, float radius);   /* 0x10009040 */
void* __cdecl t3dDefineBMInfo(T3D_WORLD* world, const char* tag, char* name, FastFilePack* pack);   /* 0x1000eb00 */
void* __cdecl t3dDefineBMInfoMIPMapped(T3D_WORLD* world, void* memory, const char* tag, unsigned int count, char** names,
                                       FastFilePack* pack, int bMipMapped);                         /* 0x1000edd0 */
unsigned char __cdecl t3dPaletteClosestPenToColor(void* palette, unsigned char red, unsigned char green, unsigned char blue);   /* 0x1001e400 */
void* __cdecl t3dCreateSimpleSprite(T3D_WORLD* world, void* memory, const char* tag, void* definition);   /* 0x10022a60 */
int __cdecl t3dSetSimpleSpriteSkipFrames(void* sprite, int skip);                                   /* 0x10011e30 */
void* __cdecl t3dDefineBlitSprite(T3D_WORLD* world, const char* tag, unsigned int method, void* simpleSprite);   /* 0x10010e70 */
void* __cdecl t3dDefineSimpleSprite(T3D_WORLD* world, void* memory, const char* tag, unsigned int numFrames, void** bmInfoList,
                                    unsigned int currentFrame, int updateInterval, int skipFrames);   /* 0x10022730 */
void* __cdecl _t3dDefine3DSprite(T3D_WORLD* world, const char* tag, unsigned int vertexCount, T3D_XYZ* vertices,
                                 unsigned int polygonCount, T3D_POLYGON* polygons, int withNormals, T3D_XYZ* center,
                                 T3D_RENDERINFO* infos, void* volume, float radius);                /* 0x10009b10 */
int __cdecl _t3dIsValidPlanarEquation(const T3D_PLANAREQUATION* plane);                             /* 0x1003ea20 */
void* __cdecl t3dCreate2DSprite(T3D_WORLD* world, void* definition, void* volume);                  /* 0x10009750 */
void* __cdecl t3dCreateBlitSprite(T3D_WORLD* world, void* definition);                              /* 0x100110e0 */
void* __cdecl t3dCreate3DSprite(T3D_WORLD* world, void* definition, void* volume);                  /* 0x1000a2b0 */
void* __cdecl s3dCreateDMSprite(T3D_WORLD* world, void* definition, void* volume);                  /* 0x100146a0 */
void* __cdecl t3dCreateCompositeSprite(T3D_WORLD* world, void* definition, void* volume);           /* 0x10011730 */
void* __cdecl t3dCreateHierarchicalSprite(T3D_WORLD* world, void* definition, void* volume);        /* 0x10017cd0 */
void* __cdecl _t3dDefineCompositeSprite(T3D_WORLD* world, const char* tag, unsigned int frameCount, unsigned int componentCount,
                                        FrameTrans* transforms, unsigned int frame, unsigned int interval, int skipFrames,
                                        CompositeComponent* components, const T3D_XYZ* center, void* volume, float radius);   /* 0x100112f0 */
int t3dCalculateCoefficientsFromHeadingPitchRoll(float heading, float pitch, float roll, float m[3][3]);   /* 0x1007c6c0 */
void* __cdecl _t3dDefineTrack(T3D_WORLD* world, const char* tag, unsigned int count, T3D_FRAMETRANSFORM* frames); /* 0x10023d60 */
T3D_TRACKINSTANCE* __cdecl t3dCreateTrack(T3D_WORLD* world, void* memory, const char* tag, void* definition);   /* 0x100243b0 */
int __cdecl t3dSetTrackDefaultSpeed(T3D_TRACKINSTANCE* track, float speed);                         /* 0x10024b10 */
int __cdecl t3dSetTrackDefaultReverse(T3D_TRACKINSTANCE* track, int reverse);                       /* 0x10024a50 */
int __cdecl t3dSetTrackDefaultInterpolate(T3D_TRACKINSTANCE* track, int interpolate);               /* 0x10024a90 */
int __cdecl t3dSetTrackDefaultUpdateInterval(T3D_TRACKINSTANCE* track, int interval);               /* 0x10019df0 */
int __cdecl parDefineHierarchicalSprite(T3D_PARSECONTEXT* parser, const char* tag, unsigned int dagCount, T3D_DAG* dags, const T3D_XYZ* center,
                                        void* volume, float radius, unsigned int skinCount, void** skins, int* links);   /* 0x1003e760 */
int __cdecl s3dIsDMSpriteDefinitionValid(void* definition);                                         /* 0x10012d80; 0 for one */
void __cdecl _t3dInitDag(T3D_DAG* dag, const char* tag, void* sprite, void* track, unsigned int count, T3D_DAG** children);   /* 0x10018db0 */
void t3dEulerToQuaternion(float pitch, float roll, float heading, T3D_QUATERNION* to);              /* 0x1007cf10 */
void* __cdecl t3dCreateLight(T3D_WORLD* world, void* definition);                                   /* 0x10019ae0 */
void* __cdecl t3dCreatePointLightEx(T3D_WORLD* world, void* light, T3D_XYZ* position, float radius, int addToRegions);   /* 0x10019e00 */
int __cdecl t3dSetDirectionalLightStaticFlag(void* light);                                          /* 0x1001a1f0 */
int __cdecl t3dSetPointLightStaticFlag(void* light);                                                /* 0x1001a1f0 */
int __cdecl t3dSetPointLightStaticInfluenceFlag(void* light);                                       /* 0x1001a220 */
int __cdecl t3dSetPointLightDynamicSceneInfluenceFlag(void* light);                                 /* 0x1001a250 */
int __cdecl t3dAddPointLightToRegion(T3D_WORLD* world, void* light, unsigned int number);           /* 0x1001a2c0 */
int __cdecl t3dSetPointLightTag(T3D_WORLD* world, void* light, const char* tag);                    /* 0x10019d00 */
int __cdecl t3dIsLightDefinitionValid(void* definition);                                            /* 0x10019ac0; 0 for one */
void* __cdecl t3dCreateDirectionalLight(T3D_WORLD* world, void* light, T3D_XYZ* normal);            /* 0x1001a9a0 */
int __cdecl t3dAddDirectionalLightToRegion(T3D_WORLD* world, void* light, unsigned int number);     /* 0x1001ac10 */
void* __cdecl t3dGetRegionFromRegionNumber(T3D_WORLD* world, unsigned int number);                  /* 0x1001f430 */
int __cdecl t3dSetRegionAmbientLight(T3D_REGION* region, struct T3D_tagLIGHTINSTANCE* light);       /* 0x1001f520 */
int __cdecl parAddRegionToWorld(T3D_PARSECONTEXT* parser, T3D_REGION* region);                      /* 0x1003e8c0 */
void* __cdecl newSkyRegionRenderInfo(List* actions, int currentAction, List* surfaces, struct T3D_tagLIGHTINSTANCE* light,
                                    float fogDistance);                                             /* 0x1003e290 */
void __cdecl _t3dParseRefRegion(T3D_PARSECONTEXT* parser, T3D_REGION* region, int number);          /* 0x1003ea70 */
int __cdecl t3dInitReferenceList(ReferenceList* list, unsigned int count);                          /* 0x1001eff0 */
int __cdecl AddToSpriteInstList(T3D_PARSECONTEXT* parser, List* list, void* sprite);                /* 0x1003dea0 */
void* __cdecl _t3dDefineActor(T3D_WORLD* world, const char* tag, unsigned int actionCount, ActorAction* actions, void* callback, void* userData,
                              T3D_LOCATION* location, void* collision, void* render, float scale, float radius, unsigned int action, void** sprites,
                              int flag);                                                            /* 0x1000b760 */
void* __cdecl t3dCreateSphylinder(float height, float radius);                                      /* 0x10024d70 */
void* __cdecl t3dGetActorSprite(void* actor, unsigned int action, unsigned int level);              /* 0x1000d260 */
void* __cdecl t3dCreateActorEx(T3D_WORLD* world, void* definition, const char* tag, void* location, void* collision, void* render,
                               float scale, float radius, int flag, void* userData);                /* 0x1000c0d0 */
int __cdecl t3dSetActorDMRGBTrack(void* actor, void* track);                                        /* 0x1000e6b0 */
int __cdecl PostActorCreate(T3D_PARSECONTEXT* parser, void* actor, char* unusedTag, int active, unsigned int action,
                            char* unusedSound);                 /* 0x1003e550; the function itself doesn't take unusedSound */
int __cdecl t3dDestroyPolyhedron(T3D_WORLD* world, void* polyhedron);                               /* 0x10021c40 */
int __cdecl t3dDestroySphereList(T3D_WORLD* world, void* list);                                     /* 0x10021c40 */
int __cdecl t3dDestroyVolume(T3D_WORLD* world, void* volume);                                       /* 0x10025070 */
void* __cdecl GetCallbackPtr(T3D_WORLD* world, const char* tag);                                    /* 0x1003dd70 */
int __cdecl parDefinePolyhedron(T3D_PARSECONTEXT* parser, const char* tag, float radius, float scale, unsigned int vertexCount,
                                T3D_XYZ* vertexList, unsigned int polygonCount, void* polygonList);   /* 0x1003e630 */
void __cdecl CleanupPolyhedronDefinition(List* vertices, List* polygons);                           /* 0x1003e5c0 */
int __cdecl parCreatePolyhedron(T3D_PARSECONTEXT* parser, void** to, const char* definitionTag, const char* tag, float scale);   /* 0x1003e690 */
int __cdecl CreateEdgePolygon(T3D_PARSECONTEXT* parser, void* polygon, List* numberList, List* vertexList,
                              const T3D_PLANAREQUATION* plane);                                     /* 0x1003e2f0 */
int __cdecl parDefineSphereList(T3D_PARSECONTEXT* parser, const char* tag, float boundingRadius, float scale, unsigned int count,
                                T3D_XYZ* centerList, float* radiusList);                            /* 0x1003e7a0 */
int __cdecl parCreateSphereList(T3D_PARSECONTEXT* parser, void** to, const char* definitionTag, const char* tag, float scale);   /* 0x1003e7f0 */
void* __cdecl t3dCreateZone(T3D_WORLD* world);                                                      /* 0x10028a50 */
int __cdecl t3dAddRegionToZone(T3D_WORLD* world, void* region, void* zone);                         /* 0x10028b80 */
int __cdecl t3dSetZoneUserData(void* zone, void* data);                                             /* 0x10019df0 */
void* __cdecl _t3dDefineParticleCloud(T3D_WORLD* world, char* tag, int particleType, int flags, unsigned int count, float gravityStrength,
                                      T3D_XYZ* gravity, T3D_XYZ* min, T3D_XYZ* max, int spawnType, int duration, T3D_XYZ* spawnMin,
                                      T3D_XYZ* spawnMax, T3D_XYZ* spawnNormal, float spawnRadius, float spawnAngle, int lifespan, float velocityScale,
                                      unsigned int spawnRate, float spawnScale, Color* color, void* blit);   /* 0x1005a4a0 */
MaterialDefinition* __cdecl s3dDefineMaterial(T3D_WORLD* world, void* memory, const char* tag);     /* 0x1001cca0 */
int __cdecl s3dSetMaterialDefConstantIntensity(T3D_WORLD* world, MaterialDefinition* material, float intensity);   /* 0x1001cec0 */
int __cdecl s3dSetMaterialDefAmbientScalar(T3D_WORLD* world, MaterialDefinition* material, float scalar);   /* 0x1001ceb0 */
int __cdecl s3dSetMaterialDefSimpleSprite(T3D_WORLD* world, MaterialDefinition* material, void* sprite);   /* 0x1001ce70 */
int __cdecl s3dSetMaterialDefTwoSided(T3D_WORLD* world, MaterialDefinition* material, int twoSided);   /* 0x1001ced0 */
int __cdecl s3dSetMaterialDefUVShiftPerMs(T3D_WORLD* world, MaterialDefinition* material, float u, float v);   /* 0x1001cee0 */
void* __cdecl s3dCreateMaterialPalette(T3D_WORLD* world, unsigned int count, void** materials, int tinted);   /* 0x1001cf90 */
S3D_DMSPRITEDEFINITION* __cdecl s3dDefineDMSprite(T3D_WORLD* world, const char* tag, unsigned int points, void* pointList, unsigned int uvs,
    void* uvList, unsigned int normals, void* normalList, unsigned int colors, void* colorList, unsigned int vertexChains, void* vertexChainList,
    unsigned int faces, void* faceList, void* palette, unsigned int runs, void* runList, unsigned int faceGroups, void* faceGroupList,
    unsigned int pointGroups, void* pointGroupList, unsigned int steps, void* stepList, void* track, void* rgbTrack, T3D_XYZ* center,
    T3D_XYZ* lightOffset, void* volume, float radius, void* bounds);                                /* 0x10012da0 */
int __cdecl s3dComputeDMSpriteDefPlanarEquations(S3D_DMSPRITEDEFINITION* definition, int axes);         /* 0x10013f90 */
void* __cdecl s3dCreateDMTrack(T3D_WORLD* world, void* definition, int cycles, float speed);        /* 0x10015080 */
void* __cdecl s3dDefineDMTrack(T3D_WORLD* world, const char* tag, unsigned int count, unsigned int frames, int first,
                               unsigned int interval, void** list);                                 /* 0x10014c20 */
void* __cdecl s3dCreateDMRGBTrack(T3D_WORLD* world, void* definition, int cycles, float speed);     /* 0x10015470 */
DMRGBTrackDefinition* __cdecl s3dDefineDMRGBTrack(T3D_WORLD* world, const char* tag, unsigned int count, unsigned int frames, int first,
                                                  unsigned int interval, void** list);              /* 0x10015230 */
RegionRenderInfo* __cdecl newRegionRenderInfo(int numWalls, List* walls, int numRenderVertices,
                                                   struct T3D_tagLIGHTINSTANCE* ambientLight);   /* 0x1003e250 */

/* The lists' own functions. Each of these is in the DLL as a function too (the address is that one's); here the first rules have them
   built in, and the later ones call them. */
__inline int newListNorm(List* list, int size, int room)   /* 0x1003e080 */
{
    if (list->room && list->itemSize && list->length && list->items)
        return 1;
    list->room = room;
    list->itemSize = size;
    if (room)
        list->items = (char*)t3dAllocateMemory(size * room);
    else
        list->items = NULL;
    list->length = 0;
    if (!list->items && room)
        return 1;
    return 0;
}

/* The length of this text counts: with a shorter one (one return, no braces) the compiler builds it into the parser, where the DLL calls it.
   The DLL has it expanded in AddToRenderList, AddToMemBlkList and nextListData, and so has this file. */
__inline int reallocList(List* list, int room)   /* 0x1003e0f0 */
{
    if (room > list->room) {
        if (list->items) {
            list->items = (char*)t3dReallocateMemory(list->items, list->itemSize * room);
            list->room = room;
        } else {
            list->items = (char*)t3dAllocateMemory(list->itemSize * room);
            list->room = room;
        }
    }
    if (list->items == NULL) {
        return 1;
    } else {
        return 0;
    }
}

__inline void deleteList(List* list)   /* 0x1003e150 */
{
    t3dFreeMemory(list->items);
    list->items = NULL;
    list->room = 0;
    list->itemSize = 0;
    list->length = 0;
}

__inline void resetList(List* list)   /* 0x1003e170 */
{
    list->items = NULL;
    list->room = 0;
    list->itemSize = 0;
    list->length = 0;
}

__inline int parSetDefaultPaletteFile(T3D_PARSECONTEXT* parser, char* name)     /* no copy of its own in the DLL; the name is the PPC client's */
{
    void* world = parser->world;

    if (t3dSetWorldDefaultPaletteFileName(world, name)) {
        _t3dParseError(parser, "cannot set default palette file: %s", name);
        return 1;
    }
    return 0;
}

__inline void* getListPtr(List* list)   /* 0x1003e190 */
{
    return list->items;
}

/* also a place that is not filled yet: a node of a tree may name one that comes later */
__inline void* getListData(List* list, int index)   /* 0x1003e1a0 */
{
    if (index >= 0 && index < list->room)
        return list->items + list->itemSize * index;
    return NULL;
}

__inline void* nextListData(List* list)   /* 0x1003e1c0 */
{
    void* item;

    if (list->length >= list->room && reallocList(list, list->length + 10))
        return NULL;
    item = getListData(list, list->length);
    list->length++;
    return item;
}

__inline int getListLength(List* list)   /* 0x1003e240 */
{
    return list->length;
}

__inline int AddToRenderList(T3D_PARSECONTEXT* parser, List* list, T3D_RENDERINFO* render)   /* 0x1003dd90 */
{
    if (!render) {
        _t3dParseError(parser, "can not add NULL to render list");
        return 1;
    }
    if (list->length >= list->room && reallocList(list, list->length + 10)) {
        _t3dParseError(parser, "out of memory");
        return 1;
    }
    *(T3D_RENDERINFO*)nextListData(list) = *render;
    return 0;
}

__inline int AddToMemBlkList(T3D_PARSECONTEXT* parser, List* list, void* block)   /* 0x1003df90 */
{
    if (!block) {
        _t3dParseError(parser, "can not add NULL to memory block list");
        return 1;
    }
    if (list->length >= list->room && reallocList(list, list->length + 10)) {
        _t3dParseError(parser, "out of memory");
        return 1;
    }
    *(void**)nextListData(list) = block;
    return 0;
}

__inline int AddToMipFileList(T3D_PARSECONTEXT* parser, List* list, char* name)   /* no copy of its own in the DLL; the Mac client's name */
{
    if (!name) {
        _t3dParseError(parser, "can not add NULL to MIP file list");
        return 1;
    }
    if (list->length >= list->room && reallocList(list, list->length + 10)) {
        _t3dParseError(parser, "out of memory");
        return 1;
    }
    *(char**)nextListData(list) = name;
    return 0;
}

/* the plane of a polygon, from its first three vertices; no copy of its own in the DLL; the name is in its messages */
__inline int _t3dCompute3DSpritePlane(T3D_PARSECONTEXT* parser, T3D_POLYGON* polygon)
{
    T3D_XYZ a, b, c;
    float ux, uy, uz, vx, vy, vz;
    double x, y, z, length;
    float ny, nz;

    if (polygon->numVertices < 3) {
        _t3dParseError(parser, "_t3dCompute3DSpritePlane: Not a Valid Polygon!");
        return 1;
    }
    a = polygon->vertexList[polygon->vertexIndexList[0]];
    b = polygon->vertexList[polygon->vertexIndexList[1]];
    c = polygon->vertexList[polygon->vertexIndexList[2]];
    ux = a.x - b.x;
    uy = a.y - b.y;
    uz = a.z - b.z;
    vx = c.x - b.x;
    vy = c.y - b.y;
    vz = c.z - b.z;
    x = (double)uy * (double)vz - (double)uz * (double)vy;
    y = (double)uz * (double)vx - (double)ux * (double)vz;
    z = (double)ux * (double)vy - (double)uy * (double)vx;
    length = sqrt(x * x + y * y + z * z);
    if (length == 0.0) {
        _t3dParseError(parser, "_t3dCompute3DSpritePlane: zero length normal!");
        return 1;
    }
    polygon->plane.normal.x = (float)(x / length);
    polygon->plane.normal.y = ny = (float)(y / length);
    polygon->plane.normal.z = nz = (float)(z / length);
    polygon->plane.distance = -(polygon->plane.normal.x * a.x + ny * a.y + nz * a.z);
    return 0;
}

int __cdecl _t3dParseTokenStream(T3D_PARSECONTEXT* parser, T3D_LEXCONTEXT* lex)   /* 0x100371e0 */
{
    T3D_WORLD* world = parser->world;
    List empty = { 0, 0, 0, NULL };
    List vertexList = empty;
    List uvList = empty;
    List normalList = empty;
    List rgbList = empty;
    List vertexChainList = empty;
    List numberList = empty;
    List rangeList = empty;
    List radiusList = empty;
    List frameList = empty;
    List headingList = empty;
    List pitchList = empty;
    List componentList = empty;
    List transformList = empty;
    List worldNodeList = empty;
    List bspNodeList = empty;
    List polygonList = empty;
    List renderList = empty;
    List levelList = empty;
    List regionListList = empty;
    List visNodeList = empty;
    List wallList = empty;
    List obstacleList = empty;
    List regionList = empty;
    List actionList = empty;
    List spriteList = empty;
    List proximalRegionList = empty;
    List dagList = empty;
    List subDagList = empty;
    List memBlkList = empty;
    List mipFileList = empty;
    List lightColorList = empty;
    List materialList = empty;
    List skinGroupList = empty;
    List faceList = empty;
    List face2List = empty;
    List dmTrackFrameList = empty;
    List rgbTrackFrameList = empty;
    List attachedSkinList = empty;
    List skinDagList = empty;
    List meshOpList = empty;
    List faceMaterialList = empty;
    List vertexMaterialList = empty;
    T3D_RENDERINFO renderInfo;
    T3D_LOCATION location;
    T3D_XYZSPHERE xyzSphere;
    T3D_REGIONDYNAMICINFO regionInfo;
    S3D_DMFACE face;
    S3D_DMFACE2 face2;
    T3D_XYZ boundingBox[2];             /* its lowest and its highest corner */
    int numFrames = 0;                  /* the NUMFRAMES of the 2DSPRITEDEF: each heading must have as many */
    int numUVs = 0;                     /* how many vertices the BSPNODE or WALL has: its RENDERINFO has as many UVs, or none */
    int levelNumber = 0;                /* how many levels of detail the actions have so far: the number of the next one's sprite */
    int regionNumber = 0;               /* the region being read, from 1 */
    int rgbHasAlpha = 0;                /* 1: the colors read last came as NUMRGBAS */
    int rgbTrackHasAlpha = 0;           /* 1: a frame of the track did */
    T3D_XYZ spawnBox[2];                /* its lowest and its highest corner */

    short yyi;
    short* yyp;
    short* yyq;
    short* yyps;
    short yystate;
    YYSTYPE* yypv;
    YYSTYPE* yypvt;
    int yyj;
    int yychar;
    int yyerrflag;
    int yynerrs;
    int yyretval;
    YYSTYPE yyval;
    short* yys;
    YYSTYPE* yyv;
    YYSTYPE save_yylval;
    YYSTYPE save_yyval;

    memset(&renderInfo, 0, sizeof(renderInfo));
    memset(&location, 0, sizeof(location));
    memset(&xyzSphere, 0, sizeof(xyzSphere));
    memset(&regionInfo, 0, sizeof(regionInfo));
    memset(&face, 0, sizeof(face));
    memset(&face2, 0, sizeof(face2));
    memset(&boundingBox, 0, sizeof(boundingBox));
    parser->lexer = lex;

    yys = (short*)t3dAllocateMemory((yyssize + 1) * sizeof(short));
    yyv = (YYSTYPE*)t3dAllocateMemory((yyssize + 1) * sizeof(YYSTYPE));
    if (yys == NULL || yyv == NULL) {
        yyerror("Not enough space for parser stacks");   /* never: without memory t3dAllocateMemory ends the program */
        return 1;
    }
    save_yylval = yylval;
    save_yyval = yyval;

    yynerrs = 0;
    yyerrflag = 0;
    yychar = -1;
    yyps = yys;
    yypv = yyv;
    *yyps = yystate = 0;

yyStack:
    if (++yyps > &yys[YYSSIZE]) {
        yyerror("Parser stack overflow");
        YYABORT;
    }
    *yyps = yystate;
    *++yypv = yyval;

yyEncore:
    if (yystate >= sizeof(yypact) / sizeof(yypact[0])) {
        yyi = yystate - YYDELTA;
    } else {
        if (*(yyp = &yyact[yypact[yystate]]) >= 0) {
            if (yychar < 0) {
                if ((yychar = yylex()) < 0) {
                    if (yychar == -2)
                        YYABORT;
                    yychar = 0;
                }
            }
            yyi = yychar;
            yyq = yyp;
            while (yyi < *yyp++)
                ;
            if (yyi == yyp[-1]) {
                yystate = yyneg(YYQYYP);
                yychar = -1;
                yyval = yylval;
                if (yyerrflag)
                    yyerrflag--;
                goto yyStack;
            }
        }

        if (yystate >= sizeof(yydef) / sizeof(yydef[0]))
            goto yyError;
        if ((yyi = yydef[yystate]) < 0) {
            yyp = &yyex[yyneg(yyi)];
            if (yychar < 0) {
                if ((yychar = yylex()) < 0) {
                    if (yychar == -2)
                        YYABORT;
                    yychar = 0;
                }
            }
            while ((yyi = *yyp) >= 0 && yyi != yychar)
                yyp += 2;
            yyi = yyp[1];
        }
    }

    yyj = yyrlen[yyi];
    yyps -= yyj;
    yypvt = yypv;
    yypv -= yyj;
    yyval = yypv[1];

    switch (yyi) {
    case 567: { { t3dFreeMemory(yypvt[0].s); } } break;   /* in rule 566, after CPIWORLD text */
    case 566: { { t3dFreeMemory(yypvt[0].s); } } break;   /* CPIWORLD text {} [DEFAULTPALETTEFILE] definition... [USERDATA] ENDWORLD text */
    case 565: { {   /* ENDFILE; never comes: for that word the scanner gives 0, the end of the file */
        _t3dParseError(parser, "unexpected ENDFILE");
        YYABORT;
    } } break;
    case 564: { {   /* DEFAULTPALETTEFILE text */
        if (parSetDefaultPaletteFile(parser, yypvt[0].s))
            YYABORT;
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 563: { { t3dSetWorldUserData(world, yypvt[0].p); } } break;   /* USERDATA */
    /* rules 562 to 535: one more object is done; what the callback gets: WorldLoadCallback in WorldFile.h */
    case 562: { {   /* LIGHTDEFINITION */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 561: { {   /* 2DSPRITEDEF */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 560: { {   /* BLITSPRITEDEFINITION */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 559: { {   /* SIMPLESPRITEDEF */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 558: { {   /* 3DSPRITEDEF */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 557: { {   /* COMPOSITESPRITEDEF */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 556: { {   /* HIERARCHICALSPRITEDEF */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 555: { {   /* WORLDTREE */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 554: { {   /* POINTLIGHT */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 553: { {   /* DIRECTIONALLIGHT */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 552: { {   /* AMBIENTLIGHT */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 551: { {   /* NUMREGIONS */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 550: { {   /* ACTORDEF */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 549: { {   /* ACTORINST */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 548: { {   /* SOUNDDEFINITION */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 547: { {   /* SOUNDINSTANCE */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 546: { {   /* POLYHEDRONDEFINITION */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 545: { {   /* SPHERELISTDEFINITION */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 544: { {   /* TRACKDEFINITION */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 543: { {   /* TRACKINSTANCE */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 542: { {   /* ZONE */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 541: { {   /* MATERIALDEFINITION */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 540: { {   /* MATERIALPALETTE */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 539: { {   /* DMSPRITEDEF */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 538: { {   /* DEFORMATIONTRACKDEF */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 537: { {   /* RGBDEFORMATIONTRACKDEF */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 536: { {   /* PCLOUDDEFINITION */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 535: { {   /* CONSTANTAMBIENT */
        if (parser->callback)
            parser->callback(parser->callbackData, 1, ++parser->numDone, 0);
    } } break;
    case 534: { {   /* INCLUDE text */
        if (parser->lexer->openIncludeFile(parser->lexer, yypvt[0].s))
            YYABORT;
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 533: { {   /* LIGHTDEFINITION TAG NUMFRAMES [CURRENTFRAME] [SLEEP] [SKIPFRAMES] [COLOR...] ENDLIGHTDEFINITION */
        void* definition;

        definition = t3dDefineLight(world, yypvt[-6].s, getListLength(yypvt[-5].list), (float*)getListPtr(yypvt[-5].list), yypvt[-4].u,
                                    yypvt[-3].i, yypvt[-2].i);
        if (definition == NULL) {
            _t3dParseError(parser, "could not create light definition");
            YYABORT;
        }
        if (yypvt[-1].i > 0) {
            if (yypvt[-1].i != getListLength(yypvt[-5].list)) {
                _t3dParseError(parser, "number of COLOR settings must equal NUMFRAMES (or zero)");
                YYABORT;
            }
            if (t3dSetLightDefinitionColorIntensityList(definition, getListPtr(&lightColorList))) {
                _t3dParseError(parser, "could not set colored light intensities");
                YYABORT;
            }
        }
        deleteList(&lightColorList);
        deleteList(yypvt[-5].list);
        t3dFreeMemory(yypvt[-6].s);
    } } break;
    case 532: { { yyval.i = yypvt[0].i; } } break;   /* TAG text */
    case 531: { {   /* in rule 3, after NUMFRAMES */
        if (newListNorm(&radiusList, sizeof(float), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        if (newListNorm(&lightColorList, sizeof(T3D_XYZ), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 3: { {   /* NUMFRAMES {} LIGHTLEVELS x... */
        if (yypvt[-3].i != getListLength(&radiusList)) {
            _t3dParseError(parser, "NUMFRAMES is invalid");
            YYABORT;
        }
        yyval.list = &radiusList;
    } } break;
    case 530: { {   /* LIGHTLEVELS: the first x */
        *(float*)nextListData(&radiusList) = yypvt[0].f;
        yyval.i = 1;
    } } break;
    case 529: { {   /* LIGHTLEVELS: one more x */
        *(float*)nextListData(&radiusList) = yypvt[0].f;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 528: { { yyval.i = 0; } } break;   /* COLOR: none yet */
    case 527: { {   /* one more COLOR */
        *(T3D_XYZ*)nextListData(&lightColorList) = yypvt[0].v;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 526: { {   /* COLOR x x x */
        yyval.v.x = yypvt[-2].f;
        yyval.v.y = yypvt[-1].f;
        yyval.v.z = yypvt[0].f;
        if (yyval.v.x < 0.0f || yyval.v.y < 0.0f || yyval.v.z < 0.0f) {
            _t3dParseError(parser, "color values must be positive");
            YYABORT;
        }
    } } break;
    case 525: { { s3dSetWorldConstantAmbient(world, &yypvt[0].u); } } break;   /* CONSTANTAMBIENT RGB */
    case 524: { { numFrames = yypvt[0].i; } } break;   /* in rule 522, after NUMFRAMES */
    case 523: { {   /* in rule 522, after NUMPITCHES */
        if (newListNorm(&pitchList, sizeof(SpritePitch), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        if (newListNorm(&memBlkList, sizeof(void*), 10)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    /* 2DSPRITEDEF [n] 2DSPRITETAG [CENTEROFFSET] NUMFRAMES {} [CURRENTFRAME] [SLEEP] [SKIPFRAMES] SPRITESIZE [DEPTHSCALE] NUMPITCHES {} PITCH...
       RENDERMETHOD [collision volume] [BOUNDINGRADIUS] END2DSPRITEDEF [n] */
    case 522: { {
        void* volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
        float radius;
        void** blocks;
        int i;

        if (yypvt[-7].i != getListLength(yypvt[-5].list)) {
            _t3dParseError(parser, "NUMPITCHES is invalid");
            YYABORT;
        }
        if (yypvt[-3].p)
            volume = yypvt[-3].p;
        if (yypvt[-2].f != 0.0f)
            radius = yypvt[-2].f;
        else
            radius = _t3dParseCompute2DSpriteBoundingRadius(&yypvt[-15].v, &yypvt[-9].f, yypvt[-8].f);
        if (!_t3dDefine2DSprite(world, yypvt[-16].s, yypvt[-14].u, getListLength(yypvt[-5].list), (SpritePitch*)getListPtr(yypvt[-5].list),
                                  yypvt[-9].uv.u, yypvt[-9].uv.v, yypvt[-8].f, yypvt[-4].render, yypvt[-12].u, yypvt[-11].u, yypvt[-10].u,
                                  &yypvt[-15].v, volume, radius)) {
            _t3dParseError(parser, "could not create 2D sprite definition");
            YYABORT;
        }
        blocks = (void**)getListPtr(&memBlkList);
        for (i = 0; i < getListLength(&memBlkList); i++)
            t3dFreeMemory(*blocks++);
        deleteList(&memBlkList);
        resetList(yypvt[-5].list);
        t3dFreeMemory(yypvt[-16].s);
    } } break;
    case 521: { { yyval.i = yypvt[0].i; } } break;   /* 2DSPRITETAG text */
    case 4: { {   /* no CENTEROFFSET */
        yyval.v.x = 0.0f;
        yyval.v.y = 0.0f;
        yyval.v.z = 0.0f;
    } } break;
    case 520: { {   /* CENTEROFFSET x x x */
        yyval.v.x = yypvt[-2].f;
        yyval.v.y = yypvt[-1].f;
        yyval.v.z = yypvt[0].f;
    } } break;
    case 519: { { yyval.i = yypvt[0].i; } } break;   /* NUMFRAMES n */
    case 5: { { yyval.i = 0; } } break;   /* no SLEEP */
    case 518: { { yyval.i = yypvt[0].i; } } break;   /* SLEEP n */
    case 6: { { yyval.i = 0; } } break;   /* no SKIPFRAMES */
    case 517: { { yyval.i = 0; } } break;   /* SKIPFRAMES OFF */
    case 516: { { yyval.i = 1; } } break;   /* SKIPFRAMES ON */
    case 7: { { yyval.i = -1; } } break;   /* no SKIPFRAMES: for rule 482, which then sets nothing */
    case 515: { { yyval.i = 0; } } break;   /* SKIPFRAMES OFF */
    case 514: { { yyval.i = 1; } } break;   /* SKIPFRAMES ON */
    case 513: { {   /* SPRITESIZE x x */
        yyval.uv.u = yypvt[-1].f;
        yyval.uv.v = yypvt[0].f;
    } } break;
    case 8: { { yyval.f = 1.0f; } } break;   /* no DEPTHSCALE */
    case 512: { { yyval.f = yypvt[0].f; } } break;   /* DEPTHSCALE x */
    case 511: { { yyval.i = yypvt[0].i; } } break;   /* the first PITCH */
    case 510: { { yyval.i = yypvt[0].i; } } break;   /* one more PITCH */
    case 509: { { yyval.i = yypvt[-2].i; } } break;   /* PITCH [n] PITCHCAP ENDPITCH [n] */
    case 508: { { yyval.i = yypvt[0].i; } } break;   /* NUMPITCHES n */
    case 507: { {   /* in rule 9, after NUMHEADINGS */
        if (newListNorm(&headingList, sizeof(SpriteHeading), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 9: { {   /* PITCHCAP [TOPORBOTTOMVIEW] NUMHEADINGS {} HEADING... */
        SpritePitch* pitch = (SpritePitch*)nextListData(&pitchList);

        pitch->lastAngle = (float)yypvt[-4].i;
        pitch->topOrBottom = yypvt[-3].i;
        pitch->numHeadingViews = yypvt[-2].i;
        if (pitch->numHeadingViews != getListLength(yypvt[0].list)) {
            _t3dParseError(parser, "NUMHEADINGS is invalid");
            YYABORT;
        }
        pitch->headingViews = getListPtr(yypvt[0].list);
        resetList(yypvt[0].list);
        yyval.list = &pitchList;
    } } break;
    case 506: { { yyval.i = yypvt[0].i; } } break;   /* PITCHCAP n */
    case 10: { { yyval.i = 0; } } break;   /* no TOPORBOTTOMVIEW */
    case 505: { { yyval.i = 1; } } break;   /* TOPORBOTTOMVIEW */
    case 504: { { yyval.i = yypvt[0].i; } } break;   /* the first HEADING */
    case 503: { { yyval.i = yypvt[0].i; } } break;   /* one more HEADING */
    case 502: { { yyval.i = yypvt[-2].i; } } break;   /* HEADING [n] HEADINGCAP ENDHEADING [n] */
    case 501: { { yyval.i = yypvt[0].i; } } break;   /* NUMHEADINGS n */
    case 500: { {   /* in rule 11, after HEADINGCAP */
        if (newListNorm(&frameList, sizeof(void*), numFrames)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 11: { {   /* HEADINGCAP {} BMINFO|FRAME... */
        SpriteHeading* heading = (SpriteHeading*)nextListData(&headingList);

        heading->lastAngle = (float)yypvt[-2].i;
        if (numFrames != getListLength(&frameList)) {
            _t3dParseError(parser, "incorrect number of FRAMEs");
            YYABORT;
        }
        heading->bmInfoList = getListPtr(&frameList);
        AddToMemBlkList(parser, &memBlkList, getListPtr(&frameList));
        resetList(&frameList);
        yyval.list = &headingList;
    } } break;
    case 499: { { yyval.i = yypvt[0].i; } } break;   /* HEADINGCAP n */
    case 498: { {   /* the first BMINFO|FRAME */
        *(void**)nextListData(&frameList) = yypvt[0].p;
        yyval.i = 1;
    } } break;
    case 497: { {   /* one more BMINFO|FRAME */
        *(void**)nextListData(&frameList) = yypvt[0].p;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 496: { {   /* FRAME text text */
        yyval.p = t3dDefineBMInfo(world, yypvt[0].s, yypvt[-1].s, parser->packFile);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "cannot define FRAME %s from bitmap %s in %s file", yypvt[0].s, yypvt[-1].s, parser->packFile ? "WAD" : "BMP");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
        t3dFreeMemory(yypvt[-1].s);
    } } break;
    case 495: { {   /* in rule 12, after BMINFO text */
        if (newListNorm(&mipFileList, sizeof(char*), 10)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 12: { {   /* BMINFO text {} text... */
        char** names;
        int i;

        yyval.p = t3dDefineBMInfoMIPMapped(world, NULL, yypvt[-2].s, getListLength(&mipFileList), (char**)getListPtr(&mipFileList),
                                           parser->packFile, 1);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "cannot define BMINFO %s in %s file", yypvt[-2].s, parser->packFile ? "WAD" : "BMP");
            YYABORT;
        }
        t3dFreeMemory(yypvt[-2].s);
        names = (char**)getListPtr(&mipFileList);
        for (i = 0; i < getListLength(&mipFileList); i++)
            t3dFreeMemory(*names++);
        deleteList(&mipFileList);
    } } break;
    case 494: { {   /* BMINFO: the first text */
        AddToMipFileList(parser, &mipFileList, yypvt[0].s);
        yyval.i = 1;
    } } break;
    case 493: { {   /* BMINFO: one more text */
        AddToMipFileList(parser, &mipFileList, yypvt[0].s);
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 13: { {   /* RENDERMETHOD */
        yyval.render = &renderInfo;
        renderInfo.type = 0x37;
        renderInfo.renderMethod = yypvt[0].i;
        renderInfo.constantIntensity = 0.0f;
        renderInfo.ambientScaler = 0.0f;
        renderInfo.pen = 0;
        renderInfo.simpleSprite = NULL;
        renderInfo.uvOrigin.xyz[0] = 0.0f;
        renderInfo.uvOrigin.xyz[1] = 0.0f;
        renderInfo.uvOrigin.xyz[2] = 0.0f;
        renderInfo.uAxis.xyz[0] = 0.0f;
        renderInfo.uAxis.xyz[1] = 0.0f;
        renderInfo.uAxis.xyz[2] = 0.0f;
        renderInfo.vAxis.xyz[0] = 0.0f;
        renderInfo.vAxis.xyz[1] = 0.0f;
        renderInfo.vAxis.xyz[2] = 0.0f;
        renderInfo.uvList = NULL;
        renderInfo.field_48 = 0;            /* nothing reads it: Renderinfo.h */
        renderInfo.twoSided = 0;
    } } break;
    case 492: { {   /* RENDERMETHOD RENDERINFO */
        yyval.render = yypvt[0].render;
        yyval.render->type = 0x37;
        yyval.render->renderMethod = yypvt[-1].i;
    } } break;
    case 491: { { yyval.i = yypvt[0].i; } } break;   /* RENDERMETHOD method: any of the scanner's words for one */
    case 490: { { yyval.i = yypvt[-1].i + yypvt[0].i - 1; } } break;   /* RENDERMETHOD USERDEFINED n: 0x80000000 + n - 1 */
    case 489: { {   /* in rule 488, after [VAXIS] */
        if (numUVs) {
            if (newListNorm(&uvList, sizeof(T3D_UV), numUVs)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    /* RENDERINFO [RGBPEN|PEN] [BRIGHTNESS] [SCALEDAMBIENT] [SIMPLESPRITEINST] [UVORIGIN] [UAXIS] [VAXIS] {} [UV...] [TWOSIDED] ENDRENDERINFO */
    case 488: { {
        yyval.render = &renderInfo;
        renderInfo.constantIntensity = yypvt[-9].f;
        renderInfo.ambientScaler = yypvt[-8].f;
        renderInfo.pen = yypvt[-10].c;
        renderInfo.simpleSprite = yypvt[-7].sprite;
        *(T3D_XYZ*)&renderInfo.uvOrigin = yypvt[-6].v;
        *(T3D_XYZ*)&renderInfo.uAxis = yypvt[-5].v;
        *(T3D_XYZ*)&renderInfo.vAxis = yypvt[-4].v;
        /* the axes are divided by the picture's width and height, UVs are multiplied by them */
        if (yypvt[-2].i == 0) {
            renderInfo.uvList = NULL;
            if (yypvt[-7].sprite != (SimpleSprite*)&t3dgnNullDataType && renderInfo.simpleSprite) {   /* 0x10a47ed0 */
                float width, height;

                width = (float)(**((SimpleSprite*)renderInfo.simpleSprite)->definition->bmInfoList)->width;
                renderInfo.uAxis.xyz[0] /= width;
                renderInfo.uAxis.xyz[1] /= width;
                renderInfo.uAxis.xyz[2] /= width;
                height = (float)(**((SimpleSprite*)renderInfo.simpleSprite)->definition->bmInfoList)->height;
                renderInfo.vAxis.xyz[0] /= height;
                renderInfo.vAxis.xyz[1] /= height;
                renderInfo.vAxis.xyz[2] /= height;
            }
            if (numUVs)
                deleteList(&uvList);
        } else {
            int count, i;
            float width, height;

            if (yypvt[-2].i != numUVs) {
                _t3dParseError(parser, "wrong number of UV pairs");
                YYABORT;
            }
            renderInfo.uvList = getListPtr(&uvList);
            count = getListLength(&uvList);
            /* the DLL's own mistake: without SIMPLESPRITEINST this is &t3dgnNullDataType, no sprite, and what lies behind it is read as a
               definition; above, without UVs, that is tested */
            if (renderInfo.simpleSprite) {
                width = (float)(**((SimpleSprite*)renderInfo.simpleSprite)->definition->bmInfoList)->width;
                renderInfo.uAxis.xyz[0] /= width;
                renderInfo.uAxis.xyz[1] /= width;
                renderInfo.uAxis.xyz[2] /= width;
                height = (float)(**((SimpleSprite*)renderInfo.simpleSprite)->definition->bmInfoList)->height;
                renderInfo.vAxis.xyz[0] /= height;
                renderInfo.vAxis.xyz[1] /= height;
                renderInfo.vAxis.xyz[2] /= height;
                for (i = 0; i < count; i++) {
                    ((T3D_UV*)renderInfo.uvList)[i].u *= width;
                    ((T3D_UV*)renderInfo.uvList)[i].v *= height;
                }
            }
            resetList(&uvList);
        }
        yyval.render->field_48 = 0;     /* nothing reads it */
        yyval.render->twoSided = yypvt[-1].i;
        numUVs = 0;
    } } break;
    case 14: { { yyval.i = 0; } } break;   /* no RGBPEN|PEN */
    case 487: { { yyval.i = yypvt[0].i; } } break;   /* PEN n */
    case 486: { {   /* RGBPEN n n n */
        if (!parser->palette) {
            _t3dParseError(parser, "no palette specified for RGB values");
            YYABORT;
        }
        yyval.i = t3dPaletteClosestPenToColor(parser->palette, yypvt[-2].c, yypvt[-1].c, yypvt[0].c);
    } } break;
    case 15: { { yyval.i = 0; } } break;   /* no BRIGHTNESS */
    case 485: { { yyval.i = yypvt[0].i; } } break;   /* BRIGHTNESS x */
    case 16: { { yyval.i = 0; } } break;   /* no SCALEDAMBIENT */
    case 484: { { yyval.i = yypvt[0].i; } } break;   /* SCALEDAMBIENT x */
    /* no SIMPLESPRITEINST */
    case 17: { { yyval.p = &t3dgnNullDataType; } } break;   /* 0x10a47ed0 */
    case 483: { { yyval.i = yypvt[0].i; } } break;   /* SIMPLESPRITEINST */
    case 482: { {   /* SIMPLESPRITEINST TAG|DEFINITION [SKIPFRAMES] ENDSIMPLESPRITEINST */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[-2].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no simple sprite definition for %s", yypvt[-2].s);
            YYABORT;
        }
        yyval.p = t3dCreateSimpleSprite(world, NULL, NULL, definition);
        if (yyval.p && yypvt[-1].i != -1)
            t3dSetSimpleSpriteSkipFrames(yyval.p, yypvt[-1].i);
        t3dFreeMemory(yypvt[-2].s);
    } } break;
    case 481: { { yyval.i = yypvt[0].i; } } break;   /* DEFINITION text */
    case 480: { { yyval.i = yypvt[0].i; } } break;   /* TAG text */
    case 18: { {   /* no UVORIGIN */
        yyval.v.x = 0.0f;
        yyval.v.y = 0.0f;
        yyval.v.z = 0.0f;
    } } break;
    case 479: { {   /* UVORIGIN x x x */
        yyval.v.x = yypvt[-2].f;
        yyval.v.y = yypvt[-1].f;
        yyval.v.z = yypvt[0].f;
    } } break;
    case 19: { {   /* no UAXIS */
        yyval.v.x = 0.0f;
        yyval.v.y = 0.0f;
        yyval.v.z = 0.0f;
    } } break;
    case 478: { {   /* UAXIS x x x x */
        yyval.v.x = yypvt[-2].f / yypvt[-3].f;
        yyval.v.y = yypvt[-1].f / yypvt[-3].f;
        yyval.v.z = yypvt[0].f / yypvt[-3].f;
    } } break;
    case 20: { {   /* no VAXIS */
        yyval.v.x = 0.0f;
        yyval.v.y = 0.0f;
        yyval.v.z = 0.0f;
    } } break;
    case 477: { {   /* VAXIS x x x x */
        yyval.v.x = yypvt[-2].f / yypvt[-3].f;
        yyval.v.y = yypvt[-1].f / yypvt[-3].f;
        yyval.v.z = yypvt[0].f / yypvt[-3].f;
    } } break;
    case 476: { { yyval.i = 0; } } break;   /* UV: none yet */
    case 475: { {   /* one more UV */
        *(T3D_UV*)nextListData(&uvList) = yypvt[0].uv;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 474: { {   /* UV x x */
        yyval.uv.u = yypvt[-1].f;
        yyval.uv.v = yypvt[0].f;
    } } break;
    case 21: { { yyval.i = 0; } } break;   /* no TWOSIDED */
    case 473: { { yyval.i = 1; } } break;   /* TWOSIDED */
    case 472: { {   /* BLITSPRITEDEFINITION TAG text RENDERMETHOD SIMPLESPRITE text ENDBLITSPRITEDEFINITION */
        void* definition;
        void* sprite;

        definition = t3dGetPointerFromDictionary(world, yypvt[-1].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for simple sprite: %s", yypvt[-1].s);
            YYABORT;
        }
        sprite = t3dCreateSimpleSprite(world, NULL, NULL, definition);
        if (sprite == NULL) {
            _t3dParseError(parser, "could not create Simple Sprite");
            YYABORT;
        }
        t3dFreeMemory(yypvt[-1].s);
        if (!t3dDefineBlitSprite(world, yypvt[-4].s, yypvt[-3].u, sprite)) {
            _t3dParseError(parser, "could not create blit sprite definition");
            YYABORT;
        }
        t3dFreeMemory(yypvt[-4].s);
    } } break;
    case 471: { {   /* in rule 470, after NUMFRAMES */
        if (newListNorm(&frameList, sizeof(void*), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 470: { {   /* SIMPLESPRITEDEF [n] SIMPLESPRITETAG NUMFRAMES {} BMINFO|FRAME... [CURRENTFRAME] [SLEEP] [SKIPFRAMES] ENDSIMPLESPRITEDEF [n] */
        if (yypvt[-7].i != getListLength(&frameList)) {
            _t3dParseError(parser, "NUMFRAMES is invalid");
            YYABORT;
        }
        if (!t3dDefineSimpleSprite(world, NULL, yypvt[-8].s, getListLength(&frameList), (void**)getListPtr(&frameList), yypvt[-4].u,
                                   yypvt[-3].i, yypvt[-2].i)) {
            _t3dParseError(parser, "could not create simple sprite definition");
            YYABORT;
        }
        deleteList(&frameList);
        t3dFreeMemory(yypvt[-8].s);
    } } break;
    case 469: { { yyval.i = yypvt[0].i; } } break;   /* SIMPLESPRITETAG text */
    /* 3DSPRITEDEF [n] 3DSPRITETAG [ENABLEGOURAUD2] [CENTEROFFSET] [NUMVERTICES] NUMBSPNODES [collision volume] [BOUNDINGRADIUS]
       END3DSPRITEDEF [n] */
    case 468: { {
        void* volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
        float radius = 1.0f;

        if (yypvt[-3].p)
            volume = yypvt[-3].p;
        if (yypvt[-2].f != 0.0f)
            radius = yypvt[-2].f;
        /* the DLL's own mistake: without NUMVERTICES yypvt[-5].list is 0, and getListLength reads from it */
        if (!_t3dDefine3DSprite(world, yypvt[-8].s, getListLength(yypvt[-5].list), (T3D_XYZ*)getListPtr(yypvt[-5].list),
                                  getListLength(&bspNodeList), (T3D_POLYGON*)getListPtr(&bspNodeList), yypvt[-7].i, &yypvt[-6].v,
                                  (T3D_RENDERINFO*)getListPtr(&renderList), volume, radius)) {
            _t3dParseError(parser, "could not create 3D sprite definition");
            YYABORT;
        }
        deleteList(yypvt[-5].list);
        resetList(&bspNodeList);
        resetList(&renderList);
        t3dFreeMemory(yypvt[-8].s);
    } } break;
    case 467: { { yyval.i = yypvt[0].i; } } break;   /* 3DSPRITETAG text */
    case 22: { { yyval.i = 0; } } break;   /* no ENABLEGOURAUD2 */
    case 466: { { yyval.i = 1; } } break;   /* ENABLEGOURAUD2 */
    case 23: { { yyval.i = 0; } } break;   /* no NUMVERTICES */
    case 465: { {   /* in rule 24, after NUMVERTICES */
        if (newListNorm(&vertexList, sizeof(T3D_XYZ), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 24: { {   /* NUMVERTICES {} XYZ... */
        if (yypvt[-2].i != getListLength(&vertexList)) {
            _t3dParseError(parser, "NUMVERTICES is invalid");
            YYABORT;
        }
        yyval.list = &vertexList;
    } } break;
    case 464: { { yyval.i = yypvt[0].i; } } break;   /* NUMVERTICES n */
    case 25: { { yyval.i = 0; } } break;   /* no XYZ... */
    case 26: { { yyval.i = yypvt[0].i; } } break;   /* XYZ... */
    case 463: { {   /* the first XYZ */
        *(T3D_XYZ*)nextListData(&vertexList) = yypvt[0].v;
        yyval.i = 1;
    } } break;
    case 462: { {   /* one more XYZ */
        *(T3D_XYZ*)nextListData(&vertexList) = yypvt[0].v;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 461: { {   /* XYZ x x x */
        yyval.v.x = yypvt[-2].f;
        yyval.v.y = yypvt[-1].f;
        yyval.v.z = yypvt[0].f;
    } } break;
    case 460: { {   /* in rule 27, after NUMBSPNODES */
        if (newListNorm(&bspNodeList, sizeof(T3D_POLYGON), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        if (newListNorm(&renderList, sizeof(T3D_RENDERINFO), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 27: { {   /* NUMBSPNODES {} BSPNODE... */
        if (yypvt[-2].i != getListLength(&bspNodeList)) {
            _t3dParseError(parser, "NUMBSPNODES is invalid");
            YYABORT;
        }
    } } break;
    case 459: { { yyval.i = yypvt[0].i; } } break;   /* NUMBSPNODES n */
    case 458: { {   /* the first BSPNODE */
        yypvt[0].node->number = 0;
        yyval.i = 1;
    } } break;
    case 457: { {   /* one more BSPNODE */
        yypvt[0].node->number = yypvt[-1].i;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 456: { { numUVs = getListLength(yypvt[0].list); } } break;   /* in rule 455, after NUMVERTICES */
    case 455: { {   /* BSPNODE [n] [NORMALABCD] NUMVERTICES {} RENDERMETHOD FRONTTREE BACKTREE ENDBSPNODE [n] */
        if (AddToRenderList(parser, &renderList, yypvt[-4].render))
            YYABORT;
        yyval.node = (T3D_POLYGON*)nextListData(&bspNodeList);
        yyval.node->type = 0x34;            /* a polygon */
        yyval.node->numVertices = getListLength(yypvt[-6].list);
        yyval.node->vertexIndexList = (unsigned int*)getListPtr(yypvt[-6].list);
        yyval.node->vertexList = (T3D_XYZ*)getListPtr(&vertexList);
        if (yypvt[-3].i)
            yyval.node->frontTree = (T3D_POLYGON*)getListData(&bspNodeList, yypvt[-3].i - 1);
        else
            yyval.node->frontTree = NULL;
        if (yypvt[-2].i)
            yyval.node->backTree = (T3D_POLYGON*)getListData(&bspNodeList, yypvt[-2].i - 1);
        else
            yyval.node->backTree = NULL;
        if (_t3dIsValidPlanarEquation(&yypvt[-7].plane)) {
            yyval.node->plane = yypvt[-7].plane;
        } else {
            if (_t3dCompute3DSpritePlane(parser, yyval.node))
                YYABORT;
        }
        resetList(yypvt[-6].list);
    } } break;
    case 454: { {   /* in rule 28, after VERTEXLIST */
        if (newListNorm(&numberList, sizeof(int), yypvt[-1].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 28: { {   /* NUMVERTICES VERTEXLIST {} n... */
        if (yypvt[-3].i != getListLength(&numberList)) {
            _t3dParseError(parser, "NUMVERTICES is invalid");
            YYABORT;
        }
        yyval.list = &numberList;
    } } break;
    case 453: { {   /* VERTEXLIST: the first n */
        *(int*)nextListData(&numberList) = yypvt[0].i - 1;
        yyval.i = 1;
    } } break;
    case 452: { {   /* VERTEXLIST: one more n */
        *(int*)nextListData(&numberList) = yypvt[0].i - 1;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 451: { { yyval.i = yypvt[0].i; } } break;   /* FRONTTREE n */
    case 450: { { yyval.i = yypvt[0].i; } } break;   /* BACKTREE n */
    case 449: { {   /* SIMPLESPRITE text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for simple sprite: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = t3dCreateSimpleSprite(world, NULL, NULL, definition);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create Simple Sprite");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 448: { {   /* 2DSPRITE text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for 2D sprite: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = t3dCreate2DSprite(world, definition, NULL);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create 2D Sprite");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 447: { {   /* BLITSPRITE text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for blit sprite: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = t3dCreateBlitSprite(world, definition);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create Blit Sprite");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 446: { {   /* 3DSPRITE text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for 3D sprite: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = t3dCreate3DSprite(world, definition, NULL);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create 3D Sprite");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 445: { {   /* DMSPRITE text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for DM sprite: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = s3dCreateDMSprite(world, definition, NULL);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create DM Sprite");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 444: { {   /* COMPOSITESPRITE text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for composite sprite: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = t3dCreateCompositeSprite(world, definition, NULL);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create Composite Sprite");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 443: { {   /* HIERARCHICALSPRITE text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for hierarchical sprite: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = t3dCreateHierarchicalSprite(world, definition, NULL);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create Hierarchical Sprite");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    /* NULLSPRITE */
    case 442: { { yyval.p = &t3dgnNullDataType; } } break;   /* 0x10a47ed0 */
    case 29: { { yyval.i = 0; } } break;   /* no CURRENTFRAME */
    case 441: { { yyval.i = yypvt[0].i - 1; } } break;   /* CURRENTFRAME n */
    case 440: { {   /* in rule 439, after NUMCOMPONENTS */
        if (newListNorm(&componentList, sizeof(CompositeComponent), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        if (newListNorm(&transformList, sizeof(FrameTrans), yypvt[-1].i * yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    /* COMPOSITESPRITEDEF [n] COMPOSITESPRITETAG NUMFRAMES NUMCOMPONENTS {} COMPONENT... [CURRENTFRAME] [SLEEP] [SKIPFRAMES] [CENTEROFFSET]
       [collision volume] [BOUNDINGRADIUS] ENDCOMPOSITESPRITEDEF [n] */
    case 439: { {
        void* volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
        float radius = 1.0f;
        int components = yypvt[-10].i;
        FrameTrans* transforms;
        FrameTrans* copy;
        int frames, count, i, j;

        if (components != getListLength(&componentList)) {
            _t3dParseError(parser, "NUMCOMPONENTS is invalid");
            YYABORT;
        }
        if (yypvt[-11].i * yypvt[-10].i != getListLength(&transformList)) {
            _t3dParseError(parser, "wrong number of FRAMETRANSFORM's");
            YYABORT;
        }
        if (yypvt[-3].p)
            volume = yypvt[-3].p;
        if (yypvt[-2].f != 0.0f)
            radius = yypvt[-2].f;
        transforms = (FrameTrans*)getListPtr(&transformList);
        frames = yypvt[-11].i;
        count = frames * components;
        /* the file has all the frames of one component in a row, the definition all the components of one frame */
        copy = (FrameTrans*)_alloca(count * sizeof(FrameTrans));
        for (i = 0; i < components; i++)
            for (j = 0; j < frames; j++)
                copy[j * components + i] = transforms[i * frames + j];
        for (i = 0; i < count; i++)
            transforms[i] = copy[i];
        if (!_t3dDefineCompositeSprite(world, yypvt[-12].s, yypvt[-11].u, getListLength(&componentList),
                                             (FrameTrans*)getListPtr(&transformList), yypvt[-7].u, yypvt[-6].u, yypvt[-5].i,
                                             (CompositeComponent*)getListPtr(&componentList), &yypvt[-4].v, volume, radius)) {
            _t3dParseError(parser, "could not define composite sprite");
            YYABORT;
        }
        resetList(&componentList);
        deleteList(&transformList);
        t3dFreeMemory(yypvt[-12].s);
    } } break;
    case 438: { { yyval.i = yypvt[0].i; } } break;   /* COMPOSITESPRITETAG text */
    case 437: { { yyval.i = yypvt[0].i; } } break;   /* NUMCOMPONENTS n */
    case 436: { { yyval.i = 1; } } break;   /* the first COMPONENT */
    case 435: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more COMPONENT */
    /* COMPONENT [n] sprite FRAMETRANSFORM... ENDCOMPONENT [n] */
    case 434: { { ((CompositeComponent*)nextListData(&componentList))->sprite = yypvt[-3].p; } } break;
    case 433: { { yyval.i = 1; } } break;   /* the first FRAMETRANSFORM */
    case 432: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more FRAMETRANSFORM */
    case 431: { {   /* FRAMETRANSFORM x n n n x x x: size, heading, pitch, roll and place; 512 to the circle */
        FrameTrans* transform = (FrameTrans*)nextListData(&transformList);

        /* never below 0: t3dCalculateCoefficientsFromHeadingPitchRoll always gives 1 */
        if (t3dCalculateCoefficientsFromHeadingPitchRoll((float)yypvt[-5].i, (float)yypvt[-4].i, (float)yypvt[-3].i, transform->matrix) < 0) {
            _t3dParseError(parser, "FrameTrans: ooops, gimbal lock\n");
            YYABORT;
        }
        transform->matrix[0][0] *= yypvt[-6].f;
        transform->matrix[0][1] *= yypvt[-6].f;
        transform->matrix[0][2] *= yypvt[-6].f;
        transform->matrix[1][0] *= yypvt[-6].f;
        transform->matrix[1][1] *= yypvt[-6].f;
        transform->matrix[1][2] *= yypvt[-6].f;
        transform->matrix[2][0] *= yypvt[-6].f;
        transform->matrix[2][1] *= yypvt[-6].f;
        transform->matrix[2][2] *= yypvt[-6].f;
        transform->position.x = yypvt[-2].f;
        transform->position.y = yypvt[-1].f;
        transform->position.z = yypvt[0].f;
        transform->inverseScaleSquared = 1.0f / (yypvt[-6].f * yypvt[-6].f);
    } } break;
    case 430: { {   /* in rule 429, after NUMFRAMES */
        if (newListNorm(&transformList, sizeof(T3D_FRAMETRANSFORM), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 429: { {   /* TRACKDEFINITION TAG text NUMFRAMES {} FRAMETRANSFORM... ENDTRACKDEFINITION */
        if (yypvt[-3].i != getListLength(&transformList)) {
            _t3dParseError(parser, "NUMFRAMES is invalid");
            YYABORT;
        }
        if (!_t3dDefineTrack(world, yypvt[-4].s, getListLength(&transformList), (T3D_FRAMETRANSFORM*)getListPtr(&transformList))) {
            _t3dParseError(parser, "could not define track: %s", yypvt[-4].s);
            YYABORT;
        }
        t3dFreeMemory(yypvt[-4].s);
        resetList(&transformList);
    } } break;
    /* TRACKINSTANCE TAG text DEFINITION [CURRENTFRAME] [REVERSE] [INTERPOLATE] [SLEEP] ENDTRACKINSTANCE; CURRENTFRAME is not used */
    case 428: { {
        void* definition;
        T3D_TRACKINSTANCE* track;

        definition = t3dGetPointerFromDictionary(world, yypvt[-5].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no track definition for %s", yypvt[-5].s);
            YYABORT;
        }
        track = t3dCreateTrack(world, NULL, NULL, definition);
        if (track == NULL) {
            _t3dParseError(parser, "could not create track: %s", yypvt[-6].s);
            YYABORT;
        }
        track->tag = yypvt[-6].s;
        if (t3dAddEntryToDictionary(world, track) < 0) {
            _t3dParseError(parser, "PostActorCreate: could not add track inst to dictionary");   /* the DLL's own mistake: not from there */
            YYABORT;
        }
        t3dSetTrackDefaultSpeed(track, 1.0f);
        t3dSetTrackDefaultReverse(track, yypvt[-3].i);
        t3dSetTrackDefaultInterpolate(track, yypvt[-2].i);
        t3dSetTrackDefaultUpdateInterval(track, yypvt[-1].i);
        t3dFreeMemory(yypvt[-5].s);
    } } break;
    case 30: { { yyval.i = 0; } } break;   /* no REVERSE */
    case 427: { { yyval.i = 1; } } break;   /* REVERSE */
    case 31: { { yyval.i = 0; } } break;   /* no INTERPOLATE */
    case 426: { { yyval.i = 1; } } break;   /* INTERPOLATE */
    case 425: { {   /* in rule 423, after NUMDAGS n */
        if (newListNorm(&dagList, sizeof(T3D_DAG), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        if (newListNorm(&memBlkList, sizeof(void*), 10)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 424: { {   /* in rule 423, after [NUMATTACHEDSKINS] */
        if (yypvt[0].i) {
            if (newListNorm(&attachedSkinList, sizeof(void*), yypvt[0].i)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
            if (newListNorm(&skinDagList, sizeof(int), yypvt[0].i)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    /* HIERARCHICALSPRITEDEF TAG text NUMDAGS n {} DAG... [NUMATTACHEDSKINS] {} [DMSPRITE...] [CENTEROFFSET] [collision volume] [BOUNDINGRADIUS]
       ENDHIERARCHICALSPRITEDEF */
    case 423: { {
        void* volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
        float radius = 1.0f;
        void** blocks;
        int i;

        if (yypvt[-9].i != getListLength(&dagList)) {
            _t3dParseError(parser, "NUMDAGS is invalid");
            YYABORT;
        }
        if (yypvt[-2].p)
            volume = yypvt[-2].p;
        if (yypvt[-1].f != 0.0f)
            radius = yypvt[-1].f;
        if (yypvt[-6].i) {
            if (yypvt[-6].i != getListLength(&attachedSkinList)) {
                _t3dParseError(parser, "NUMATTACHEDSKINS does not match actual number");
                YYABORT;
            }
        }
        if (parDefineHierarchicalSprite(parser, yypvt[-11].s, getListLength(&dagList), (T3D_DAG*)getListPtr(&dagList), &yypvt[-3].v, volume,
                                     radius, yypvt[-6].i, (void**)getListPtr(&attachedSkinList), (int*)getListPtr(&skinDagList))) {
            _t3dParseError(parser, "could not define hierarchical sprite");   /* never: parDefineHierarchicalSprite always gives 0 */
            YYABORT;
        }
        blocks = (void**)getListPtr(&memBlkList);
        for (i = 0; i < getListLength(&memBlkList); i++)
            t3dFreeMemory(*blocks++);
        deleteList(&memBlkList);
        deleteList(&attachedSkinList);
        deleteList(&skinDagList);
        resetList(&dagList);
        t3dFreeMemory(yypvt[-11].s);
    } } break;
    case 32: { { yyval.i = 0; } } break;   /* no NUMATTACHEDSKINS */
    case 422: { { yyval.i = yypvt[0].i; } } break;   /* NUMATTACHEDSKINS n */
    case 33: { { yyval.i = 0; } } break;   /* no DMSPRITE... */
    case 34: { { yyval.list = &attachedSkinList; } } break;   /* DMSPRITE... */
    case 421: { { yyval.i = 1; } } break;   /* the first DMSPRITE */
    case 420: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more DMSPRITE */
    case 419: { {   /* DMSPRITE text LINKSKINUPDATESTODAGINDEX n */
        void** skin;
        int* dagNumber;
        void* definition;
        void* sprite;

        definition = t3dGetPointerFromDictionary(world, yypvt[-2].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no sprite definition for %s", yypvt[-2].s);
            YYABORT;
        }
        if (s3dIsDMSpriteDefinitionValid(definition)) {
            _t3dParseError(parser, "sprite definition %s is invalid", yypvt[-2].s);
            YYABORT;
        }
        sprite = s3dCreateDMSprite(world, definition, NULL);
        if (sprite == NULL) {
            _t3dParseError(parser, "unable to create DMSprite instance", yypvt[-2].s);
            YYABORT;
        }
        t3dFreeMemory(yypvt[-2].s);
        skin = (void**)nextListData(&attachedSkinList);
        *skin = sprite;
        dagNumber = (int*)nextListData(&skinDagList);
        *dagNumber = yypvt[0].i - 1;
        yyval.p = sprite;
    } } break;
    case 418: { { yyval.i = 1; } } break;   /* the first DAG */
    case 417: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more DAG */
    case 416: { {   /* in rule 415, after NUMSUBDAGS n */
        resetList(&subDagList);
        if (yypvt[0].i > 0) {
            if (newListNorm(&subDagList, sizeof(T3D_DAG*), yypvt[0].i)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    case 415: { {   /* DAG [TAG] sprite [CENTEROFFSET] TRACK text NUMSUBDAGS n {} [SUBDAGLIST] ENDDAG; CENTEROFFSET is not used */
        T3D_DAG* dag;
        void* track;
        T3D_DAG** children;

        dag = (T3D_DAG*)nextListData(&dagList);
        track = t3dGetPointerFromDictionary(world, yypvt[-5].s);
        if (yypvt[-3].i != getListLength(&subDagList)) {
            _t3dParseError(parser, "NUMSUBDAGS is invalid");
            YYABORT;
        }
        if (yypvt[-3].i) {
            children = (T3D_DAG**)getListPtr(&subDagList);
            AddToMemBlkList(parser, &memBlkList, getListPtr(&subDagList));
        } else {
            children = NULL;
        }
        if (track == NULL) {
            _t3dParseError(parser, "no track instance for dag %s", yypvt[-5].s);
            YYABORT;
        }
        _t3dInitDag(dag, yypvt[-9].s, yypvt[-8].p, track, yypvt[-3].u, children);
        resetList(&subDagList);
        t3dFreeMemory(yypvt[-5].s);
        t3dFreeMemory(yypvt[-9].s);
    } } break;
    case 35: { { yyval.i = 0; } } break;   /* no TAG */
    case 414: { { yyval.i = yypvt[0].i; } } break;   /* TAG text */
    case 413: { { yyval.i = 1; } } break;   /* the first FRAMETRANSFORM */
    case 412: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more FRAMETRANSFORM */
    case 411: { {   /* FRAMETRANSFORM x n n n x x x: as in rule 431 */
        T3D_FRAMETRANSFORM* frame = (T3D_FRAMETRANSFORM*)nextListData(&transformList);

        t3dEulerToQuaternion((float)yypvt[-4].i, (float)yypvt[-3].i, (float)yypvt[-5].i, &frame->rotation);
        frame->position.x = yypvt[-2].f;
        frame->position.y = yypvt[-1].f;
        frame->position.z = yypvt[0].f;
        frame->scale = yypvt[-6].f;
    } } break;
    case 36: { { yyval.i = 0; } } break;   /* no SUBDAGLIST */
    case 37: { { yyval.i = yypvt[0].i; } } break;   /* SUBDAGLIST n... */
    case 410: { {   /* SUBDAGLIST: the first n */
        T3D_DAG** item = (T3D_DAG**)nextListData(&subDagList);

        *item = (T3D_DAG*)getListData(&dagList, yypvt[0].i - 1);
        yyval.i = 1;
    } } break;
    case 409: { {   /* SUBDAGLIST: one more n */
        T3D_DAG** item = (T3D_DAG**)nextListData(&subDagList);

        *item = (T3D_DAG*)getListData(&dagList, yypvt[0].i - 1);
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 408: { {   /* in rule 407, after NUMWORLDNODES */
        if (newListNorm(&worldNodeList, sizeof(WorldNode), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 407: { {   /* WORLDTREE NUMWORLDNODES {} WORLDNODE... ENDWORLDTREE */
        if (yypvt[-3].i != getListLength(&worldNodeList)) {
            _t3dParseError(parser, "NUMWORLDNODES is invalid");
            YYABORT;
        }
        world->nodes = (WorldNode*)getListPtr(&worldNodeList);
        resetList(&worldNodeList);
    } } break;
    case 406: { { yyval.i = yypvt[0].i; } } break;   /* NUMWORLDNODES n */
    case 405: { { yyval.i = 1; } } break;   /* the first WORLDNODE */
    case 404: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more WORLDNODE */
    case 403: { {   /* WORLDNODE [n] NORMALABCD WORLDREGIONTAG FRONTTREE BACKTREE ENDWORLDNODE [n] */
        WorldNode* node = (WorldNode*)nextListData(&worldNodeList);

        *(T3D_PLANAREQUATION*)node->normal = yypvt[-5].plane;
        node->regionNumber = yypvt[-4].i;   /* from 1; 0: no leaf */
        if (yypvt[-3].i)
            node->front = (WorldNode*)getListData(&worldNodeList, yypvt[-3].i - 1);
        else
            node->front = NULL;
        if (yypvt[-2].i)
            node->back = (WorldNode*)getListData(&worldNodeList, yypvt[-2].i - 1);
        else
            node->back = NULL;
    } } break;
    case 402: { {   /* NORMALABCD x x x x */
        yyval.plane.normal.x = yypvt[-3].f;
        yyval.plane.normal.y = yypvt[-2].f;
        yyval.plane.normal.z = yypvt[-1].f;
        yyval.plane.distance = yypvt[0].f;
    } } break;
    case 38: { { yyval.plane = InvalidPlanarEquation; } } break;   /* no NORMALABCD */
    case 401: { { yyval.plane = yypvt[0].plane; } } break;   /* NORMALABCD */
    case 400: { { yyval.i = yypvt[0].i; } } break;   /* WORLDREGIONTAG n */
    case 39: { { yyval.i = 0; } } break;   /* no AMBIENTLIGHT */
    case 399: { {   /* AMBIENTLIGHT text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for light: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = t3dCreateLight(world, definition);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create light");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 398: { {   /* POINTLIGHT [TAG] XYZ LIGHT RADIUSOFINFLUENCE [STATIC] [STATICINFLUENCE] [NUMREGIONS] [LIGHTSDYNAMICSCENE] ENDPOINTLIGHT */
        void* light;
        int i;

        if (!yypvt[-2].list) {   /* no NUMREGIONS, or 0 of them: 1: the light goes into each region it reaches; 0: only into those of REGIONS */
            light = t3dCreatePointLightEx(world, yypvt[-6].p, &yypvt[-7].v, yypvt[-5].f, 1);
            if (light == NULL) {
                _t3dParseError(parser, "could not create point light");
                YYABORT;
            }
        } else {
            light = t3dCreatePointLightEx(world, yypvt[-6].p, &yypvt[-7].v, yypvt[-5].f, 0);
            if (light == NULL) {
                _t3dParseError(parser, "could not create point light");
                YYABORT;
            }
        }
        if (yypvt[-4].i == 1) {
            if (t3dSetPointLightStaticFlag(light)) {
                _t3dParseError(parser, "could not set point light static flag");
                YYABORT;
            }
        }
        if (yypvt[-3].i == 1) {
            if (t3dSetPointLightStaticInfluenceFlag(light)) {
                _t3dParseError(parser, "could not set point light static influence flag");
                YYABORT;
            }
        }
        if (yypvt[-2].list) {
            for (i = 0; i < getListLength(yypvt[-2].list); i++) {
                if (t3dAddPointLightToRegion(world, light, *(int*)getListData(yypvt[-2].list, i))) {
                    _t3dParseError(parser, "could not add point light to region");
                    YYABORT;
                }
            }
            deleteList(yypvt[-2].list);
        }
        if (yypvt[-1].i)
            t3dSetPointLightDynamicSceneInfluenceFlag(light);
        if (yypvt[-8].s) {
            if (t3dSetPointLightTag(world, light, yypvt[-8].s)) {
                _t3dParseError(parser, "could not set point light tag");
                YYABORT;
            }
            if (t3dAddEntryToDictionary(world, light) < 0) {
                _t3dParseError(parser, "could not add point light to dictionary");
                YYABORT;
            }
            t3dFreeMemory(yypvt[-8].s);
        }
    } } break;
    case 397: { {   /* LIGHT text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (!definition || t3dIsLightDefinitionValid(definition)) {
            _t3dParseError(parser, "no definition for light: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = t3dCreateLight(world, definition);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create light");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 396: { { yyval.i = yypvt[0].i; } } break;   /* RADIUSOFINFLUENCE x */
    case 395: { {   /* in rule 394, after NUMREGIONS */
        resetList(&numberList);
        if (yypvt[0].i) {
            if (newListNorm(&numberList, sizeof(int), yypvt[0].i)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    case 394: { {   /* DIRECTIONALLIGHT [TAG] NORMAL LIGHT [STATIC] NUMREGIONS {} [REGIONS] ENDDIRECTIONALLIGHT */
        void* light;
        int i;

        if (yypvt[-3].i != getListLength(&numberList)) {
            _t3dParseError(parser, "NUMREGIONS is invalid");
            YYABORT;
        }
        light = t3dCreateDirectionalLight(world, yypvt[-5].p, &yypvt[-6].v);
        if (light == NULL) {
            _t3dParseError(parser, "could not create directional light");
            YYABORT;
        }
        if (yypvt[-7].s) {
            if (t3dSetObjectTag(world, light, yypvt[-7].s)) {
                _t3dParseError(parser, "could not set directional light tag");
                YYABORT;
            }
            if (t3dAddEntryToDictionary(world, light) < 0) {
                _t3dParseError(parser, "could not add directional light to dictionary");
                YYABORT;
            }
            t3dFreeMemory(yypvt[-7].s);
        }
        if (yypvt[-4].i == 1) {
            if (t3dSetDirectionalLightStaticFlag(light)) {
                _t3dParseError(parser, "could not set directional light static flag");
                YYABORT;
            }
        }
        if (yypvt[-3].i) {
            for (i = 0; i < getListLength(&numberList); i++) {
                if (t3dAddDirectionalLightToRegion(world, light, *(int*)getListData(&numberList, i))) {
                    _t3dParseError(parser, "could not add directional light to region");
                    YYABORT;
                }
            }
            deleteList(&numberList);
        }
    } } break;
    case 393: { {   /* NORMAL x x x */
        float x = yypvt[-2].f;
        float y = yypvt[-1].f;
        float z = yypvt[0].f;
        float scale = t3dFloatInvSqrt(x * x + y * y + z * z);

        yyval.v.x = scale * yypvt[-2].f;
        yyval.v.y = scale * yypvt[-1].f;
        yyval.v.z = scale * yypvt[0].f;
    } } break;
    case 40: { { yyval.i = 0; } } break;   /* no REGIONS */
    case 41: { { yyval.list = &numberList; } } break;   /* REGIONS n... */
    case 392: { {   /* REGIONS: the first n */
        int* item = (int*)nextListData(&numberList);

        *item = yypvt[0].i - 1;
        yyval.i = 1;
    } } break;
    case 391: { {   /* REGIONS: one more n */
        int* item = (int*)nextListData(&numberList);

        *item = yypvt[0].i - 1;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 390: { {   /* in rule 389, after NUMREGIONS */
        resetList(&numberList);
        if (yypvt[0].i) {
            if (newListNorm(&numberList, sizeof(int), yypvt[0].i)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    case 389: { {   /* AMBIENTLIGHT [TAG] LIGHT NUMREGIONS {} [REGIONS] ENDAMBIENTLIGHT */
        void* light = yypvt[-4].p;
        int i;

        if (yypvt[-3].i != getListLength(&numberList)) {
            _t3dParseError(parser, "NUMREGIONS is invalid");
            YYABORT;
        }
        if (yypvt[-5].s) {
            if (t3dSetObjectTag(world, light, yypvt[-5].s)) {
                _t3dParseError(parser, "could not set ambient light tag");
                YYABORT;
            }
            if (t3dAddEntryToDictionary(world, light) < 0) {
                _t3dParseError(parser, "could not add ambient light to dictionary");
                YYABORT;
            }
            t3dFreeMemory(yypvt[-5].s);
        }
        if (yypvt[-3].i) {
            for (i = 0; i < getListLength(&numberList); i++) {
                if (t3dSetRegionAmbientLight(t3dGetRegionFromRegionNumber(world, *(int*)getListData(&numberList, i)), light)) {
                    _t3dParseError(parser, "could not set ambient light for region");
                    YYABORT;
                }
            }
            deleteList(&numberList);
        }
    } } break;
    case 388: { {   /* in rule 42, after NUMREGIONS */
        if (newListNorm(&regionList, sizeof(T3D_REGION), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        parser->world->regionNumberMemory = t3dAllocateMemory(yypvt[0].i * sizeof(void*));
        if (!parser->world->regionNumberMemory) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        regionNumber = 1;
    } } break;
    case 42: { {   /* NUMREGIONS {} ACTIVEGEOMETRYREGION|REGION|SKYREGION... */
        if (yypvt[-2].i != getListLength(&regionList)) {
            _t3dParseError(parser, "NUMREGIONS is invalid");
            YYABORT;
        }
        resetList(&regionList);
    } } break;
    case 387: { { yyval.i = yypvt[0].i; } } break;   /* NUMREGIONS n */
    case 386: { {   /* in rule 385, after NUMREGIONS */
        resetList(&numberList);
        if (yypvt[0].i) {
            if (newListNorm(&numberList, sizeof(int), yypvt[0].i)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    case 43: { { yyval.i = 0; } } break;   /* no NUMREGIONS */
    case 385: { {   /* NUMREGIONS {} [REGIONS] */
        if (yypvt[-2].i != getListLength(&numberList)) {
            _t3dParseError(parser, "NUMREGIONS is invalid");
            YYABORT;
        }
        yyval.i = yypvt[0].i;
    } } break;
    case 44: { { yyval.i = 0; } } break;   /* no STATIC */
    case 384: { { yyval.i = 1; } } break;   /* STATIC */
    case 45: { { yyval.i = 0; } } break;   /* no STATICINFLUENCE */
    case 383: { { yyval.i = 1; } } break;   /* STATICINFLUENCE */
    case 46: { { yyval.i = 0; } } break;   /* no LIGHTSDYNAMICSCENE */
    case 382: { { yyval.i = 1; } } break;   /* LIGHTSDYNAMICSCENE */
    case 381: { {   /* the first ACTIVEGEOMETRYREGION|REGION|SKYREGION */
        yyval.i = 1;
        if (parAddRegionToWorld(parser, yypvt[0].region))
            YYABORT;
    } } break;
    case 380: { {   /* one more ACTIVEGEOMETRYREGION|REGION|SKYREGION */
        yyval.i = yypvt[-1].i + 1;
        if (parAddRegionToWorld(parser, yypvt[0].region))
            YYABORT;
    } } break;
    case 379: { {   /* SKYREGION */
        yyval.region = yypvt[0].region;
        regionNumber++;
    } } break;
    case 378: { {   /* REGION */
        yyval.region = yypvt[0].region;
        regionNumber++;
    } } break;
    case 377: { {   /* ACTIVEGEOMETRYREGION */
        yyval.region = yypvt[0].region;
        regionNumber++;
    } } break;
    /* SKYREGION [n] REGIONTAG [AMBIENTLIGHT] NUMREGIONVERTEX NUMACTIONS [CURRENTACTION] [FOGDISTANCE] [SPHERE] [USERDATA] ENDREGION [n] */
    case 376: { {
        yyval.region = (T3D_REGION*)nextListData(&regionList);
        yyval.region->type = 0x19;          /* a region */
        yyval.region->number = 0;
        yyval.region->tag = yypvt[-9].s;
        if (!yyval.region->tag)
            YYABORT;
        yyval.region->flags = 0;
        yyval.region->renderInfo = (RegionRenderInfo*)newSkyRegionRenderInfo(&actionList, yypvt[-5].i, &renderList, yypvt[-8].p, yypvt[-4].f);
        if (yypvt[-3].xyzSphere)
            yyval.region->boundingSphere = *yypvt[-3].xyzSphere;
        yyval.region->collisionInfo = (T3D_REGIONCOLLISIONINFO*)&t3dgnNullDataType;   /* 0x10a47ed0 */
        yyval.region->dynamicInfo = (T3D_REGIONDYNAMICINFO*)&t3dgnNullDataType;   /* 0x10a47ed0 */
        yyval.region->userData = yypvt[-2].p;
        resetList(yypvt[-7].list);          /* nothing gets the vertices, nor is their memory freed */
        resetList(&renderList);
        deleteList(&spriteList);
        resetList(&actionList);
    } } break;
    case 375: { { yyval.i = yypvt[0].i; } } break;   /* REGIONTAG text */
    case 374: { {   /* in rule 47, after NUMREGIONVERTEX */
        if (newListNorm(&vertexList, sizeof(T3D_XYZ), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 47: { {   /* NUMREGIONVERTEX {} XYZ... */
        if (yypvt[-2].i != getListLength(&vertexList)) {
            _t3dParseError(parser, "NUMREGIONVERTEX is invalid");
            YYABORT;
        }
        yyval.list = &vertexList;
    } } break;
    case 373: { { yyval.i = yypvt[0].i; } } break;   /* NUMREGIONVERTEX n */
    case 48: { { yyval.f = 1.0e30f; } } break;   /* no FOGDISTANCE: farther than anything */
    case 372: { { yyval.i = yypvt[0].i; } } break;   /* FOGDISTANCE x */
    case 371: { {   /* REGION, and the rest as in rule 364 */
        yyval.region = yypvt[0].region;
        regionInfo.type = 0x27;             /* what changes in a region */
        yyval.region->dynamicInfo = (T3D_REGIONDYNAMICINFO*)t3dAllocateMemory(sizeof(T3D_REGIONDYNAMICINFO));
        *yyval.region->dynamicInfo = regionInfo;
    } } break;
    case 370: { {   /* ACTIVEGEOMETRYREGION, and the rest as in rule 364 */
        yyval.region = yypvt[0].region;
        regionInfo.type = 0x29;             /* the same, of an active one; nothing treats the two differently */
        yyval.region->dynamicInfo = (T3D_REGIONDYNAMICINFO*)t3dAllocateMemory(sizeof(T3D_REGIONDYNAMICINFO));
        *yyval.region->dynamicInfo = regionInfo;
    } } break;
    case 369: { {   /* in rule 364, after REGIONTAG */
        yyval.region = (T3D_REGION*)nextListData(&regionList);
        yyval.region->type = 0x19;          /* a region */
        _t3dParseRefRegion(parser, yyval.region, regionNumber);
        memset(&regionInfo, 0, sizeof(regionInfo));
    } } break;
    case 368: { {   /* in rule 364, after NUMREGIONVERTEX */
        if (newListNorm(&vertexList, sizeof(T3D_XYZ), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 367: { {   /* in rule 364, after [XYZ...] */
        if (yypvt[-3].i != getListLength(&vertexList)) {
            _t3dParseError(parser, "NUMREGIONVERTEX is invalid");
            YYABORT;
        }
        resetList(&vertexList);             /* nothing gets the vertices, nor is their memory freed */
    } } break;
    /* in rule 364, after NUMWALLS */
    case 366: { { yypvt[-8].region->renderInfo = newRegionRenderInfo(yypvt[0].i, &wallList, yypvt[-3].i, yypvt[-7].p); } } break;
    case 365: { {   /* in rule 364, after [REGIONFOG] */
        RegionRenderInfo* definition = yypvt[-13].region->renderInfo;

        if (yypvt[-1].i)
            definition->listFormat = 1;     /* runs in 2 bytes: RegionRenderInfo in Zoneapi.h */
        definition->foggy = yypvt[0].i;
        definition->visibleLists = yypvt[-2].pointers[0];
        definition->nodes = yypvt[-2].pointers[1];
    } } break;
    /* [n] REGIONTAG {} [AMBIENTLIGHT] [NUMPROXIMALREGIONS] NUMREGIONVERTEX {} NUMRENDERVERTICES [XYZ...] {} NUMWALLS {} NUMOBSTACLES VISTREE
       [ENCODEDVISIBILITY] [REGIONFOG] {} [SPHERE] [ENABLEGOURAUD2] [REVERBVOLUME] [REVERBOFFSET] [USERDATA] [DMSPRITE] ENDREGION [n];
       the proximal regions, the obstacles and ENABLEGOURAUD2 are not used */
    case 364: { {
        yyval.region = yypvt[-22].region;
        yyval.region->number = 0;
        yyval.region->tag = yypvt[-23].s;
        if (!yyval.region->tag)
            YYABORT;
        yyval.region->flags = 0;
        if (yypvt[-7].xyzSphere)
            yyval.region->boundingSphere = *yypvt[-7].xyzSphere;
        yyval.region->dynamicInfo = NULL;
        yyval.region->userData = yypvt[-3].p;
        _t3dParseRefRegion(parser, NULL, 0);
        yyval.region->collisionInfo = (T3D_REGIONCOLLISIONINFO*)t3dAllocateMemory(sizeof(T3D_REGIONCOLLISIONINFO));
        if (!yyval.region->collisionInfo) {
            _t3dParseError(parser, "could not allocate Collision Info");
            YYABORT;
        }
        yyval.region->collisionInfo->type = 0x26;   /* a region's collision info; it holds nothing else */
        regionInfo.actorNumbers = (unsigned int*)t3dAllocateMemory(0x10 * sizeof(void*));   /* room for 16 actors and 3 lights at first */
        regionInfo.numActors = 0;
        regionInfo.maxActors = 0x10;
        regionInfo.numLights = 0;
        regionInfo.maxLights = 3;
        regionInfo.lights = (struct WorldLight**)t3dAllocateMemory(3 * sizeof(void*));
        if (!regionInfo.lights) {
            _t3dParseError(parser, "could not allocate memory for lights in region dynamic info");
            YYABORT;
        }
        regionInfo.field_1C = 0;            /* this and the next two: by their place a third list, which nothing uses (Zoneapi.h) */
        regionInfo.field_20 = 3;
        regionInfo.field_24 = NULL;
        if (t3dInitReferenceList(&regionInfo.zones, 3)) {   /* room for 3 at first */
            _t3dParseError(parser, "could not allocate memory for zones in region dynamic info");
            YYABORT;
        }
        regionInfo.reverbVolume = yypvt[-5].f;
        regionInfo.reverbOffset = yypvt[-4].i;
        if (yypvt[-2].i)
            yypvt[-22].region->renderInfo->sprite = yypvt[-2].p;
        if (yypvt[-14].i)
            resetList(&wallList);
        if (yypvt[-20].list)
            resetList(yypvt[-20].list);
    } } break;
    case 49: { { yyval.i = 0; } } break;   /* no DMSPRITE */
    case 363: { {   /* DMSPRITE text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for DM sprite: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = s3dCreateDMSprite(world, definition, NULL);
        if (yyval.p == NULL) {
            _t3dParseError(parser, "could not create DM Sprite");
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 50: { { yyval.i = 0; } } break;   /* no NUMPROXIMALREGIONS */
    case 362: { {   /* in rule 51, after NUMPROXIMALREGIONS */
        resetList(&proximalRegionList);
        if (yypvt[0].i > 0) {
            if (newListNorm(&proximalRegionList, sizeof(ProximalRegion), yypvt[0].i)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    case 51: { {   /* NUMPROXIMALREGIONS {} [PROXIMALREGION...] */
        if (yypvt[-2].i != getListLength(&proximalRegionList)) {
            _t3dParseError(parser, "NUMPROXIMALREGIONS is invalid");
            YYABORT;
        }
        yyval.list = yypvt[0].i > 0 ? &proximalRegionList : NULL;
    } } break;
    case 52: { { yyval.i = 0; } } break;   /* no ENCODEDVISIBILITY */
    case 361: { { yyval.i = 1; } } break;   /* ENCODEDVISIBILITY */
    case 360: { { yyval.i = yypvt[0].i; } } break;   /* NUMPROXIMALREGIONS n */
    case 359: { { yyval.i = 0; } } break;   /* PROXIMALREGION: none yet */
    case 358: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more PROXIMALREGION */
    case 357: { {   /* PROXIMALREGION n x */
        yyval.proximal = (ProximalRegion*)nextListData(&proximalRegionList);
        yyval.proximal->field_00 = 1;       /* nothing reads the list: see the record */
        yyval.proximal->regionNumber = yypvt[-1].i - 1;
        yyval.proximal->field_08 = yypvt[0].f;
    } } break;
    case 356: { {   /* in rule 53, after NUMACTIONS */
        if (newListNorm(&renderList, sizeof(T3D_RENDERINFO), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        if (newListNorm(&spriteList, sizeof(void*), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        if (newListNorm(&actionList, sizeof(ActorAction), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        levelNumber = 0;
    } } break;
    case 53: { {   /* NUMACTIONS {} ACTION... */
        if (yypvt[-2].i != getListLength(&actionList)) {
            _t3dParseError(parser, "NUMACTIONS is invalid");
            YYABORT;
        }
        /* An actor's levels are sprites, a sky region's are surfaces. The DLL's own mistake: this only finds as many of the one as of the
           other; any other mixture passes. */
        if (!(getListLength(&spriteList) ^ getListLength(&renderList))) {
            _t3dParseError(parser, "invalid LOD somewhere in action list");
            YYABORT;
        }
    } } break;
    case 355: { { yyval.i = yypvt[0].i; } } break;   /* NUMACTIONS n */
    case 354: { { yyval.i = 1; } } break;   /* the first ACTION */
    case 353: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more ACTION */
    case 352: { {   /* ACTION [n] NUMLEVELSOFDETAIL ENDACTION [n] */
        ActorAction* action = (ActorAction*)nextListData(&actionList);

        action->numLevelsOfDetail = getListLength(yypvt[-2].list);
        action->levelsOfDetail = (LevelOfDetail*)getListPtr(yypvt[-2].list);
        resetList(yypvt[-2].list);
    } } break;
    case 351: { {   /* in rule 54, after NUMLEVELSOFDETAIL */
        if (newListNorm(&levelList, sizeof(LevelOfDetail), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 54: { {   /* NUMLEVELSOFDETAIL {} LEVELOFDETAIL... */
        if (yypvt[-2].i != getListLength(&levelList)) {
            _t3dParseError(parser, "NUMLEVELSOFDETAIL is invalid");
            YYABORT;
        }
        yyval.list = &levelList;
    } } break;
    case 350: { { yyval.i = yypvt[0].i; } } break;   /* NUMLEVELSOFDETAIL n */
    case 349: { {   /* the first LEVELOFDETAIL */
        yypvt[0].level->startDistance = 0.0f;
        yyval.level = yypvt[0].level;
    } } break;
    case 348: { {   /* one more LEVELOFDETAIL */
        if (*(int*)&yypvt[0].level->startDistance == 0x7149F2CA)   /* 1.0e30: no MINDISTANCE */
            yypvt[0].level->startDistance = yypvt[-1].level->endDistance;
        yyval.level = yypvt[0].level;
    } } break;
    case 347: { {   /* LEVELOFDETAIL [n] sprite|RENDERMETHOD [MINDISTANCE] [MAXDISTANCE|DISTANCE] ENDLEVELOFDETAIL [n] */
        yyval.level = (LevelOfDetail*)nextListData(&levelList);
        yyval.level->startDistance = yypvt[-3].f;
        yyval.level->endDistance = yypvt[-2].f;
        yyval.level->spriteIndex = levelNumber++;
    } } break;
    case 346: { {   /* RENDERMETHOD */
        if (AddToRenderList(parser, &renderList, yypvt[0].render))
            YYABORT;
    } } break;
    case 345: { {   /* sprite */
        if (AddToSpriteInstList(parser, &spriteList, yypvt[0].p))
            YYABORT;
    } } break;
    case 55: { { yyval.f = 1.0e30f; } } break;   /* no MINDISTANCE: rules 349 and 348 put another number there */
    case 344: { { yyval.f = yypvt[0].f * yypvt[0].f; } } break;   /* MINDISTANCE x; the distances are kept squared */
    case 56: { { yyval.f = 1.0e30f; } } break;   /* no MAXDISTANCE|DISTANCE: no end */
    case 343: { { yyval.f = yypvt[0].f * yypvt[0].f; } } break;   /* MAXDISTANCE|DISTANCE x; squared */
    case 342: { { yyval.i = yypvt[0].i; } } break;   /* NUMREGIONVERTEX n */
    case 341: { { yyval.i = yypvt[0].i; } } break;   /* NUMRENDERVERTICES n */
    case 340: { {   /* in rule 57, after NUMWALLS */
        resetList(&wallList);
        if (yypvt[0].i) {
            if (newListNorm(&wallList, 0x70, yypvt[0].i)) {   /* 0x70: the size of an item; nothing is ever put into this list */
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    case 57: { {   /* NUMWALLS {} [WALL...] */
        if (yypvt[-2].i != getListLength(&wallList)) {   /* so any NUMWALLS above 0 ends here */
            _t3dParseError(parser, "NUMWALLS is invalid");
            YYABORT;
        }
        yyval.i = yypvt[-2].i;
    } } break;
    case 339: { { yyval.i = yypvt[0].i; } } break;   /* NUMWALLS n */
    case 338: { { yyval.i = 0; } } break;   /* WALL: none yet */
    case 337: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more WALL */
    case 336: { { numUVs = getListLength(yypvt[0].list); } } break;   /* in rule 335, after NUMVERTICES */
    case 335: { { resetList(yypvt[-4].list); } } break;   /* WALL [n] [FLOOR] [NORMALABCD] NUMVERTICES {} RENDERMETHOD ENDWALL [n] */
    case 58: { { yyval.i = 0; } } break;   /* no FLOOR */
    case 334: { { yyval.i = 1; } } break;   /* FLOOR */
    case 333: { {   /* in rule 332, after NUMOBSTACLES */
        if (newListNorm(&obstacleList, 0x1C, yypvt[0].i)) {   /* 0x1C: the size of an item; nothing is ever put into this list */
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 332: { { resetList(&obstacleList); } } break;   /* NUMOBSTACLES {} NUMCUTTINGOBSTACLES [OBSTACLE...] */
    case 331: { { yyval.i = yypvt[0].i; } } break;   /* NUMOBSTACLES n */
    case 330: { { yyval.i = yypvt[0].i; } } break;   /* NUMCUTTINGOBSTACLES n */
    case 329: { { yyval.i = 1; } } break;   /* the first OBSTACLE */
    case 59: { { yyval.i = 0; } } break;   /* no OBSTACLE... */
    case 60: { { yyval.i = yypvt[0].i; } } break;   /* OBSTACLE... */
    case 328: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more OBSTACLE */
    case 327: { { } } break;   /* OBSTACLE [n] [GEOMETRYCUTTINGOBSTACLE] obstacle shape NEXTREGION [FLOOR] [USERDATA] ENDOBSTACLE [n] */
    /* the obstacle shapes, rules 326 to 319 and 61: the first number names a region, and only 0 is taken; nothing is made of them */
    case 326: { {   /* XY_EDGE n n n */
        if (yypvt[-2].i) {
            _t3dParseError(parser, "other regions no longer supported");
            YYABORT;
        }
    } } break;
    case 325: { {   /* XY_LINE n n n */
        if (yypvt[-2].i) {
            _t3dParseError(parser, "other regions no longer supported");
            YYABORT;
        }
    } } break;
    case 324: { {   /* PLANE n n */
        if (yypvt[-1].i) {
            _t3dParseError(parser, "other regions no longer supported");
            YYABORT;
        }
    } } break;
    case 323: { {   /* XYZ_EDGE n n n */
        if (yypvt[-2].i) {
            _t3dParseError(parser, "other regions no longer supported");
            YYABORT;
        }
    } } break;
    case 322: { {   /* XY_VERTEX n n */
        if (yypvt[-1].i) {
            _t3dParseError(parser, "other regions no longer supported");
            YYABORT;
        }
    } } break;
    case 321: { {   /* XYZ_VERTEX n n */
        if (yypvt[-1].i) {
            _t3dParseError(parser, "other regions no longer supported");
            YYABORT;
        }
    } } break;
    case 320: { {   /* in rule 61, after NUMVERTICES */
        if (newListNorm(&numberList, sizeof(int), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 61: { {   /* EDGEPOLYGON n [NORMALABCD] NUMVERTICES {} [VERTEXLIST] n... */
        int* numbers;

        if (yypvt[-5].i) {
            _t3dParseError(parser, "other regions no longer supported");
            YYABORT;
        }
        if (yypvt[-3].i != getListLength(&numberList)) {
            _t3dParseError(parser, "NUMVERTICES is invalid");
            YYABORT;
        }
        numbers = (int*)getListPtr(&numberList);
        resetList(&numberList);
    } } break;
    case 319: { {   /* EDGEWALL n n */
        if (yypvt[-1].i) {
            _t3dParseError(parser, "other regions no longer supported");
            YYABORT;
        }
    } } break;
    case 62: { { yyval.i = 0; } } break;   /* no GEOMETRYCUTTINGOBSTACLE */
    case 318: { { yyval.i = 1; } } break;   /* GEOMETRYCUTTINGOBSTACLE */
    case 317: { { yyval.i = yypvt[0].i; } } break;   /* NEXTREGION n */
    case 316: { {   /* in rule 314, after NUMVISNODE */
        if (newListNorm(&visNodeList, sizeof(VisNode), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 315: { {   /* in rule 314, after NUMVISLIST */
        if (newListNorm(&regionListList, sizeof(VisibleList), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 314: { {   /* VISTREE NUMVISNODE {} NUMVISLIST {} VISNODE... VISIBLELIST... ENDVISTREE */
        if (yypvt[-6].i != getListLength(&visNodeList)) {
            _t3dParseError(parser, "NUMVISNODE is invalid");
            YYABORT;
        }
        yyval.pointers[1] = getListPtr(&visNodeList);
        resetList(&visNodeList);
        if (yypvt[-4].i != getListLength(&regionListList)) {
            _t3dParseError(parser, "NUMVISNODE is invalid");   /* the DLL's own mistake: it is NUMVISLIST */
            YYABORT;
        }
        yyval.pointers[0] = getListPtr(&regionListList);
        resetList(&regionListList);
    } } break;
    case 313: { { yyval.i = yypvt[0].i; } } break;   /* NUMVISNODE n */
    case 312: { { yyval.i = yypvt[0].i; } } break;   /* NUMVISLIST n */
    case 311: { { yyval.i = 1; } } break;   /* the first VISNODE */
    case 310: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more VISNODE */
    case 309: { {   /* VISNODE [n] NORMALABCD VISLISTINDEX FRONTTREE BACKTREE ENDVISNODE [n] */
        VisNode* node = (VisNode*)nextListData(&visNodeList);

        node->plane = yypvt[-5].plane;
        if (yypvt[-4].i)
            node->visibleList = (VisibleList*)getListData(&regionListList, yypvt[-4].i - 1);
        else
            node->visibleList = NULL;
        if (yypvt[-3].i)
            node->front = (VisNode*)getListData(&visNodeList, yypvt[-3].i - 1);
        else
            node->front = NULL;
        if (yypvt[-2].i)
            node->back = (VisNode*)getListData(&visNodeList, yypvt[-2].i - 1);
        else
            node->back = NULL;
    } } break;
    case 308: { { yyval.i = yypvt[0].i; } } break;   /* VISLISTINDEX n */
    case 307: { { yyval.i = 1; } } break;   /* the first VISIBLELIST */
    case 306: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more VISIBLELIST */
    case 305: { {   /* in rule 304, after RANGE n */
        resetList(&rangeList);
        if (yypvt[0].i > 0) {
            if (newListNorm(&rangeList, sizeof(short), yypvt[0].i)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    case 304: { {   /* VISIBLELIST [n] RANGE n {} [n...] ENDVISIBLELIST [n] */
        VisibleList* list = (VisibleList*)nextListData(&regionListList);

        if (yypvt[-4].i > 0)
            list->regions = (short*)getListPtr(&rangeList);
        else
            list->regions = NULL;
        list->length = yypvt[-4].i;
        if (list->length != getListLength(&rangeList)) {
            _t3dParseError(parser, "RANGE is invalid");
            YYABORT;
        }
        resetList(&rangeList);
    } } break;
    case 303: { { yyval.i = 0; } } break;   /* RANGE: none yet */
    case 302: { {   /* RANGE: one more n */
        short* item = (short*)nextListData(&rangeList);

        *item = yypvt[0].n - 1;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 63: { { yyval.i = 0; } } break;   /* no REGIONFOG */
    case 301: { { yyval.i = 1; } } break;   /* REGIONFOG */
    case 64: { { yyval.i = 0; } } break;   /* no REVERBVOLUME */
    case 300: { { yyval.i = yypvt[0].i; } } break;   /* REVERBVOLUME x */
    case 65: { { yyval.i = 0; } } break;   /* no REVERBOFFSET */
    case 299: { { yyval.i = yypvt[0].i; } } break;   /* REVERBOFFSET n */
    /* ACTORDEF [n] ACTORTAG [ACTIVEGEOMETRY] [CALLBACK] NUMACTIONS [CURRENTACTION] [LOCATION] [collision volume] [USERDATA] ENDACTORDEF [n] */
    case 298: { {
        ActorAction* actions;
        T3D_LOCATION* place;
        void* volume;

        actions = (ActorAction*)getListPtr(&actionList);
        place = &DefActorLocation;
        volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
        if (yypvt[-4].p)
            place = &yypvt[-4].location[0];
        if (yypvt[-3].p)
            volume = yypvt[-3].p;
        if (!_t3dDefineActor(world, yypvt[-9].s, getListLength(&actionList), (ActorAction*)getListPtr(&actionList), yypvt[-7].p, yypvt[-2].p,
                            place, volume, &DefActorRenderVolume, 0.0f, 0.0f, yypvt[-5].u, (void**)getListPtr(&spriteList), yypvt[-8].i)) {
            _t3dParseError(parser, "could not define actor");
            YYABORT;
        }
        deleteList(&renderList);
        deleteList(&spriteList);
        resetList(&actionList);
        t3dFreeMemory(yypvt[-9].s);
    } } break;
    /* ACTORINST [n] DEFINITION [TAG] [ACTIVE] [CURRENTACTION] [LOCATION] [collision volume] [SPRITESIZE] [BOUNDINGRADIUS] [SCALEFACTOR] [SOUND]
       [RGBDEFORMATIONTRACK] [USEBOUNDINGBOX] [USERDATA] ENDACTORINST [n] */
    case 297: { {
        void* definition;
        void* volume;
        void* actor;
        float radius;

        definition = t3dGetPointerFromDictionary(world, yypvt[-14].s);
        volume = NULL;
        if (0.0f != (float)((radius = yypvt[-8].uv.u) * yypvt[-8].uv.v))
            volume = t3dCreateSphylinder(yypvt[-8].uv.v, radius);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for actor: %s", yypvt[-14].s);
            YYABORT;
        }
        if (!volume && (yypvt[-7].f == 0.0f || yypvt[-6].f == 0.0f)) {
            _t3dParseError(parser, "could not create volume");
            YYABORT;
        }
        if (yypvt[-4].p) {
            /* the DLL's own mistake: actor is only made below, so with an RGBDEFORMATIONTRACK this reads whatever stands in the variable */
            if (*(int*)t3dGetActorSprite(actor, 0, 0) != 0x48) {   /* a DM sprite */
                _t3dParseError(parser, "mush attach a DMTrack to a DMSprite.");
                YYABORT;
            }
        }
        actor = t3dCreateActorEx(world, definition, yypvt[-13].s, yypvt[-10].p, yypvt[-9].p, volume, yypvt[-6].f, yypvt[-7].f, yypvt[-3].i,
                                 yypvt[-2].p);
        if (actor == NULL) {
            _t3dParseError(parser, "could not create instance of %s for actor: %s", yypvt[-14].s, yypvt[-13].s);
            YYABORT;
        }
        if (yypvt[-4].p)
            t3dSetActorDMRGBTrack(actor, yypvt[-4].p);
        if (PostActorCreate(parser, actor, yypvt[-13].s, yypvt[-12].i, yypvt[-11].i, yypvt[-5].s))
            YYABORT;
        if (yypvt[-9].p) {
            if (*(int*)yypvt[-9].p == 2)            /* a polyhedron; 4: a sphere list, 0x2A: a sphere */
                t3dDestroyPolyhedron(world, yypvt[-9].p);
            else if (*(int*)yypvt[-9].p == 4)
                t3dDestroySphereList(world, yypvt[-9].p);
            else if (*(int*)yypvt[-9].p == 0x2A)
                t3dFreeMemory(yypvt[-9].p);
        }
        if (volume)
            t3dDestroyVolume(world, volume);
        t3dFreeMemory(yypvt[-14].s);
        t3dFreeMemory(yypvt[-13].s);
        /* The DLL's own mistake: rules 79 and 267 set no value, so this is no name but what was left in its place of the stack. After
           SCALEFACTOR x it is the number x, whose bits are freed as if they were an address. */
        if (yypvt[-5].s)
            t3dFreeMemory(yypvt[-5].s);
    } } break;
    case 66: { { yyval.i = 0; } } break;   /* no USEBOUNDINGBOX */
    case 296: { { yyval.i = 1; } } break;   /* USEBOUNDINGBOX */
    case 295: { { yyval.i = yypvt[0].i; } } break;   /* ACTORTAG text */
    case 67: { { yyval.i = 0; } } break;   /* no TAG */
    case 294: { { yyval.i = yypvt[0].i; } } break;   /* TAG text */
    case 68: { { yyval.i = 0; } } break;   /* no ACTIVEGEOMETRY */
    case 293: { { yyval.i = 1; } } break;   /* ACTIVEGEOMETRY */
    case 69: { { yyval.i = 0; } } break;   /* no CALLBACK */
    case 292: { {   /* CALLBACK text */
        yyval.p = GetCallbackPtr(world, yypvt[0].s);
        if (!yyval.p && !parser->numCallbackWarnings) {
            _t3dParseError(parser, "could not find callback: %s\nAdditional warnings will be suppressed", yypvt[0].s);
            parser->numCallbackWarnings++;      /* only a warning, so it is not counted among the errors */
            {
                int* errors = &parser->numErrors;

                (*errors)--;
            }
        }
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 291: { { yyval.i = yypvt[0].i; } } break;   /* DEFINITION text */
    case 70: { { yyval.i = 0; } } break;   /* no ACTIVE */
    case 290: { { yyval.i = 1; } } break;   /* ACTIVE */
    case 71: { { yyval.i = 0; } } break;   /* no CURRENTACTION */
    case 289: { { yyval.i = yypvt[0].i - 1; } } break;   /* CURRENTACTION n */
    case 72: { { yyval.i = 0; } } break;   /* no LOCATION */
    case 288: { {   /* LOCATION n x x x n n n */
        yyval.location = &location;
        location.position.x = yypvt[-5].f;
        location.position.y = yypvt[-4].f;
        location.position.z = yypvt[-3].f;
        location.heading = (float)yypvt[-2].i;
        location.pitch = (float)yypvt[-1].i;
        location.roll = (float)yypvt[0].i;
        location.regionNumber = yypvt[-6].i - 1;
    } } break;
    case 73: { { yyval.i = 0; } } break;   /* no collision volume */
    case 287: { { yyval.i = yypvt[0].i; } } break;   /* SPHERE */
    case 286: { { yyval.i = yypvt[0].i; } } break;   /* POLYHEDRON */
    case 285: { { yyval.i = yypvt[0].i; } } break;   /* SPHERELIST */
    /* SPRITEVOLUMEONLY */
    case 284: { { yyval.p = &t3dgnSpriteVolumeOnlyDataType; } } break;   /* 0x100f9314 */
    case 283: { {   /* SPHERE x */
        yyval.sphere = (Sphere*)t3dAllocateMemory(sizeof(Sphere));
        if (yyval.sphere == NULL) {
            _t3dParseError(parser, "could not allocate collision volume");
            YYABORT;
        }
        yyval.sphere->type = 0x2A;          /* a sphere */
        yyval.sphere->radius = yypvt[0].f;
    } } break;
    case 74: { { yyval.i = 0; } } break;   /* no SPHERE */
    case 282: { {   /* SPHERE x x x x */
        xyzSphere.type = 0x2B;              /* a sphere with a place of its own */
        yyval.xyzSphere = &xyzSphere;
        xyzSphere.center.x = yypvt[-3].f;
        xyzSphere.center.y = yypvt[-2].f;
        xyzSphere.center.z = yypvt[-1].f;
        xyzSphere.radius = yypvt[0].f;
    } } break;
    case 75: { { yyval.i = 0; } } break;   /* no BOUNDINGRADIUS */
    case 281: { { yyval.i = yypvt[0].i; } } break;   /* BOUNDINGRADIUS x */
    case 280: { {   /* POLYHEDRONDEFINITION TAG text BOUNDINGRADIUS x SCALEFACTOR x [NUMVERTICES] NUMFACES ENDPOLYHEDRONDEFINITION */
        int result;

        /* the DLL's own mistake: without NUMVERTICES yypvt[-2].list is 0, and getListLength reads from it */
        result = parDefinePolyhedron(parser, yypvt[-7].s, yypvt[-5].f, yypvt[-3].f, getListLength(yypvt[-2].list),
                                                   (T3D_XYZ*)getListPtr(yypvt[-2].list), getListLength(yypvt[-1].list),
                                                   getListPtr(yypvt[-1].list));
        CleanupPolyhedronDefinition(yypvt[-2].list, yypvt[-1].list);
        if (result)
            YYABORT;
        t3dFreeMemory(yypvt[-7].s);
    } } break;
    case 279: { {   /* POLYHEDRON DEFINITION text [TAG] [SCALEFACTOR] ENDPOLYHEDRON */
        if (parCreatePolyhedron(parser, &yyval.p, yypvt[-3].s, yypvt[-2].s, yypvt[-1].f))
            YYABORT;
        t3dFreeMemory(yypvt[-3].s);
        if (yypvt[-2].s)
            t3dFreeMemory(yypvt[-2].s);
    } } break;
    case 76: { { yyval.i = 0; } } break;   /* no SCALEFACTOR */
    case 278: { { yyval.i = yypvt[0].i; } } break;   /* SCALEFACTOR x */
    case 277: { {   /* in rule 77, after NUMFACES */
        if (newListNorm(&polygonList, 0x20, yypvt[0].i)) {   /* 0x20: the size of a T3D_EDGEPOLYGON (Geom.h) */
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 77: { {   /* NUMFACES {} FACE... */
        if (yypvt[-2].i != getListLength(&polygonList)) {
            _t3dParseError(parser, "NUMFACES is invalid");
            YYABORT;
        }
        yyval.list = &polygonList;
    } } break;
    case 276: { { yyval.i = yypvt[0].i; } } break;   /* NUMFACES n */
    case 275: { { yyval.i = 1; } } break;   /* the first FACE */
    case 274: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more FACE */
    case 273: { {   /* FACE [n] [NORMALABCD] NUMVERTICES ENDFACE [n] */
        void* polygon = nextListData(&polygonList);

        if (CreateEdgePolygon(parser, polygon, yypvt[-2].list, &vertexList, &yypvt[-3].plane))
            YYABORT;
        deleteList(yypvt[-2].list);
    } } break;
    case 272: { {   /* in rule 271, after NUMSPHERES n */
        if (newListNorm(&vertexList, sizeof(T3D_XYZ), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        if (newListNorm(&radiusList, sizeof(float), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 271: { {   /* SPHERELISTDEFINITION TAG text BOUNDINGRADIUS x SCALEFACTOR x NUMSPHERES n {} SPHERE... ENDSPHERELISTDEFINITION */
        if (yypvt[-3].i != getListLength(&vertexList)) {
            _t3dParseError(parser, "NUMSPHERES is invalid");
            YYABORT;
        }
        if (parDefineSphereList(parser, yypvt[-9].s, yypvt[-7].f, yypvt[-5].f, yypvt[-3].u, (T3D_XYZ*)getListPtr(&vertexList),
                                      (float*)getListPtr(&radiusList)))
            YYABORT;
        deleteList(&vertexList);
        deleteList(&radiusList);
        t3dFreeMemory(yypvt[-9].s);
    } } break;
    case 270: { {   /* SPHERE x x x x */
        T3D_XYZ* center = (T3D_XYZ*)nextListData(&vertexList);
        float* radius = (float*)nextListData(&radiusList);

        center->x = yypvt[-3].f;
        center->y = yypvt[-2].f;
        center->z = yypvt[-1].f;
        *radius = yypvt[0].f;
    } } break;
    case 269: { {   /* SPHERELIST DEFINITION text [TAG] [SCALEFACTOR] ENDSPHERELIST */
        if (parCreateSphereList(parser, &yyval.p, yypvt[-3].s, yypvt[-2].s, yypvt[-1].f))
            YYABORT;
        t3dFreeMemory(yypvt[-3].s);
        if (yypvt[-2].s)
            t3dFreeMemory(yypvt[-2].s);
    } } break;
    case 78: { {   /* no SPRITESIZE */
        yyval.uv.u = 0.0f;
        yyval.uv.v = 0.0f;
    } } break;
    case 268: { { yyval.uv = yypvt[0].uv; } } break;   /* SPRITESIZE */
    case 79: { { } } break;   /* no SOUND */
    case 267: { { } } break;   /* SOUND text; rule 297 does not get the text */
    /* the words for sounds, rules 266 to 238, are read, and nothing is made of them */
    /* SOUNDDEFINITION TAG text DRYWAVE [WETWAVE] [NUMBUFFERS] [VOLUME] [PAN] [DOPPLER] [IMMEDIATE] [UPDATE] [TEMPORARY] [INTERRUPT] [SYNC]
       [REVERB] [LOOP] [DELTATIME] [DESTROYTIME] ENDSOUNDDEFINITION */
    case 266: { { } } break;
    /* SOUNDINSTANCE DEFINITION text [TAG] [XYZ] [BEGINTIME] [VOLUME] [PAN] [DOPPLER] [IMMEDIATE] [UPDATE] [TEMPORARY] [INTERRUPT] [SYNC] [REVERB]
       [LOOP] [DELTATIME] [DESTROYTIME] ENDSOUNDINSTANCE */
    case 265: { { } } break;
    case 264: { { } } break;   /* DRYWAVE text [TAG] */
    case 80: { { } } break;   /* no WETWAVE */
    case 263: { { } } break;   /* WETWAVE text [TAG] */
    case 81: { { } } break;   /* no NUMBUFFERS */
    case 262: { { } } break;   /* NUMBUFFERS n */
    case 82: { { } } break;   /* no VOLUME */
    case 261: { { } } break;   /* VOLUME x CONSTANT */
    case 260: { { } } break;   /* VOLUME x POSITIONBASED */
    case 83: { { } } break;   /* no PAN */
    case 259: { { } } break;   /* PAN x */
    case 258: { { } } break;   /* PAN POSITIONBASED */
    case 84: { { } } break;   /* no DOPPLER */
    case 257: { { } } break;   /* DOPPLER x CONSTANT */
    case 256: { { } } break;   /* DOPPLER x POSITIONBASED */
    case 85: { { } } break;   /* no IMMEDIATE */
    case 255: { { } } break;   /* IMMEDIATE OFF */
    case 254: { { } } break;   /* IMMEDIATE ON */
    case 86: { { } } break;   /* no UPDATE */
    case 253: { { } } break;   /* UPDATE OFF */
    case 252: { { } } break;   /* UPDATE ON */
    case 87: { { } } break;   /* no TEMPORARY */
    case 251: { { } } break;   /* TEMPORARY OFF */
    case 250: { { } } break;   /* TEMPORARY ON */
    case 88: { { } } break;   /* no INTERRUPT */
    case 249: { { } } break;   /* INTERRUPT OFF */
    case 248: { { } } break;   /* INTERRUPT ON */
    case 89: { { } } break;   /* no SYNC */
    case 247: { { } } break;   /* SYNC OFF */
    case 246: { { } } break;   /* SYNC ON */
    case 90: { { } } break;   /* no REVERB */
    case 245: { { } } break;   /* REVERB OFF */
    case 244: { { } } break;   /* REVERB ON */
    case 91: { { } } break;   /* no LOOP */
    case 243: { { } } break;   /* LOOP OFF */
    case 242: { { } } break;   /* LOOP ON */
    case 92: { { } } break;   /* no DELTATIME */
    case 241: { { } } break;   /* DELTATIME n */
    case 93: { { } } break;   /* no DESTROYTIME */
    case 240: { { } } break;   /* DESTROYTIME n */
    case 94: { { } } break;   /* no XYZ */
    case 239: { { } } break;   /* XYZ */
    case 95: { { } } break;   /* no BEGINTIME */
    case 238: { { } } break;   /* BEGINTIME n */
    case 237: { {   /* in rule 236, after NUMREGIONS */
        resetList(&numberList);
        if (yypvt[0].i) {
            if (newListNorm(&numberList, sizeof(int), yypvt[0].i)) {
                _t3dParseError(parser, "out of memory");
                YYABORT;
            }
        }
    } } break;
    case 236: { {   /* ZONE [TAG] NUMREGIONS {} [REGIONS] [USERDATA] ENDZONE */
        void* zone;
        int i;

        zone = t3dCreateZone(world);
        if (zone == NULL) {
            _t3dParseError(parser, "could not create zone");
            YYABORT;
        }
        if (yypvt[-5].s) {
            if (t3dSetObjectTag(world, zone, yypvt[-5].s)) {
                _t3dParseError(parser, "could not set zone tag");
                YYABORT;
            }
            if (t3dAddEntryToDictionary(world, zone) < 0) {
                _t3dParseError(parser, "could not add zone to dictionary");
                YYABORT;
            }
            t3dFreeMemory(yypvt[-5].s);
        }
        if (yypvt[-4].i != getListLength(&numberList)) {
            _t3dParseError(parser, "NUMREGIONS is invalid");
            YYABORT;
        }
        if (yypvt[-4].i) {
            for (i = 0; i < getListLength(&numberList); i++) {
                void* region = t3dGetRegionFromRegionNumber(world, *(int*)getListData(&numberList, i));

                if (t3dAddRegionToZone(world, region, zone)) {
                    _t3dParseError(parser, "could not add region to zone");
                    YYABORT;
                }
            }
            deleteList(&numberList);
        }
        if (yypvt[-1].i)
            t3dSetZoneUserData(zone, yypvt[-1].p);
    } } break;
    /* PCLOUDDEFINITION TAG text PARTICLETYPE particle type SPAWNTYPE spawn type [cloud flags] MAXPCLOUDSIZE n [GRAVITYMULT] [GRAVITYXYZ]
       PCLOUDDURATION n [SPAWNBOX] [SPAWNRADIUS] [SPAWNANGLE] LIFESPAN n [SPAWNVELOCITYXYZ] SPAWNVELOCITYMULT x SPAWNRATE n SPAWNSCALE x [TINT]
       [BOUNDINGBOX] [BLITSPRITEDEFINITION] ENDPCLOUDDEFINITION */
    case 235: { {
        T3D_XYZ* boundsMax = yypvt[-2].vector ? yypvt[-2].vector + 1 : NULL;
        T3D_XYZ* spawnMax = yypvt[-15].vector ? yypvt[-15].vector + 1 : NULL;

        if (!_t3dDefineParticleCloud(world, yypvt[-27].s, yypvt[-25].i, yypvt[-22].i, yypvt[-20].u, yypvt[-19].f, &yypvt[-18].v,
                                     yypvt[-2].vector, boundsMax, yypvt[-23].i, yypvt[-16].i,
                                     yypvt[-15].vector, spawnMax, &yypvt[-10].v, yypvt[-14].f,
                                     yypvt[-13].f, yypvt[-11].i, yypvt[-8].f, yypvt[-6].u, yypvt[-4].f, &yypvt[-3].color, yypvt[-1].p)) {
            _t3dParseError(parser, "could not create PCloud definition");
            YYABORT;
        }
        t3dFreeMemory(yypvt[-27].s);
    } } break;
    case 96: { { yyval.i = 0; } } break;   /* no BLITSPRITEDEFINITION */
    case 234: { {   /* BLITSPRITEDEFINITION text */
        void* definition;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no definition for blit sprite: %s", yypvt[0].s);
            YYABORT;
        }
        yyval.p = definition;
    } } break;
    case 97: { { yyval.i = 0; } } break;   /* no GRAVITYMULT */
    case 233: { { yyval.i = yypvt[0].i; } } break;   /* GRAVITYMULT x */
    case 98: { {   /* no GRAVITYXYZ */
        yyval.v.x = 0.0f;
        yyval.v.y = 0.0f;
        yyval.v.z = 0.0f;
    } } break;
    case 232: { {   /* GRAVITYXYZ x x x; the DLL's own mistake: the three numbers are lost */
        yyval.v.x = 0.0f;
        yyval.v.y = 0.0f;
        yyval.v.z = 0.0f;
    } } break;
    case 99: { { yyval.i = 0; } } break;   /* no SPAWNBOX */
    case 231: { {   /* SPAWNBOX XYZ x x x XYZ x x x */
        spawnBox[0].x = yypvt[-6].f;
        spawnBox[0].y = yypvt[-5].f;
        spawnBox[0].z = yypvt[-4].f;
        spawnBox[1].x = yypvt[-2].f;
        spawnBox[1].y = yypvt[-1].f;
        spawnBox[1].z = yypvt[0].f;
        yyval.vector = spawnBox;
    } } break;
    case 100: { { yyval.i = 0; } } break;   /* no SPAWNRADIUS */
    case 230: { { yyval.i = yypvt[0].i; } } break;   /* SPAWNRADIUS x */
    case 101: { { yyval.i = 0; } } break;   /* no SPAWNANGLE */
    case 229: { { yyval.i = yypvt[0].i; } } break;   /* SPAWNANGLE x */
    case 102: { {   /* no SPAWNVELOCITYXYZ */
        yyval.v.x = 0.0f;
        yyval.v.y = 0.0f;
        yyval.v.z = 0.0f;
    } } break;
    case 228: { {   /* SPAWNVELOCITYXYZ x x x; the DLL's own mistake: the three numbers are lost */
        yyval.v.x = 0.0f;
        yyval.v.y = 0.0f;
        yyval.v.z = 0.0f;
    } } break;
    case 103: { {   /* no TINT */
        yyval.color.r = 0xFF;
        yyval.color.g = 0xFF;
        yyval.color.b = 0xFF;
    } } break;
    case 227: { {   /* TINT n n n */
        yyval.color.r = yypvt[-2].c;
        yyval.color.g = yypvt[-1].c;
        yyval.color.b = yypvt[0].c;
    } } break;
    case 226: { { yyval.i = 1; } } break;   /* POINT */
    case 225: { { yyval.i = 2; } } break;   /* LINE */
    case 224: { { yyval.i = 3; } } break;   /* BLITSPRITE */
    case 223: { { yyval.i = 4; } } break;   /* SPLASH */
    case 222: { { yyval.i = 0; } } break;   /* BOX */
    case 221: { { yyval.i = 1; } } break;   /* SPHERE */
    case 220: { { yyval.i = 2; } } break;   /* RING */
    case 219: { { yyval.i = 3; } } break;   /* SPRAY */
    case 218: { { yyval.i = 4; } } break;   /* DISK */
    case 217: { { yyval.i = 5; } } break;   /* RING2 */
    case 216: { { yyval.i = 0; } } break;   /* cloud flags: none yet */
    case 215: { { yyval.i = yypvt[-1].i | yypvt[0].i; } } break;   /* one more cloud flag */
    case 214: { { yyval.i = 1; } } break;   /* AUTODESTROY */
    case 213: { { yyval.i = 2; } } break;   /* COLLIDE */
    case 212: { { yyval.i = 4; } } break;   /* RESPAWN */
    case 211: { { yyval.i = 8; } } break;   /* VIEWRELX */
    case 210: { { yyval.i = 0x10; } } break;   /* VIEWRELY */
    case 209: { { yyval.i = 0x20; } } break;   /* VIEWRELZ */
    case 208: { { yyval.i = 0x80; } } break;   /* BROWNIAN */
    case 207: { { yyval.i = 0x100; } } break;   /* FADE */
    case 206: { { yyval.i = 0x400; } } break;   /* UPDATEBBOX */
    case 205: { { yyval.i = 0x800; } } break;   /* POINTGRAVITY */
    case 204: { { yyval.i = 0x4000; } } break;   /* OBJECTRELATIVE */
    case 203: { { yyval.i = 0x8000; } } break;   /* PARENTOBJECTRELATIVE */
    case 202: { { yyval.i = 0x10000; } } break;   /* SPAWNSCALERELATIVE */
    case 201: { { yyval.i = 0x20000; } } break;   /* HIDEWITHSPAWNOBJECT */
    /* MATERIALDEFINITION TAG text RENDERMETHOD [RGBPEN|PEN] [BRIGHTNESS] [SCALEDAMBIENT] [SIMPLESPRITEINST] [TWOSIDED] [UVSHIFTPERMS]
       ENDMATERIALDEFINITION */
    case 200: { {
        MaterialDefinition* material;

        if (!t3dGetPointerFromDictionary(world, yypvt[-8].s)) {
            material = s3dDefineMaterial(world, NULL, yypvt[-8].s);
            if (material == NULL) {
                _t3dParseError(parser, "could not create material definition");
                YYABORT;
            }
            material->pen = yypvt[-6].c;
            {
                int* field_28 = &material->field_28;   /* nothing uses it: Materapi.h */

                *field_28 = 0;
            }
            material->renderMethod = yypvt[-7].i;
            s3dSetMaterialDefConstantIntensity(world, material, yypvt[-5].f);
            s3dSetMaterialDefAmbientScalar(world, material, yypvt[-4].f);
            s3dSetMaterialDefSimpleSprite(world, material, yypvt[-3].p);
            s3dSetMaterialDefTwoSided(world, material, yypvt[-2].i);
            s3dSetMaterialDefUVShiftPerMs(world, material, yypvt[-1].uv.u, yypvt[-1].uv.v);
        }
        t3dFreeMemory(yypvt[-8].s);
    } } break;
    case 104: { {   /* no UVSHIFTPERMS */
        yyval.uv.u = 0.0f;
        yyval.uv.v = 0.0f;
    } } break;
    case 199: { {   /* UVSHIFTPERMS x x */
        yyval.uv.u = yypvt[-1].f;
        yyval.uv.v = yypvt[0].f;
    } } break;
    case 198: { {   /* in rule 197, after NUMMATERIALS */
        if (newListNorm(&materialList, sizeof(void*), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 105: { {   /* in rule 197, after MATERIAL... */
        /* The DLL's own mistake: this compares the number of materials read with itself. The palette gets NUMMATERIALS of them all the
           same: with too large a number the last ones are 0, and s3dCreateMaterialPalette 0x1001cf90 reads from there. */
        if (yypvt[0].i != getListLength(&materialList)) {
            _t3dParseError(parser, "NUMMATERIALS is invalid");
            YYABORT;
        }
    } } break;
    case 197: { {   /* MATERIALPALETTE TAG text NUMMATERIALS {} MATERIAL... {} ENDMATERIALPALETTE */
        void* palette;

        void** materials = (void**)getListPtr(&materialList);

        palette = s3dCreateMaterialPalette(world, yypvt[-4].u, materials, 1);   /* 1: with a tint for each */
        deleteList(&materialList);
        if (yypvt[-5].s) {
            if (t3dSetObjectTag(world, palette, yypvt[-5].s)) {
                _t3dParseError(parser, "could not set material palette tag");
                YYABORT;
            }
            if (t3dAddEntryToDictionary(world, palette) < 0) {
                _t3dParseError(parser, "could not add material palette to dictionary");
                YYABORT;
            }
            t3dFreeMemory(yypvt[-5].s);
        }
    } } break;
    case 196: { { yyval.i = yypvt[0].i; } } break;   /* NUMMATERIALS n */
    case 195: { {   /* MATERIAL text */
        void** item;
        void* material;

        material = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (material == NULL) {
            _t3dParseError(parser, "no material definition for %s", yypvt[0].s);
            YYABORT;
        }
        item = (void**)nextListData(&materialList);
        *item = material;
        t3dFreeMemory(yypvt[0].s);
    } } break;
    case 194: { { yyval.i = 1; } } break;   /* the first MATERIAL */
    case 193: { { yyval.i = yypvt[-1].i + 1; } } break;   /* one more MATERIAL */
    /* DMSPRITEDEF TAG text [CENTEROFFSET] [NUMVERTICES] [NUMUVS] [NUMVERTEXNORMALS] [NUMRGBS|NUMRGBAS] [NUMVERTEXCHAINS] [SKINASSIGNMENTGROUPS]
       MATERIALPALETTE text [NUMFACES] [NUMMESHOPS] [DEFORMATIONTRACK] [RGBDEFORMATIONTRACK] [FACEMATERIALGROUPS] [VERTEXMATERIALGROUPS] [HOTSPOT]
       [collision volume] [BOUNDINGRADIUS] [BOUNDINGBOX] ENDDMSPRITEDEF */
    case 192: { {
        int vertexCount = 0;
        void* vertices = NULL;
        int uvCount = 0;
        void* uvs = NULL;
        int normalCount = 0;
        void* normals = NULL;
        int rgbCount = 0;
        void* rgbs = NULL;
        int chainCount = 0;
        void* chains = NULL;
        int skinGroupCount = 0;
        void* skinGroups = NULL;
        int faceCount = 0;
        void* faces = NULL;
        int meshOpCount = 0;
        void* meshOps = NULL;
        void* palette;
        void* volume = &t3dgnNullDataType;   /* 0x10a47ed0 */
        float radius = 1.0f;
        int faceMaterialCount = 0;
        int vertexMaterialCount = 0;
        void* box = NULL;
        T3D_XYZ lightOffset = { 0, 0, 0 };   /* the file's HOTSPOT is read, but not used */
        S3D_DMSPRITEDEFINITION* definition;

        if (yypvt[-18].list) {
            vertexCount = getListLength(yypvt[-18].list);
            vertices = getListPtr(yypvt[-18].list);
        }
        if (yypvt[-17].list) {
            uvCount = getListLength(yypvt[-17].list);
            uvs = getListPtr(yypvt[-17].list);
        }
        if (yypvt[-16].list) {
            normalCount = getListLength(yypvt[-16].list);
            normals = getListPtr(yypvt[-16].list);
        }
        if (yypvt[-15].list) {
            rgbCount = getListLength(yypvt[-15].list);
            rgbs = getListPtr(yypvt[-15].list);
        }
        if (yypvt[-14].list) {
            chainCount = getListLength(yypvt[-14].list);
            chains = getListPtr(yypvt[-14].list);
        }
        if (yypvt[-13].list) {
            skinGroupCount = getListLength(yypvt[-13].list);
            skinGroups = getListPtr(yypvt[-13].list);
        }
        palette = t3dGetPointerFromDictionary(world, yypvt[-11].s);
        if (palette == NULL) {
            _t3dParseError(parser, "no material definition for %s", yypvt[-11].s);
            YYABORT;
        }
        if (yypvt[-10].list) {
            faceCount = getListLength(yypvt[-10].list);
            faces = getListPtr(yypvt[-10].list);
        }
        if (yypvt[-9].list) {
            meshOpCount = getListLength(yypvt[-9].list);
            meshOps = getListPtr(yypvt[-9].list);
        }
        if (yypvt[-6].list)
            faceMaterialCount = getListLength(yypvt[-6].list);
        if (yypvt[-5].list)
            vertexMaterialCount = getListLength(yypvt[-5].list);
        if (yypvt[-3].p)
            volume = yypvt[-3].p;
        if (yypvt[-2].f != 0.0f)
            radius = yypvt[-2].f;
        if (yypvt[-1].p)
            box = yypvt[-1].p;
        /* the DLL's own mistake: of FACEMATERIALGROUPS and VERTEXMATERIALGROUPS it gets how many there are, but 0 for the list, and
           reads from there */
        definition = s3dDefineDMSprite(world, yypvt[-20].s, vertexCount, vertices, uvCount, uvs, normalCount, normals, rgbCount, rgbs,
                                       chainCount, chains, faceCount, faces, palette, skinGroupCount, skinGroups, faceMaterialCount, NULL,
                                       vertexMaterialCount, NULL, meshOpCount, meshOps, yypvt[-8].p, yypvt[-7].p, &yypvt[-19].v, &lightOffset,
                                       volume, radius, box);
        if (definition == NULL) {
            _t3dParseError(parser, "could not create DMSprite definition");
            YYABORT;
        }
        if (yypvt[-15].list && rgbHasAlpha == 1)
            definition->flags |= 0x200000;      /* the colors have an alpha */
        if (!yypvt[-8].p && !skinGroupCount)
            s3dComputeDMSpriteDefPlanarEquations(definition, 1);   /* 1: also which axis each face faces most */
        if (yypvt[-18].list)
            deleteList(yypvt[-18].list);
        if (yypvt[-17].list)
            deleteList(yypvt[-17].list);
        if (yypvt[-16].list)
            deleteList(yypvt[-16].list);
        if (yypvt[-15].list)
            deleteList(yypvt[-15].list);
        if (yypvt[-14].list)
            deleteList(yypvt[-14].list);
        if (yypvt[-13].list)
            deleteList(yypvt[-13].list);
        t3dFreeMemory(yypvt[-11].s);
        if (yypvt[-10].list)
            deleteList(yypvt[-10].list);
        if (yypvt[-9].list)
            deleteList(yypvt[-9].list);
        if (yypvt[-6].list)
            deleteList(yypvt[-6].list);
        if (yypvt[-5].list)
            deleteList(yypvt[-5].list);
        t3dFreeMemory(yypvt[-20].s);
    } } break;
    case 106: { { yyval.i = 0; } } break;   /* no BOUNDINGBOX */
    case 191: { {   /* BOUNDINGBOX XYZ x x x XYZ x x x */
        boundingBox[0].x = yypvt[-6].f;
        boundingBox[0].y = yypvt[-5].f;
        boundingBox[0].z = yypvt[-4].f;
        boundingBox[1].x = yypvt[-2].f;
        boundingBox[1].y = yypvt[-1].f;
        boundingBox[1].z = yypvt[0].f;
        yyval.vector = boundingBox;
    } } break;
    case 107: { {   /* no HOTSPOT */
        yyval.v.x = 0.0f;
        yyval.v.y = 0.0f;
        yyval.v.z = 0.0f;
    } } break;
    case 190: { {   /* HOTSPOT x x x */
        yyval.v.x = yypvt[-2].f;
        yyval.v.y = yypvt[-1].f;
        yyval.v.z = yypvt[0].f;
    } } break;
    case 108: { { yyval.i = 0; } } break;   /* no NUMUVS */
    case 189: { {   /* in rule 109, after NUMUVS n */
        if (newListNorm(&uvList, sizeof(T3D_UV), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 109: { {   /* NUMUVS n {} [UV...] */
        /* the DLL's own mistake: this compares the number of UVs read with itself, so a wrong n is not noticed */
        if (yypvt[0].i != getListLength(&uvList)) {
            _t3dParseError(parser, "NUMUVS does not match actual number");
            YYABORT;
        }
        yyval.list = &uvList;
    } } break;
    case 110: { { yyval.i = 0; } } break;   /* no NUMVERTEXNORMALS */
    case 188: { {   /* in rule 111, after NUMVERTEXNORMALS n */
        if (newListNorm(&normalList, sizeof(T3D_XYZ), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 111: { {   /* NUMVERTEXNORMALS n {} XYZ...; a wrong n is not noticed, as in rule 109 */
        if (yypvt[0].i != getListLength(&normalList)) {
            _t3dParseError(parser, "NUMVERTEXNORMALS does not match actual number");
            YYABORT;
        }
        yyval.list = &normalList;
    } } break;
    case 187: { {   /* the first XYZ */
        T3D_XYZ* item = (T3D_XYZ*)nextListData(&normalList);

        *item = yypvt[0].v;
        yyval.i = 1;
    } } break;
    case 186: { {   /* one more XYZ */
        T3D_XYZ* item = (T3D_XYZ*)nextListData(&normalList);

        *item = yypvt[0].v;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 112: { {   /* no NUMRGBS|NUMRGBAS */
        yyval.i = 0;
        rgbHasAlpha = 0;
    } } break;
    case 185: { {   /* in rule 113, after NUMRGBS n */
        if (newListNorm(&rgbList, sizeof(Color), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 113: { {   /* NUMRGBS n {} RGB...; a wrong n is not noticed, as in rule 109 */
        if (yypvt[0].i != getListLength(&rgbList)) {
            _t3dParseError(parser, "NUMRGBS does not match actual number");
            YYABORT;
        }
        rgbHasAlpha = 0;
        yyval.list = &rgbList;
    } } break;
    case 184: { {   /* in rule 114, after NUMRGBAS n */
        if (newListNorm(&rgbList, sizeof(Color), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 114: { {   /* NUMRGBAS n {} RGBA...; a wrong n is not noticed, as in rule 109 */
        if (yypvt[0].i != getListLength(&rgbList)) {
            _t3dParseError(parser, "NUMRGBAS does not match actual number");
            YYABORT;
        }
        rgbHasAlpha = 1;
        yyval.list = &rgbList;
    } } break;
    case 183: { {   /* the first RGB */
        Color* item = (Color*)nextListData(&rgbList);

        *item = yypvt[0].color;
        yyval.i = 1;
    } } break;
    case 182: { {   /* one more RGB */
        Color* item = (Color*)nextListData(&rgbList);

        *item = yypvt[0].color;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 181: { {   /* RGB x x x */
        int r, g, b;

        r = (int)(yypvt[-2].f * 256.0f);
        g = (int)(yypvt[-1].f * 256.0f);
        b = (int)(yypvt[0].f * 256.0f);
        r = r < 0 ? 0 : r > 255 ? 255 : r;
        g = g < 0 ? 0 : g > 255 ? 255 : g;
        b = b < 0 ? 0 : b > 255 ? 255 : b;
        yyval.color.r = r;
        yyval.color.g = g;
        yyval.color.b = b;
        yyval.color.a = 0xFF;
    } } break;
    case 180: { {   /* the first RGBA */
        Color* item = (Color*)nextListData(&rgbList);

        *item = yypvt[0].color;
        yyval.i = 1;
    } } break;
    case 179: { {   /* one more RGBA */
        Color* item = (Color*)nextListData(&rgbList);

        *item = yypvt[0].color;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 178: { {   /* RGBA x x x x */
        int r, g, b, a;

        r = (int)(yypvt[-3].f * 256.0f);
        g = (int)(yypvt[-2].f * 256.0f);
        b = (int)(yypvt[-1].f * 256.0f);
        a = (int)(yypvt[0].f * 256.0f);
        r = r < 0 ? 0 : r > 255 ? 255 : r;
        g = g < 0 ? 0 : g > 255 ? 255 : g;
        b = b < 0 ? 0 : b > 255 ? 255 : b;
        a = a < 0 ? 0 : a > 255 ? 255 : a;
        yyval.color.r = r;
        yyval.color.g = g;
        yyval.color.b = b;
        yyval.color.a = a;
    } } break;
    case 115: { { yyval.i = 0; } } break;   /* no NUMVERTEXCHAINS */
    case 177: { {   /* in rule 116, after NUMVERTEXCHAINS n */
        if (newListNorm(&vertexChainList, sizeof(S3D_SEGMENTCHAIN), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 116: { {   /* NUMVERTEXCHAINS n {} SEGMENTCHAIN...; a wrong n is not noticed, as in rule 109 */
        if (yypvt[0].i != getListLength(&vertexChainList)) {
            _t3dParseError(parser, "NUMVERTEXCHAINS does not match actual number");
            YYABORT;
        }
        yyval.list = &vertexChainList;
    } } break;
    case 176: { {   /* the first SEGMENTCHAIN */
        S3D_SEGMENTCHAIN* item = (S3D_SEGMENTCHAIN*)nextListData(&vertexChainList);

        *item = yypvt[0].chain;
        yyval.i = 1;
    } } break;
    case 175: { {   /* one more SEGMENTCHAIN */
        S3D_SEGMENTCHAIN* item = (S3D_SEGMENTCHAIN*)nextListData(&vertexChainList);

        *item = yypvt[0].chain;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 174: { {   /* SEGMENTCHAIN n n n */
        yyval.chain.field_00 = yypvt[-2].i != 0;
        yyval.chain.field_01 = yypvt[-1].c - 1;
        yyval.chain.field_02 = yypvt[0].n - 1;
    } } break;
    case 117: { { yyval.i = 0; } } break;   /* no NUMMESHOPS */
    case 173: { {   /* in rule 118, after NUMMESHOPS n */
        if (newListNorm(&meshOpList, sizeof(S3D_DMSPRITEOP), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 118: { {   /* NUMMESHOPS n {} MESHOP_VA|MESHOP_EL|MESHOP_SW|MESHOP_FA... */
        if (yypvt[0].i != yypvt[-2].i) {
            _t3dParseError(parser, "NUMMESHOPS does not match actual number");
            YYABORT;
        }
        yyval.list = &meshOpList;
    } } break;
    case 172: { {   /* the first MESHOP_VA|MESHOP_EL|MESHOP_SW|MESHOP_FA */
        S3D_DMSPRITEOP* item = (S3D_DMSPRITEOP*)nextListData(&meshOpList);

        *item = yypvt[0].op;
        yyval.i = 1;
    } } break;
    case 171: { {   /* one more MESHOP_VA|MESHOP_EL|MESHOP_SW|MESHOP_FA */
        S3D_DMSPRITEOP* item = (S3D_DMSPRITEOP*)nextListData(&meshOpList);

        *item = yypvt[0].op;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 170: { {   /* MESHOP_FA n */
        yyval.op.type = 2;                  /* a face goes */
        yyval.op.operand.index = yypvt[0].i - 1;
    } } break;
    case 169: { {   /* MESHOP_SW n n n */
        yyval.op.type = 1;                  /* a corner of a face moves to another vertex */
        yyval.op.operand.index = yypvt[-2].i - 1;
        yyval.op.corner = yypvt[-1].n - 1;
        yyval.op.vertex = yypvt[0].n - 1;
    } } break;
    case 168: { {   /* MESHOP_EL x */
        yyval.op.type = 4;                  /* a distance */
        yyval.op.operand.distance = yypvt[0].f;
    } } break;
    case 167: { {   /* MESHOP_VA n */
        yyval.op.type = 3;                  /* a vertex goes */
        yyval.op.operand.index = yypvt[0].i - 1;
    } } break;
    case 119: { { yyval.i = 0; } } break;   /* no SKINASSIGNMENTGROUPS */
    case 166: { {   /* in rule 120, after SKINASSIGNMENTGROUPS n */
        if (newListNorm(&skinGroupList, sizeof(DMSkinRun), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 120: { {   /* SKINASSIGNMENTGROUPS n {} n n...; a wrong n is not noticed, as in rule 109 */
        if (yypvt[0].i != getListLength(&skinGroupList)) {
            _t3dParseError(parser, "invalid number of skin groups");
            YYABORT;
        }
        yyval.list = &skinGroupList;
    } } break;
    case 165: { {   /* SKINASSIGNMENTGROUPS: the first n n */
        DMSkinRun* group = (DMSkinRun*)nextListData(&skinGroupList);

        group->count = yypvt[-1].n;
        group->dag = yypvt[0].n - 1;
        yyval.i = 1;
    } } break;
    case 164: { {   /* SKINASSIGNMENTGROUPS: one more n n */
        DMSkinRun* group = (DMSkinRun*)nextListData(&skinGroupList);

        group->count = yypvt[-1].n;
        group->dag = yypvt[0].n - 1;
        yyval.i = yypvt[-2].i + 1;
    } } break;
    case 121: { { yyval.i = 0; } } break;   /* no VERTEXMATERIALGROUPS */
    case 163: { {   /* in rule 122, after VERTEXMATERIALGROUPS n */
        if (newListNorm(&vertexMaterialList, sizeof(DMMaterialRun), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 122: { {   /* VERTEXMATERIALGROUPS n {} n n...; a wrong n is not noticed, as in rule 109 */
        if (yypvt[0].i != getListLength(&vertexMaterialList)) {
            _t3dParseError(parser, "invalid number of material groups");
            YYABORT;
        }
        yyval.list = &vertexMaterialList;
    } } break;
    case 162: { {   /* VERTEXMATERIALGROUPS: the first n n */
        DMMaterialRun* group = (DMMaterialRun*)nextListData(&vertexMaterialList);

        group->count = yypvt[-1].n;
        group->material = yypvt[0].n - 1;
        yyval.i = 1;
    } } break;
    case 161: { {   /* VERTEXMATERIALGROUPS: one more n n */
        DMMaterialRun* group = (DMMaterialRun*)nextListData(&vertexMaterialList);

        group->count = yypvt[-1].n;
        group->material = yypvt[0].n - 1;
        yyval.i = yypvt[-2].i + 1;
    } } break;
    case 123: { { yyval.i = 0; } } break;   /* no FACEMATERIALGROUPS */
    case 160: { {   /* in rule 124, after FACEMATERIALGROUPS n */
        if (newListNorm(&faceMaterialList, sizeof(DMMaterialRun), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 124: { {   /* FACEMATERIALGROUPS n {} n n...; a wrong n is not noticed, as in rule 109 */
        if (yypvt[0].i != getListLength(&faceMaterialList)) {
            _t3dParseError(parser, "invalid number of material groups");
            YYABORT;
        }
        yyval.list = &faceMaterialList;
    } } break;
    case 159: { {   /* FACEMATERIALGROUPS: the first n n */
        DMMaterialRun* group = (DMMaterialRun*)nextListData(&faceMaterialList);

        group->count = yypvt[-1].n;
        group->material = yypvt[0].n - 1;
        yyval.i = 1;
    } } break;
    case 158: { {   /* FACEMATERIALGROUPS: one more n n */
        DMMaterialRun* group = (DMMaterialRun*)nextListData(&faceMaterialList);

        group->count = yypvt[-1].n;
        group->material = yypvt[0].n - 1;
        yyval.i = yypvt[-2].i + 1;
    } } break;
    case 125: { { yyval.i = 0; } } break;   /* no NUMFACES */
    case 157: { {   /* in rule 126, after NUMFACES n */
        if (newListNorm(&faceList, sizeof(S3D_DMFACE), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 126: { {   /* NUMFACES n {} DMFACE...; a wrong n is not noticed, as in rule 109 */
        if (yypvt[0].i != getListLength(&faceList)) {
            _t3dParseError(parser, "NUMFACES does not match actual number");
            YYABORT;
        }
        yyval.list = &faceList;
    } } break;
    case 156: { {   /* the first DMFACE */
        S3D_DMFACE* item = (S3D_DMFACE*)nextListData(&faceList);

        *item = *yypvt[0].face;
        yyval.i = 1;
    } } break;
    case 155: { {   /* one more DMFACE */
        S3D_DMFACE* item = (S3D_DMFACE*)nextListData(&faceList);

        *item = *yypvt[0].face;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 154: { {   /* DMFACE TRIANGLE n n n MATERIALINDEX n VCHAINS n n n n n n [PASSABLE] ENDDMFACE; VCHAINS are not used */
        yyval.face = &face;
        face.type = 0x4B;                   /* a face of a DM sprite */
        face.flags = 0;
        face.vertex1 = yypvt[-13].n - 1;
        face.vertex2 = yypvt[-12].n - 1;
        face.vertex3 = yypvt[-11].n - 1;
        face.material = yypvt[-9].i - 1;
        if (yypvt[-1].i == 1)
            face.flags = 0x10;              /* passable */
    } } break;
    case 127: { { yyval.i = 0; } } break;   /* no NUMFACE2S; no state of the tables leads to rules 127 to 132, so they are never used */
    case 128: { {   /* never used, see rule 127 */
        if (newListNorm(&face2List, sizeof(S3D_DMFACE2), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 129: { {   /* never used, see rule 127 */
        if (yypvt[0].i != getListLength(&face2List)) {
            _t3dParseError(parser, "NUMFACE2S does not match actual number");
            YYABORT;
        }
        yyval.list = &face2List;
    } } break;
    case 130: { {   /* never used, see rule 127 */
        S3D_DMFACE2* item = (S3D_DMFACE2*)nextListData(&face2List);

        *item = *yypvt[0].face2;
        yyval.i = 1;
    } } break;
    case 131: { {   /* never used, see rule 127 */
        S3D_DMFACE2* item = (S3D_DMFACE2*)nextListData(&face2List);

        *item = *yypvt[0].face2;
        yyval.i = yypvt[-1].i + 1;
    } } break;
    case 132: { {   /* never used, see rule 127 */
        yyval.face2 = &face2;
        face2.flags = 0;
        face2.vertex1 = yypvt[-4].n - 1;
        face2.vertex2 = yypvt[-3].n - 1;
        face2.vertex3 = yypvt[-2].n - 1;
        if (yypvt[-1].i == 1)
            face2.flags = 0x10;             /* passable */
    } } break;
    case 133: { { yyval.i = 0; } } break;   /* no PASSABLE */
    case 153: { { yyval.i = 1; } } break;   /* PASSABLE */
    case 134: { { yyval.i = 0; } } break;   /* no DEFORMATIONTRACK */
    case 152: { {   /* DEFORMATIONTRACK text */
        void* definition;
        void* track;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no track definition for %s", yypvt[0].s);
            YYABORT;
        }
        track = s3dCreateDMTrack(world, definition, -1, 1.0f);   /* it plays without end, one frame in each interval */
        if (track == NULL) {
            _t3dParseError(parser, "unable to instantiate track from %s", yypvt[0].s);
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
        yyval.p = track;
    } } break;
    /* rule 588: DEFORMATIONTRACKDEF TAG text NUMVERTICES n NUMFRAMES {} [CURRENTFRAME] [SLEEP] [XYZDEFORMATIONFRAME...] {}
       ENDDEFORMATIONTRACKDEF */
    case 151: { {   /* in rule 588, after NUMFRAMES */
        if (newListNorm(&dmTrackFrameList, sizeof(void*), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
    } } break;
    case 150: { {   /* in rule 588, after [XYZDEFORMATIONFRAME...] */
        int i;

        if (getListLength(&dmTrackFrameList) && yypvt[-4].i != getListLength(&dmTrackFrameList)) {
            _t3dParseError(parser, "NUMFRAMES does not match actual number");
            YYABORT;
        }
        /* the DLL's own mistake: whether each frame has as many places as this NUMVERTICES says is not tested, and s3dDefineDMTrack
           copies that many from each */
        if (!s3dDefineDMTrack(world, yypvt[-7].s, yypvt[-5].u, yypvt[-4].u, yypvt[-2].i, yypvt[-1].u,
                              !getListLength(&dmTrackFrameList) ? NULL : (void**)getListPtr(&dmTrackFrameList))) {
            _t3dParseError(parser, "unable to define deformation track %s", yypvt[-7].s);
            YYABORT;
        }
        for (i = 0; i < getListLength(&dmTrackFrameList); i++)
            t3dFreeMemory(*(void**)getListData(&dmTrackFrameList, i));
        deleteList(&dmTrackFrameList);
        t3dFreeMemory(yypvt[-7].s);
    } } break;
    case 149: { {   /* XYZDEFORMATIONFRAME [NUMVERTICES] ENDXYZDEFORMATIONFRAME */
        void** item = (void**)nextListData(&dmTrackFrameList);

        *item = getListPtr(yypvt[-1].list);     /* the DLL's own mistake: without NUMVERTICES the list is 0, and it is read from */
        resetList(&vertexList);
    } } break;
    case 135: { { yyval.i = 0; } } break;   /* no RGBDEFORMATIONTRACK */
    case 148: { {   /* RGBDEFORMATIONTRACK text */
        void* definition;
        void* track;

        definition = t3dGetPointerFromDictionary(world, yypvt[0].s);
        if (definition == NULL) {
            _t3dParseError(parser, "no track definition for %s", yypvt[0].s);
            YYABORT;
        }
        track = s3dCreateDMRGBTrack(world, definition, -1, 1.0f);   /* as in rule 152 */
        if (track == NULL) {
            _t3dParseError(parser, "unable to instantiate track from %s", yypvt[0].s);
            YYABORT;
        }
        t3dFreeMemory(yypvt[0].s);
        yyval.p = track;
    } } break;
    /* rule 591: RGBDEFORMATIONTRACKDEF TAG text NUMVERTICES n NUMFRAMES {} [CURRENTFRAME] [SLEEP] [RGBDEFORMATIONFRAME...] {}
       ENDRGBDEFORMATIONTRACKDEF */
    case 147: { {   /* in rule 591, after NUMFRAMES */
        if (newListNorm(&rgbTrackFrameList, sizeof(void*), yypvt[0].i)) {
            _t3dParseError(parser, "out of memory");
            YYABORT;
        }
        rgbTrackHasAlpha = 0;
    } } break;
    case 146: { {   /* in rule 591, after [RGBDEFORMATIONFRAME...] */
        DMRGBTrackDefinition* definition;
        int i;

        if (getListLength(&rgbTrackFrameList) && yypvt[-4].i != getListLength(&rgbTrackFrameList)) {
            _t3dParseError(parser, "NUMFRAMES does not match actual number");
            YYABORT;
        }
        /* the DLL's own mistake: whether each frame has as many colors as NUMVERTICES says is not tested, as in rule 150 */
        definition = s3dDefineDMRGBTrack(world, yypvt[-7].s, yypvt[-5].u, yypvt[-4].u, yypvt[-2].i, yypvt[-1].u,
                                         !getListLength(&rgbTrackFrameList) ? NULL : (void**)getListPtr(&rgbTrackFrameList));
        if (definition == NULL) {
            _t3dParseError(parser, "unable to define RGB deformation track %s", yypvt[-7].s);
            YYABORT;
        }
        if (rgbTrackHasAlpha == 1)
            definition->flags |= 0x800000;      /* the colors have an alpha */
        for (i = 0; i < getListLength(&rgbTrackFrameList); i++)
            t3dFreeMemory(*(void**)getListData(&rgbTrackFrameList, i));
        deleteList(&rgbTrackFrameList);
        t3dFreeMemory(yypvt[-7].s);
    } } break;
    case 145: { {   /* RGBDEFORMATIONFRAME [NUMRGBS|NUMRGBAS] ENDRGBDEFORMATIONFRAME */
        void** item = (void**)nextListData(&rgbTrackFrameList);

        *item = getListPtr(yypvt[-1].list);     /* the DLL's own mistake: without colors the list is 0, as in rule 149 */
        if (rgbHasAlpha)
            rgbTrackHasAlpha = 1;
        resetList(&rgbList);
    } } break;
    case 136: { { yyval.i = 0; } } break;   /* no TAG */
    case 144: { { yyval.i = yypvt[0].i; } } break;   /* TAG text */
    case 137: { { yyval.i = 0; } } break;   /* no USERDATA */
    case 143: { { yyval.i = yypvt[0].i; } } break;   /* USERDATA */
    case 142: { { yyval.i = yypvt[0].i; } } break;   /* text: a name */
    case 141: { { yyval.i = yypvt[0].i; } } break;   /* text: a string */
    case 140: { { } } break;   /* the number that may follow where a rule says [n]; it is not used */
    case 139: { { yyval.i = yypvt[0].i; } } break;   /* n */
    case 138: { { yyval.i = yypvt[0].i; } } break;   /* x */
    case 0:
        YYACCEPT;
    case 1:
        goto yyError;
    }

    yyp = &yygo[yypgo[yyi]];
    yyq = yyp++;
    yyi = *yyps;
    while (yyi < *yyp++)
        ;
    yystate = yyneg(yyi == *--yyp ? YYQYYP : *yyq);
    goto yyStack;

yyError:
    switch (yyerrflag) {
    case 0:
        yynerrs++;
        yyi = yychar;
        yyerror("Syntax error");
        if (yyi != yychar) {
            yyerrflag++;
            goto yyEncore;
        }
    case 1:
    case 2:
        yyerrflag = 3;
        for (; yyps > yys; yyps--, yypv--) {
            if (*yyps >= sizeof(yypact) / sizeof(yypact[0]))
                continue;
            yyp = &yyact[yypact[*yyps]];
            yyq = yyp;
            do {
                if (YYERRCODE == *yyp) {
                    yyp++;
                    yystate = yyneg(YYQYYP);
                    goto yyStack;
                }
            } while (*yyp++ > 0x100);           /* yacc's usual number for the error token; a state's tokens go from the largest down */
        }
        YYABORT;
    case 3:
        if (yychar == 0)
            YYABORT;
        yychar = -1;
        goto yyEncore;
    }
    YYABORT;

yyReturn:
    yylval = save_yylval;
    yyval = save_yyval;
    t3dFreeMemory(yys);
    t3dFreeMemory(yyv);
    return yyretval;
}
