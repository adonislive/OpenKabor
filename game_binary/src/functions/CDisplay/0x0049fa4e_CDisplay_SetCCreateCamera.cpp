class EQPlayer;
// 0x0049fa4e CDisplay_SetCCreateCamera
// __stdcall, RET 4, 1 stack param (cameraMode)

#include "CDisplay.h"
#include "EQ_Character.h"   // the constants this file now names
#include "EQPlayer.h"
#include "EQPMInfo.h"
#include "EQMisc.h"   // g_bNewUI
struct Sub17c_c { char pad[0x3b0]; char m_3b0; };            // +0x3b0



extern "C" Cam g_0x00799688[];   // g_Cameras (CDisplay.h)
extern "C" unsigned char g_0x008092d8;


// 0x0049fa4e
void CDisplay::SetCCreateCamera(int cameraMode)
{
    float* dst;
    if (cameraMode != 0) {
        if (cameraMode != 0x64) {
            g_pDisplay->SetViewAngle(0x46); // 0x004acaa6
        }

        EQPlayer* e = g_pSelf;
        if (g_pDisplay->BmpWad[5] != 0
            && ((Sub17c_c*)e->ActorInfo->Prototype) != 0
            && (((Sub17c_c*)e->ActorInfo->Prototype))->m_3b0 == 1)
        {
            ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(e, 0x47, 0, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
            g_Cameras[camera_view].zoom = 1.8f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
            g_Cameras[camera_view].height = 0.0f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
            switch (g_pSelf->Race) {
                case RACE_HUMAN:
                    if (g_pSelf->Gender == GENDER_MALE)
                        g_Cameras[camera_view].zoom = 1.4f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    break;
                case RACE_DWARF:
                    if (g_pSelf->Gender == GENDER_MALE) {
                        g_Cameras[camera_view].height = -0.25f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                        break;
                    }
                    // fall through
                case RACE_DARK_ELF:
                    g_Cameras[camera_view].zoom = 1.6f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    break;
                case RACE_ERUDITE:
                    if (g_pSelf->Gender == GENDER_MALE)
                        g_Cameras[camera_view].zoom = 1.8f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    else
                        g_Cameras[camera_view].zoom = 2.0f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    break;
                case RACE_BARBARIAN:
                    g_Cameras[camera_view].zoom = 2.1f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    break;
                case RACE_HALFLING:
                    if (g_pSelf->Gender == GENDER_FEMALE)
                        g_Cameras[camera_view].zoom = 1.8f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    break;
                case RACE_TROLL:
                    if (g_pSelf->Gender == GENDER_FEMALE) {
                        g_Cameras[camera_view].height = -0.3f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                        g_Cameras[camera_view].zoom = 2.2f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    } else {
                        g_Cameras[camera_view].height = -0.5f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                    }
                    break;
                case RACE_GNOME:
                    g_Cameras[camera_view].height = -0.1f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                    g_Cameras[camera_view].zoom = 1.5f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    break;
                case RACE_HALF_ELF:
                    g_Cameras[camera_view].zoom = 1.7f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    break;
                case RACE_OGRE:
                    if (g_pSelf->Gender == GENDER_MALE)
                        g_Cameras[camera_view].zoom = 3.5f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    else
                        g_Cameras[camera_view].zoom = 3.8f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    break;
                case RACE_IKSAR:
                    if (g_pSelf->Gender == GENDER_FEMALE) {
                        g_Cameras[camera_view].zoom = 2.1f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                        g_Cameras[camera_view].height = 0.0f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                    } else {
                        g_Cameras[camera_view].zoom = 2.35f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                        g_Cameras[camera_view].height = 0.1f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                    }
                    break;
                case RACE_VAH_SHIR:
                    if (g_pSelf->Gender == GENDER_MALE)
                        g_Cameras[camera_view].height = -0.1f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                    g_Cameras[camera_view].zoom = 2.5f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    break;
            }

            if (cameraMode == 2) {
                if (g_pSelf->HasAttachedHair() == 1) { // 0x0052049a
                    unsigned short r = g_pSelf->Race;
                    if ((r == RACE_HUMAN && g_pSelf->Gender == GENDER_MALE) ||
                        (r == RACE_OGRE && g_pSelf->Gender == GENDER_FEMALE)) {
                        float t = g_Cameras[camera_view].zoom;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                        dst = &g_Cameras[camera_view].zoom;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                        *dst = t + 1.2f;   // 0x005e84e8
                    } else {
                        float t = g_Cameras[camera_view].zoom;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                        dst = &g_Cameras[camera_view].zoom;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                        *dst = t + 0.5f;   // 0x005e60ec
                    }
                } else {
                    g_Cameras[camera_view].autoHeading = 0.001f;   // 0x00799694 + camera_view*0x1C; 0x0063be68
                    g_Cameras[camera_view].heading = g_pSelf->Heading;   // 0x0079968C + camera_view*0x1C; 0x0063be68
                }
            }
        } else {
            // m_94 == 0 or actor chain invalid
            {
                unsigned short r = g_pSelf->Race;
                if (r == RACE_VAH_SHIR)
                    ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(g_pSelf, 0x47, 0, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
                else
                    ((g_pDisplay)->*(void (CDisplay::*)(EQPlayer*, int, int, int, float, int))(void (CDisplay::*)(EQPlayer*, int, int, int, float, float))&CDisplay::PlayAnimationTrack)(g_pSelf, 0x20, 1, 0, 1.0f, 1);   // 0x004d933a (overload selected, then re-typed: the caller's EQPlayer* / int last argument kept)
            }
            {
                unsigned short r = g_pSelf->Race;
                if (g_pSelf->Gender != GENDER_MALE) {
                    if (r == RACE_OGRE || r == RACE_TROLL)
                        g_Cameras[camera_view].height = -1.0f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                    else
                        g_Cameras[camera_view].height = -0.5f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                } else {
                    if (r == RACE_OGRE || r == RACE_TROLL)
                        g_Cameras[camera_view].height = -1.0f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                    else if (r == RACE_DWARF || r == RACE_HALFLING || r == RACE_GNOME)
                        g_Cameras[camera_view].height = -0.5f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                    else
                        g_Cameras[camera_view].height = 0.0f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                }
            }
            {
                float v = 1.5f;   // 0x005e4f50
                if (g_pSelf->Gender == GENDER_MALE || g_pSelf->Race == RACE_ERUDITE || g_pSelf->Race == RACE_HIGH_ELF)
                    g_Cameras[camera_view].zoom = v;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                else
                    g_Cameras[camera_view].zoom = 1.3f;   // 0x00799688 + camera_view*0x1C; 0x0063be68

                if (g_pSelf->Race == RACE_DWARF || g_pSelf->Race == RACE_GNOME || g_pSelf->Race == RACE_HALFLING) {
                    if (g_pSelf->Gender == GENDER_MALE)
                        g_Cameras[camera_view].zoom = 2.5f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    else
                        g_Cameras[camera_view].zoom = v;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                }
            }
            {
                unsigned short r = g_pSelf->Race;
                if (r == RACE_OGRE || r == RACE_TROLL) {
                    float defaultZoom = 4.0f;   // 0x005e44d8
                    if (g_pSelf->Gender == GENDER_MALE)
                        g_Cameras[camera_view].zoom = defaultZoom;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    else
                        g_Cameras[camera_view].zoom = 3.0f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    if (g_pSelf->Race == RACE_OGRE && g_pSelf->Gender != GENDER_MALE)
                        g_Cameras[camera_view].zoom = defaultZoom;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                } else if (r == RACE_IKSAR) {
                    g_Cameras[camera_view].zoom = 2.5f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
                    g_Cameras[camera_view].height = 0.5f;   // 0x00799690 + camera_view*0x1C; 0x0063be68
                }
            }
            if (g_pSelf->Race == RACE_VAH_SHIR)
                g_Cameras[camera_view].zoom = 2.4f;   // 0x00799688 + camera_view*0x1C; 0x0063be68
        }
    } else {
        // cameraMode == 0
        g_pDisplay->SetViewAngle(0x5a); // 0x004acaa6
        EQPlayer* e0 = g_pSelf;
        unsigned short r = e0->Race;
        int cv;
        if (r == RACE_OGRE || r == RACE_TROLL || r == RACE_IKSAR) {
            cv = camera_view;   // 0x0063be68
            dst = &g_Cameras[cv].zoom;   // 0x00799688 + cv*0x1C
            g_Cameras[cv].zoom = 7.0f;   // 0x00799688 + cv*0x1C
            g_Cameras[cv].height = -(e0->CameraHeightOffset * 0.33f);   // 0x00799690 + cv*0x1C; 0x005e84e4
        } else {
            cv = camera_view;   // 0x0063be68
            dst = &g_Cameras[cv].zoom;   // 0x00799688 + cv*0x1C
            g_Cameras[cv].zoom = 6.0f;   // 0x00799688 + cv*0x1C
            g_Cameras[cv].height = -(e0->CameraHeightOffset * 0.33f);   // 0x00799690 + cv*0x1C; 0x005e84e4
        }
        if (g_bNewUI != 0) {
            float h = e0->Height;
            *dst = (h + 2.0f) + *dst;   // 0x005e84e0
        }
    }
}










