/* DPVS.h -- handing the zone and the actors to the DPVS visibility library (dpvs.dll), and drawing what it finds visible. The folder's
   name is ours, from the DLL's own messages ("DPVS Reg:%d Act:%d Vis:%d"). The library's classes, functions and their arguments are as in
   the mangled names this DLL imports from dpvs.dll; the records' names are ours. */
#ifndef DPVS_H
#define DPVS_H

#include <windows.h>
#include "d3dx8.h"

extern "C" {
#include "World.h"
#include "Zoneapi.h"
#include "Dmsprite.h"
#include "Materapi.h"
#include "Ssprite.h"
#include "s3dcoll.h"
}

namespace DPVS {
class Vector2 { public: float v[2]; };
class Vector3 { public: float v[3]; };
class Vector4 { public: float v[4]; };
class Vector3i { public: int v[3]; };
class Matrix4x4 { public: float m[4][4]; };

class ReferenceCount {
public:
    void autoRelease();
    void setUserPointer(void* pointer);
    void* getUserPointer() const;
    bool release() const;
};

class Model : public ReferenceCount {
};

class MeshModel : public Model {
public:
    static MeshModel* create(const Vector3* points, const Vector3i* faces, int pointCount, int faceCount, bool);     /* the last is always true */
};

class SphereModel : public Model {
public:
    static SphereModel* create(const Vector3& center, float radius);
};

class Cell : public ReferenceCount {
public:
    static Cell* create();
};

class Object : public ReferenceCount {
public:
    static Object* create(Model* testModel);
    void setCell(Cell* cell);
    void setObjectToCellMatrix(const Matrix4x4& matrix);
    void setWriteModel(Model* model);
};

class LibraryDefs {
public:
    enum MatrixFormat { MATRIXFORMAT_0 };       /* the DLL only hands over 0; no name of a value is in it */
    class Services;
    enum LineType { LINETYPE_0 };               /* what getLine2D and getLine3D give back; nothing here reads it, no name of a value is in the DLL */
};

class Library {
public:
    static void init(LibraryDefs::MatrixFormat format, LibraryDefs::Services* services);
    static void exit();
};

class Commander {
public:
    enum Command { COMMAND_0 };         /* the values MyCommander::command takes: 0, 0x30, 0x61, 0x62; their names are not in the DLL */
    class Instance {
    public:
        Object* getObject() const;
    };

    virtual ~Commander();
    virtual void command(Command command) = 0;

protected:
    Commander();
    const Instance* getInstance() const;
    LibraryDefs::LineType getLine2D(Vector2& a, Vector2& b, Vector4& color) const;
    LibraryDefs::LineType getLine3D(Vector3& a, Vector3& b, Vector4& color) const;

private:
    void* field_04;                     /* 0x04 the library's own; new MyCommander (0x1007e440) asks for 8 bytes */
};

struct Frustum {                        /* the names of its members are ours */
    float left, right, top, bottom;     /* 0x00 where the view's sides are at a distance of 1, as t3dDPVSCameraSetup 0x1007e970 fills them */
    float zNear, zFar;                  /* 0x10 the camera's hither and yon */
    int type;                           /* 0x18 nothing in the DLL sets it but the library's own constructor */

    Frustum();
};

class Camera : public ReferenceCount {
public:
    static Camera* create();
    void setFrustum(const Frustum& frustum);
    void setCell(Cell* cell);
    void setCameraToCellMatrix(const Matrix4x4& matrix);
    void setParameters(int width, int height, unsigned int, float, float);      /* t3dDPVSCameraSetup 0x1007e970 has what it hands over */
    void setObjectMinimumCoverage(float, float, float);
    void resolveVisibility(Commander* commander, int, float) const;      /* the last two are always 1 and 0.0f */
};
}

/* what the library calls while it works out what is visible; the name is as in the Mac symbols */
class MyCommander : public DPVS::Commander {
public:
    virtual ~MyCommander() {}           /* 0x1007daf0 */
    virtual void command(DPVS::Commander::Command command);     /* 0x1007db00 */
};

typedef struct DPVSMaterial {               /* how a face group of a region's mesh is drawn; 8 */
    int kind;                               /* 0x00 1: its render method has 0x80 (with holes), 2: it has 0x1000000 (see-through), else 0 */
    void* bitmap;                           /* 0x04 the frame its simple sprite shows */
} DPVSMaterial;

typedef struct DPVSEntry {                  /* what the library's object is handed as its user pointer; 0x4c */
    DPVS::Object* object;                   /* 0x00 */
    DPVS::MeshModel* testModel;             /* 0x04 all the faces: what is tested */
    DPVS::MeshModel* writeModel;            /* 0x08 the solid faces: what hides others */
    DPVS::SphereModel* sphereModel;         /* 0x0C instead of the two meshes: only this sphere is tested, and it hides nothing */
    void* owner;                            /* 0x10 the region, or the actor */
    int ownerType;                          /* 0x14 1: a region, 2: an actor, -1: none */
    T3D_LOCATION location;                  /* 0x18 where the actor was, and how it was turned, when the library was last told; -1.0f until then.
                                               Its regionNumber is only ever set to 0, and nothing reads it */
    float scaleFactor;                      /* 0x34 the actor's size when the library was last told; -1.0f until then */
    int index;                              /* 0x38 its own number in the list */
    int visible;                            /* 0x3C an actor's: 1 once it has been drawn (_t3dRenderArrays 0x1007dea0) */
    ID3DXMesh* mesh;                        /* 0x40 always 0: the code that fills one is switched off (t3dDPVSAddRegion
                                               0x1007edf0), so what reads it never has one to draw */
    int numMaterials;                       /* 0x44 */
    DPVSMaterial* materials;                /* 0x48 */
} DPVSEntry;

struct SavedActor {                         /* an actor that is to be drawn; 0x10. Our name, after the Mac's s_aSavedActors */
    DPVSEntry* entry;                       /* 0x00 */
    int level;                              /* 0x04 its level of detail */
    void* sprite;                           /* 0x08 its sprite for that level, of any type */
    unsigned int number;                    /* 0x0C the actor's number, for the functions that draw it */
};

struct MeshSubset {                         /* a group of a region's mesh's faces that waits to be drawn (0x100802d0, _RenderD3DXMeshes 0x10080370);
                                               0x10. Our name, after the Mac's s_pOpaqueMeshSubsetList */
    MeshSubset* next;                       /* 0x00 */
    ID3DXMesh* mesh;                        /* 0x04 */
    void* bitmap;                           /* 0x08 */
    int number;                             /* 0x0C the group's number in the mesh; -1 in the head of a list */
};

/* the names of these variables are the Mac client's */
extern "C" {
extern int g_bUseUmbra;                                     /* 0x100f923c */
extern int s_bResetData;                                    /* 0x100f9240 not 0: the last world's entries are still there */
extern DPVSEntry s_aDPVSObjects[30000];                     /* 0x10646838 the actors' entries */
extern DPVSEntry s_aDPVSObjectsR[20000];                    /* 0x10886af8 the regions' entries */
extern int s_iNumDPVSObjects;                               /* 0x10a47e78 how many of the actors' entries are used */
extern int s_iNumDPVSObjectsR;                              /* 0x10a47e7c how many of the regions' entries are used */
extern int s_iNumDPVSObjectsVisible;                        /* 0x10a47e80 how many objects were visible (t3dGetNumDPVSObjectsVisible 0x1007dac0) */
extern T3D_WORLD* s_pCurrWorld;                             /* 0x10a47e84 the world being drawn (0x1007eaf0 sets these three) */
extern struct _T3D_tagRENDERCONTEXT* s_pCurrRenderContext;  /* 0x10a47e88 */
extern struct T3D_tagCAMERA* s_pCurrCamera;                 /* 0x10a47e8c */
extern SavedActor s_aSavedDMActors[5000];                   /* 0x10873278 the visible actors with a DM sprite, until _t3dRenderArrays draws them */
extern SavedActor s_aSavedActors[15000];                    /* 0x109f9c78 the other visible actors */
extern DPVSEntry* s_aSavedRegions[20000];                   /* 0x10a345f8 the visible regions */
extern int s_iNumSavedRegions;                              /* 0x10a47e90 */
extern int s_iNumSavedActors;                               /* 0x10a47e94 */
extern int s_iNumSavedDMActors;                             /* 0x10a47e98 */
extern unsigned int* g_pRenderMethodAssignment;             /* 0x103cc848 */
/* the heads of the lists of face groups that wait to be drawn */
extern MeshSubset s_pOpaqueMeshSubsetList;                  /* 0x100f9268 the solid ones */
extern MeshSubset s_pChromaMeshSubsetList;                  /* 0x100f9278 those with holes */
extern MeshSubset s_pAlphaMeshSubsetList;                   /* 0x100f9288 the see-through ones */

void __cdecl t3dDPVSReset(T3D_WORLD* world);                                                                            /* 0x1007e750 */
int __cdecl t3dDPVSAddSprite(T3D_WORLD* world, void* sprite, int index, float radius);                                  /* 0x1007f770 */
void __cdecl t3dDPVSCameraSetup(T3D_WORLD* world, struct _T3D_tagRENDERCONTEXT* context, struct T3D_tagCAMERA* camera); /* 0x1007e970 */
void __cdecl t3dDPVSUpdateActor(T3D_ACTORINSTANCE* actor);                                                              /* 0x1007fe40 */
void __cdecl _DeferD3DXMesh(DPVSEntry* entry);                                                                          /* 0x100802d0 */
unsigned int __cdecl _t3dGetSpriteIndexForActor(T3D_WORLD* world, T3D_ACTORINSTANCE* actor, float* from);               /* 0x1005eaa0, in Render */
}

#endif
