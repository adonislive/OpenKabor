// Expansion.h -- the vote screen and the screens for the keys of the expansions (0x10028d50..0x1002b48d). The names are ours.
#ifndef EXPANSION_H
#define EXPANSION_H

#include <stdlib.h>
#include "ServerList.h"
#include "Text.h"
#include "Image.h"
#include "Registration.h"

#include "LocalizedText.h"
extern UIInputField *expansionKeyField;  // 0x101e8908: the key of an expansion is typed here

bool __cdecl displayVoteScreen();
int __cdecl createTwoExpansionButtons(UIButton **topButton, UIButton **bottomButton, const wchar_t *topImage, const wchar_t *topUpImage,
    const wchar_t *bottomImage, const wchar_t *bottomUpImage);
int __cdecl createThreeExpansionButtons(UIButton **topButton, UIButton **leftButton, UIButton **rightButton, const wchar_t *topImage, const wchar_t *topUpImage,
    const wchar_t *leftImage, const wchar_t *leftUpImage, const wchar_t *rightImage, const wchar_t *rightUpImage);
int __cdecl createFourExpansionButtons(UIButton **topLeftButton, UIButton **topRightButton, UIButton **bottomLeftButton, UIButton **bottomRightButton,
    const wchar_t *topLeftImage, const wchar_t *topLeftUpImage, const wchar_t *topRightImage, const wchar_t *topRightUpImage,
    const wchar_t *bottomLeftImage, const wchar_t *bottomLeftUpImage, const wchar_t *bottomRightImage, const wchar_t *bottomRightUpImage);
short __cdecl createExpansionUpgradeButtons(UIButton **kunark, UIButton **velious, UIButton **luclin, UIButton **trilogy,
    UIButton **unused1, UIButton **unused2, int count);
short __cdecl displayExpansionChoiceScreen();
short __cdecl displayKunarkUpgradeScreen();
short __cdecl displayVeliousUpgradeScreen();
short __cdecl displayLuclinUpgradeScreen();
short __cdecl displayTrilogyUpgradeScreen();
short __cdecl displayExpansionKeyScreen();
void __cdecl showWaitScreen(const wchar_t *text);

// outside this module
void __cdecl createFormInputField(int x, int y, const wchar_t *label, UIInputField **field, int size, const wchar_t *text);

#endif
