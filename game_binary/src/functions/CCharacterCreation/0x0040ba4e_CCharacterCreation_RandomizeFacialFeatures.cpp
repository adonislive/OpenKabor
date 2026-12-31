#include "CDisplay.h"
#include "CCharacterCreation.h"
#include "EQPlayer.h"
// 0x0040ba4e CCharacterCreation_RandomizeFacialFeatures
#include "EQMisc.h"

#include "EQ_PC.h"


#include "EQPMInfo.h"
void CCharacterCreation::RandomizeFacialFeatures()   // 0x0040ba4e
{
    int r = RandNbr();
    char faceVal = (char)(r % 8);
    ((EQ_PC*)(void*)NewPC)->Face = faceVal;

    int entity = (int)g_pSelf;
    unsigned char maxFace = ((EQPlayer*)entity)->Face;
    unsigned char newFace = (unsigned char)((EQ_PC*)(void*)NewPC)->Face;
    g_pDisplay->SwapFace((EQPlayer*)(entity), newFace, maxFace); // 0x004a0e67

    g_pSelf->SetDefaultFacialFeaturesByFace(-1, 1, 1); // 0x005204ee

    g_pDisplay->UpdateAppearance(g_pSelf); // 0x004a0233

    CDisplay* display = g_pDisplay;
    if (display->BmpWad[5] == 0)
        return;

    EQPlayer* ent = g_pSelf;
    EQPMInfo* actorInfo = (ent)->ActorInfo;
    int faceObj = (int)(actorInfo)->Prototype;
    if (faceObj == 0)
        return;
    if (*((char*)faceObj + 0x3b0) != 1)
        return;

    void* pc = (void*)NewPC;
    ((EQ_PC*)pc)->HairStyle = (char)(ent)->HairStyle;

    ent = g_pSelf;
    pc = (void*)NewPC;
    ((EQ_PC*)pc)->HairColor = (char)(ent)->HairColor;

    ent = g_pSelf;
    pc = (void*)NewPC;
    ((EQ_PC*)pc)->BeardStyle = (char)(ent)->BeardStyle;

    ent = g_pSelf;
    pc = (void*)NewPC;
    ((EQ_PC*)pc)->BeardColor = (char)(ent)->BeardColor;

    ent = g_pSelf;
    pc = (void*)NewPC;
    ((EQ_PC*)pc)->EyeColor1 = (char)(ent)->EyeColor1;

    ent = g_pSelf;
    pc = (void*)NewPC;
    ((EQ_PC*)pc)->EyeColor2 = (char)(ent)->EyeColor2;
}
