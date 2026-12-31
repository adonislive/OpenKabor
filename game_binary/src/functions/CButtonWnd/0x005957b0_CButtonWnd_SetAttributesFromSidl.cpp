#include "CXWnd.h"
#include "CButtonWnd.h"

// 0x005957b0 CButtonWnd::SetAttributesFromSidl: CXWnd::SetAttributesFromSidl 0x00574f60; for a button parameter (class 0x17), its
// text and its ten button animations by CSidlManager::FindAnimation 0x0059b270
#pragma optimize("t", on)


#include "CXStr.h"
#include "CParamButton.h"   // the parameter's class
#include "CSidlManager.h"





void CButtonWnd::SetAttributesFromSidl(CParamScreenPiece* arg)   // 0x005957b0
{
    CXWnd::SetAttributesFromSidl(arg); // 0x00574f60
    if (((CParamButton*)arg)->ClassIdx != 0x17) return;

    Text = ((CParamButton*)arg)->Text; // 0x00576140

    ButtonTemplate.Normal = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.Normal)); // 0x00809dbc; 0x0059b270
    ButtonTemplate.Pressed = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.Pressed)); // 0x00809dbc; 0x0059b270
    ButtonTemplate.Flyby = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.Flyby)); // 0x00809dbc; 0x0059b270
    ButtonTemplate.PressedFlyby = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.PressedFlyby)); // 0x00809dbc; 0x0059b270
    ButtonTemplate.Disabled = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.Disabled)); // 0x00809dbc; 0x0059b270
    ButtonTemplate.NormalDecal = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.NormalDecal)); // 0x00809dbc; 0x0059b270
    ButtonTemplate.PressedDecal = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.PressedDecal)); // 0x00809dbc; 0x0059b270
    ButtonTemplate.FlybyDecal = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.FlybyDecal)); // 0x00809dbc; 0x0059b270
    ButtonTemplate.PressedFlybyDecal = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.PressedFlybyDecal)); // 0x00809dbc; 0x0059b270
    ButtonTemplate.DisabledDecal = (CTextureAnimation*)(g_pSidlManager->FindAnimation(((CParamButton*)arg)->ButtonDrawTemplate.DisabledDecal)); // 0x00809dbc; 0x0059b270
}
#pragma optimize("", on)
