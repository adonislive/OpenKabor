// COMPILE_FLAGS: /O2
/* The visibility module's data. The section name gives each zero-filled one its address; data_names.csv has the first of the others.
   The names are the Mac client's. */
#include "DPVS.h"

extern "C" int g_bUseTnL = 1;                               /* 0x100f9238: 1: the device turns the points into the picture (UseTnL of eqclient.ini) */
int g_bUseUmbra = 1;                                        /* 0x100f923c: 1: the visibility library is in use (UseUmbra of eqclient.ini) */
extern "C" int s_bResetData = 1;                            /* 0x100f9240: not 0: the last world's entries are still there */
float fLastYon = -1.0f;                                     /* 0x100f9244: the far plane that t3dDPVSCameraSetup 0x1007e970 gave the library last */
float fLastViewAngle = -999.0f;                             /* 0x100f9248: and half the angle of view */

extern "C" {

#pragma bss_seg(".datz$10646838")
DPVSEntry s_aDPVSObjects[30000];                            /* 0x10646838: the actors' entries */
#pragma bss_seg(".datz$10873278")
SavedActor s_aSavedDMActors[5000];                          /* 0x10873278: the visible actors with a DM sprite */
#pragma bss_seg(".datz$10886af8")
DPVSEntry s_aDPVSObjectsR[20000];                           /* 0x10886af8: the regions' entries */
#pragma bss_seg(".datz$109f9c78")
SavedActor s_aSavedActors[15000];                           /* 0x109f9c78: the other visible actors */
#pragma bss_seg(".datz$10a345f8")
DPVSEntry* s_aSavedRegions[20000];                          /* 0x10a345f8: the visible regions */
#pragma bss_seg(".datz$10a47e78")
int s_iNumDPVSObjects;                                      /* 0x10a47e78: how many of the actors' entries are used */
#pragma bss_seg(".datz$10a47e7c")
int s_iNumDPVSObjectsR;                                     /* 0x10a47e7c: how many of the regions' entries are used */
#pragma bss_seg(".datz$10a47e80")
int s_iNumDPVSObjectsVisible;                               /* 0x10a47e80: how many objects were visible */
#pragma bss_seg(".datz$10a47e84")
T3D_WORLD* s_pCurrWorld;                                    /* 0x10a47e84: the world being drawn */
#pragma bss_seg(".datz$10a47e88")
struct _T3D_tagRENDERCONTEXT* s_pCurrRenderContext;         /* 0x10a47e88: its render context */
#pragma bss_seg(".datz$10a47e8c")
struct T3D_tagCAMERA* s_pCurrCamera;                        /* 0x10a47e8c: the camera it is drawn from */
#pragma bss_seg(".datz$10a47e90")
int s_iNumSavedRegions;                                     /* 0x10a47e90: how many in s_aSavedRegions */
#pragma bss_seg(".datz$10a47e94")
int s_iNumSavedActors;                                      /* 0x10a47e94: how many in s_aSavedActors */
#pragma bss_seg(".datz$10a47e98")
int s_iNumSavedDMActors;                                    /* 0x10a47e98: how many in s_aSavedDMActors */
}
#pragma bss_seg(".datz$10a47e9c")
int nLastRenderWidth;                                       /* 0x10a47e9c: the size of the screen the library was given last, in pixels */
#pragma bss_seg(".datz$10a47ea0")
int nLastRenderHeight;                                      /* 0x10a47ea0 */
#pragma bss_seg()

/* unused: nothing in the DLL reads or writes the variables below; each fills the room between its neighbours */
#pragma bss_seg(".datz$10a47ea4")
int g_0x10a47ea4;                                           /* 0x10a47ea4 */
#pragma bss_seg()
