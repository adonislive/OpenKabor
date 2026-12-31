#include "CXWnd.h"
#include "CGaugeWnd.h"
// 0x005c2c10 CGaugeWnd::SetAttributesFromSidl (Mac, MMOBUGS EQClasses.h:1965): the CXWnd part (CXWnd::SetAttributesFromSidl
// 0x00574f60); for a CParamGauge (ClassIdx 0x18) copies its Text and looks up its six gauge textures
// (CSidlManager::FindAnimation 0x0059b270)
#pragma optimize("t", on)


#include "CXStr.h"
#include "CParamGauge.h"   // the parameter's class
#include "CSidlManager.h"





void CGaugeWnd::SetAttributesFromSidl(CParamScreenPiece* arg)   // 0x005c2c10
{
    CXWnd::SetAttributesFromSidl(arg); // 0x00574f60
    CParamGauge* gauge = (CParamGauge*)arg;
    if (gauge->ClassIdx != 0x18) return;

    Text = gauge->Text; // 0x00576140

    GaugeTemplate.Background = g_pSidlManager->FindAnimation(gauge->GaugeDrawTemplate.Background); // 0x00809dbc; 0x0059b270
    GaugeTemplate.Fill = g_pSidlManager->FindAnimation(gauge->GaugeDrawTemplate.Fill); // 0x00809dbc; 0x0059b270
    GaugeTemplate.Lines = g_pSidlManager->FindAnimation(gauge->GaugeDrawTemplate.Lines); // 0x00809dbc; 0x0059b270
    GaugeTemplate.LinesFill = g_pSidlManager->FindAnimation(gauge->GaugeDrawTemplate.LinesFill); // 0x00809dbc; 0x0059b270
    GaugeTemplate.EndCapLeft = g_pSidlManager->FindAnimation(gauge->GaugeDrawTemplate.EndCapLeft); // 0x00809dbc; 0x0059b270
    GaugeTemplate.EndCapRight = g_pSidlManager->FindAnimation(gauge->GaugeDrawTemplate.EndCapRight); // 0x00809dbc; 0x0059b270
}
#pragma optimize("", on)
