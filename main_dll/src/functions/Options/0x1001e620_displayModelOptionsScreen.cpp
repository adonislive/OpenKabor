#include <stdio.h>
#include <stdlib.h>
#include "Options.h"
#include "Comms.h"
#include "Text.h"
#include "LocalizedText.h"

// 0x1001e620 -- the options screen for the new models: a checkbox for each race and sex, one for horses and elementals. With more than limit of
// them it warns before it goes on; where limit is 2 it doesn't go on with more than three. Erudites need the humans' model of their sex, the other
// elves and half elves the wood elves': ticking one of them ticks that one too, and unticking that one unticks them. Returns 1 for the next screen, 0
// after Escape. Each change removes the texture cache (texcache.txc). Mistakes of the DLL: when the defaults are taken, the two Vah Shir checkboxes are
// compared with each other's option; the Erudites' checkboxes are never destroyed; the Enter key goes on without looking at limit
int __cdecl displayModelOptionsScreen(int limit)
{
    bool done;
    int result;
    int memory;
    int font;
    int total;
    int i;
    UISurface *image;
    UIButton *nextButton;
    UIButton *defaultsButton;
    UITextBox *box;
    UICheckbox *humanMale;
    UICheckbox *humanFemale;
    UICheckbox *barbarianMale;
    UICheckbox *barbarianFemale;
    UICheckbox *eruditeMale;
    UICheckbox *eruditeFemale;
    UICheckbox *woodElfMale;
    UICheckbox *woodElfFemale;
    UICheckbox *highElfMale;
    UICheckbox *highElfFemale;
    UICheckbox *darkElfMale;
    UICheckbox *darkElfFemale;
    UICheckbox *halfElfMale;
    UICheckbox *halfElfFemale;
    UICheckbox *dwarfMale;
    UICheckbox *dwarfFemale;
    UICheckbox *trollMale;
    UICheckbox *trollFemale;
    UICheckbox *ogreMale;
    UICheckbox *ogreFemale;
    UICheckbox *halflingMale;
    UICheckbox *halflingFemale;
    UICheckbox *gnomeMale;
    UICheckbox *gnomeFemale;
    UICheckbox *iksarMale;
    UICheckbox *iksarFemale;
    UICheckbox *elementals;
    UICheckbox *vahShirMale;
    UICheckbox *vahShirFemale;
    UIEvent *event;

    done = false;
    result = 0;
    memory = getSystemMemoryInMegabytes();
    dialog_push();
    surface_darken(screenSurface);   // 0x1005e1b0
    image = surface_load_cached(L"news.bmp", 0x10);
    surface_blit(screenSurface, 0, 0, image, 0, 0, 640, 480, 0);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txLuclinOptions.bmp"), 0, 0);   // 0x1005e1b0
    nextButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    defaultsButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 100, 34, eqText.strings[SISATEXT_NEXTBUTTON], 25, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 100, 34, eqText.strings[SISATEXT_DEFAULTBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(nextButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_NEXTBUTTON], font, 0);   // 0x1007ff60
    button_text(defaultsButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_DEFAULTBUTTON], font, 0);   // 0x1007ff60
    box = textbox_create(screenSurface, 0x3c, 0x4c, 0x208, 0x64, 5, TEXTCOLOR_BLACK, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_OPTIONS_INTRO], memory, limit);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(box, sisaScratchBuffer);   // 0x101eb590
    text_draw(screenSurface, 0x6e, 0xb0, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_SEX_MALE], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0xb6, 0xb0, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_SEX_FEMALE], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0x168, 0xb0, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_SEX_MALE], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    text_draw(screenSurface, 0x1b0, 0xb0, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_SEX_FEMALE], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    humanMale = checkbox_create(screenSurface, 0x6e, 0xc8, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_HUMAN_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    humanFemale = checkbox_create(screenSurface, 0xb6, 0xc8, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_HUMAN_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_HUMAN], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    barbarianMale = checkbox_create(screenSurface, 0x6e, 0xe0, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_BARBARIAN_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    barbarianFemale = checkbox_create(screenSurface, 0xb6, 0xe0, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_BARBARIAN_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_BARBARIAN], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    eruditeMale = checkbox_create(screenSurface, 0x6e, 0xf8, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_ERUDITE_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    eruditeFemale = checkbox_create(screenSurface, 0xb6, 0xf8, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_ERUDITE_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_ERUDITE], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    woodElfMale = checkbox_create(screenSurface, 0x6e, 0x110, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_WOOD_ELF_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    woodElfFemale = checkbox_create(screenSurface, 0xb6, 0x110, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_WOOD_ELF_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[WOOD_ELF], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    highElfMale = checkbox_create(screenSurface, 0x6e, 0x128, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_HIGH_ELF_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    highElfFemale = checkbox_create(screenSurface, 0xb6, 0x128, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_HIGH_ELF_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[HIGH_ELF], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    darkElfMale = checkbox_create(screenSurface, 0x6e, 0x140, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_DARK_ELF_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    darkElfFemale = checkbox_create(screenSurface, 0xb6, 0x140, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_DARK_ELF_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[DARK_ELF], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    halfElfMale = checkbox_create(screenSurface, 0x6e, 0x158, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_HALF_ELF_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    halfElfFemale = checkbox_create(screenSurface, 0xb6, 0x158, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_HALF_ELF_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[HALF_ELF], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    dwarfMale = checkbox_create(screenSurface, 0x168, 0xc8, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_DWARF_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    dwarfFemale = checkbox_create(screenSurface, 0x1b0, 0xc8, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_DWARF_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_DWARF], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    trollMale = checkbox_create(screenSurface, 0x168, 0xe0, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_TROLL_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    trollFemale = checkbox_create(screenSurface, 0x1b0, 0xe0, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_TROLL_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_TROLL], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    ogreMale = checkbox_create(screenSurface, 0x168, 0xf8, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_OGRE_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    ogreFemale = checkbox_create(screenSurface, 0x1b0, 0xf8, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_OGRE_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_OGRE], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    halflingMale = checkbox_create(screenSurface, 0x168, 0x110, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_HALFLING_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    halflingFemale = checkbox_create(screenSurface, 0x1b0, 0x110, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_HALFLING_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_HALFLING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    gnomeMale = checkbox_create(screenSurface, 0x168, 0x128, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_GNOME_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    gnomeFemale = checkbox_create(screenSurface, 0x1b0, 0x128, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_GNOME_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_GNOME], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    iksarMale = checkbox_create(screenSurface, 0x168, 0x140, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_IKSAR_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    iksarFemale = checkbox_create(screenSurface, 0x1b0, 0x140, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_IKSAR_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_IKSAR], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    vahShirMale = checkbox_create(screenSurface, 0x168, 0x158, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_VAH_SHIR_MALE], TEXTCOLOR_DARK_BROWN, eqText.strings[NULL_STRING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    vahShirFemale = checkbox_create(screenSurface, 0x1b0, 0x158, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_VAH_SHIR_FEMALE], TEXTCOLOR_DARK_BROWN, eqText.strings[VAH_SHIR], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    elementals = checkbox_create(screenSurface, 0xd7, 0x175, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_ELEMENTALS], TEXTCOLOR_DARK_BROWN, eqText.strings[HORSE_AND_ELEMENTAL], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!done) {
        event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == nextButton) {
                    total = 0;
                    for (i = 0; i < OPTION_MODELS; i++)
                        total += gameOptions[i];   // 0x1006762c
                    if (total > limit) {
                        if (limit == 2 && total > 3) {
                            showConfirmationDialog(screenSurface, eqText.strings[LUCLIN_WAY_TOO_MANY_MODELS],   // 0x1005e1b0, 0x1007ff60
                                                   eqText.strings[SISATEXT_OKBUTTON],   // 0x1007ff60
                                0);
                        } else if (showConfirmationDialog(screenSurface, eqText.strings[LUCLIN_TOO_MANY_MODELS],   // 0x1005e1b0, 0x1007ff60
                                eqText.strings[SISATEXT_YESBUTTON], eqText.strings[SISATEXT_NOBUTTON])) {   // 0x1007ff60
                            done = true;
                            result = 1;
                        }
                    } else {
                        done = true;
                        result = 1;
                    }
                } else if (event->element == defaultsButton) {
                    loadDefaultOptions(memory, gameOptions);   // 0x1006762c
                    if (gameOptions[OPTION_HUMAN_MALE] != humanMale->checked   // 0x1006762c
                        || gameOptions[OPTION_HUMAN_FEMALE] != humanFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_BARBARIAN_MALE] != barbarianMale->checked   // 0x1006762c
                        || gameOptions[OPTION_BARBARIAN_FEMALE] != barbarianFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_ERUDITE_MALE] != eruditeMale->checked   // 0x1006762c
                        || gameOptions[OPTION_ERUDITE_FEMALE] != eruditeFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_WOOD_ELF_MALE] != woodElfMale->checked   // 0x1006762c
                        || gameOptions[OPTION_WOOD_ELF_FEMALE] != woodElfFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_HIGH_ELF_MALE] != highElfMale->checked   // 0x1006762c
                        || gameOptions[OPTION_HIGH_ELF_FEMALE] != highElfFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_DARK_ELF_MALE] != darkElfMale->checked   // 0x1006762c
                        || gameOptions[OPTION_DARK_ELF_FEMALE] != darkElfFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_HALF_ELF_MALE] != halfElfMale->checked   // 0x1006762c
                        || gameOptions[OPTION_HALF_ELF_FEMALE] != halfElfFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_DWARF_MALE] != dwarfMale->checked   // 0x1006762c
                        || gameOptions[OPTION_DWARF_FEMALE] != dwarfFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_TROLL_MALE] != trollMale->checked   // 0x1006762c
                        || gameOptions[OPTION_TROLL_FEMALE] != trollFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_OGRE_MALE] != ogreMale->checked   // 0x1006762c
                        || gameOptions[OPTION_OGRE_FEMALE] != ogreFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_HALFLING_MALE] != halflingMale->checked   // 0x1006762c
                        || gameOptions[OPTION_HALFLING_FEMALE] != halflingFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_GNOME_MALE] != gnomeMale->checked   // 0x1006762c
                        || gameOptions[OPTION_GNOME_FEMALE] != gnomeFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_IKSAR_MALE] != iksarMale->checked   // 0x1006762c
                        || gameOptions[OPTION_IKSAR_FEMALE] != iksarFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_ELEMENTALS] != elementals->checked   // 0x1006762c
                        || gameOptions[OPTION_VAH_SHIR_MALE] != vahShirFemale->checked   // 0x1006762c
                        || gameOptions[OPTION_VAH_SHIR_FEMALE] != vahShirMale->checked)   // 0x1006762c
                        remove("texcache.txc");
                    humanMale->checked = gameOptions[OPTION_HUMAN_MALE];   // 0x1006762c
                    element_draw(humanMale);
                    humanFemale->checked = gameOptions[OPTION_HUMAN_FEMALE];   // 0x1006762c
                    element_draw(humanFemale);
                    barbarianMale->checked = gameOptions[OPTION_BARBARIAN_MALE];   // 0x1006762c
                    element_draw(barbarianMale);
                    barbarianFemale->checked = gameOptions[OPTION_BARBARIAN_FEMALE];   // 0x1006762c
                    element_draw(barbarianFemale);
                    eruditeMale->checked = gameOptions[OPTION_ERUDITE_MALE];   // 0x1006762c
                    element_draw(eruditeMale);
                    eruditeFemale->checked = gameOptions[OPTION_ERUDITE_FEMALE];   // 0x1006762c
                    element_draw(eruditeFemale);
                    woodElfMale->checked = gameOptions[OPTION_WOOD_ELF_MALE];   // 0x1006762c
                    element_draw(woodElfMale);
                    woodElfFemale->checked = gameOptions[OPTION_WOOD_ELF_FEMALE];   // 0x1006762c
                    element_draw(woodElfFemale);
                    highElfMale->checked = gameOptions[OPTION_HIGH_ELF_MALE];   // 0x1006762c
                    element_draw(highElfMale);
                    highElfFemale->checked = gameOptions[OPTION_HIGH_ELF_FEMALE];   // 0x1006762c
                    element_draw(highElfFemale);
                    darkElfMale->checked = gameOptions[OPTION_DARK_ELF_MALE];   // 0x1006762c
                    element_draw(darkElfMale);
                    darkElfFemale->checked = gameOptions[OPTION_DARK_ELF_FEMALE];   // 0x1006762c
                    element_draw(darkElfFemale);
                    halfElfMale->checked = gameOptions[OPTION_HALF_ELF_MALE];   // 0x1006762c
                    element_draw(halfElfMale);
                    halfElfFemale->checked = gameOptions[OPTION_HALF_ELF_FEMALE];   // 0x1006762c
                    element_draw(halfElfFemale);
                    dwarfMale->checked = gameOptions[OPTION_DWARF_MALE];   // 0x1006762c
                    element_draw(dwarfMale);
                    dwarfFemale->checked = gameOptions[OPTION_DWARF_FEMALE];   // 0x1006762c
                    element_draw(dwarfFemale);
                    trollMale->checked = gameOptions[OPTION_TROLL_MALE];   // 0x1006762c
                    element_draw(trollMale);
                    trollFemale->checked = gameOptions[OPTION_TROLL_FEMALE];   // 0x1006762c
                    element_draw(trollFemale);
                    ogreMale->checked = gameOptions[OPTION_OGRE_MALE];   // 0x1006762c
                    element_draw(ogreMale);
                    ogreFemale->checked = gameOptions[OPTION_OGRE_FEMALE];   // 0x1006762c
                    element_draw(ogreFemale);
                    halflingMale->checked = gameOptions[OPTION_HALFLING_MALE];   // 0x1006762c
                    element_draw(halflingMale);
                    halflingFemale->checked = gameOptions[OPTION_HALFLING_FEMALE];   // 0x1006762c
                    element_draw(halflingFemale);
                    gnomeMale->checked = gameOptions[OPTION_GNOME_MALE];   // 0x1006762c
                    element_draw(gnomeMale);
                    gnomeFemale->checked = gameOptions[OPTION_GNOME_FEMALE];   // 0x1006762c
                    element_draw(gnomeFemale);
                    iksarMale->checked = gameOptions[OPTION_IKSAR_MALE];   // 0x1006762c
                    element_draw(iksarMale);
                    iksarFemale->checked = gameOptions[OPTION_IKSAR_FEMALE];   // 0x1006762c
                    element_draw(iksarFemale);
                    elementals->checked = gameOptions[OPTION_ELEMENTALS];   // 0x1006762c
                    element_draw(elementals);
                    vahShirMale->checked = gameOptions[OPTION_VAH_SHIR_MALE];   // 0x1006762c
                    element_draw(vahShirMale);
                    vahShirFemale->checked = gameOptions[OPTION_VAH_SHIR_FEMALE];   // 0x1006762c
                    element_draw(vahShirFemale);
                }
                break;
            case UIEVENT_PRESS:
                if (event->element == humanMale) {
                    if (!humanMale->checked) {
                        eruditeMale->checked = 0;
                        element_draw(eruditeMale);
                        event_post(UIEVENT_PRESS, eruditeMale, 0, 0);
                    }
                    gameOptions[OPTION_HUMAN_MALE] = humanMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == humanFemale) {
                    if (!humanFemale->checked) {
                        eruditeFemale->checked = 0;
                        element_draw(eruditeFemale);
                        event_post(UIEVENT_PRESS, eruditeFemale, 0, 0);
                    }
                    gameOptions[OPTION_HUMAN_FEMALE] = humanFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == barbarianMale) {
                    gameOptions[OPTION_BARBARIAN_MALE] = barbarianMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == barbarianFemale) {
                    gameOptions[OPTION_BARBARIAN_FEMALE] = barbarianFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == eruditeMale) {
                    if (eruditeMale->checked == 1 && humanMale->checked == 0) {
                        humanMale->checked = 1;
                        element_draw(humanMale);
                        event_post(UIEVENT_PRESS, humanMale, 0, 0);
                    }
                    gameOptions[OPTION_ERUDITE_MALE] = eruditeMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == eruditeFemale) {
                    if (eruditeFemale->checked == 1 && humanFemale->checked == 0) {
                        humanFemale->checked = 1;
                        element_draw(humanFemale);
                        event_post(UIEVENT_PRESS, humanFemale, 0, 0);
                    }
                    gameOptions[OPTION_ERUDITE_FEMALE] = eruditeFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == woodElfMale) {
                    if (!woodElfMale->checked) {
                        highElfMale->checked = 0;
                        darkElfMale->checked = 0;
                        halfElfMale->checked = 0;
                        element_draw(highElfMale);
                        element_draw(darkElfMale);
                        element_draw(halfElfMale);
                        event_post(UIEVENT_PRESS, highElfMale, 0, 0);
                        event_post(UIEVENT_PRESS, darkElfMale, 0, 0);
                        event_post(UIEVENT_PRESS, halfElfMale, 0, 0);
                    }
                    gameOptions[OPTION_WOOD_ELF_MALE] = woodElfMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == woodElfFemale) {
                    if (!woodElfFemale->checked) {
                        highElfFemale->checked = 0;
                        darkElfFemale->checked = 0;
                        halfElfFemale->checked = 0;
                        element_draw(highElfFemale);
                        element_draw(darkElfFemale);
                        element_draw(halfElfFemale);
                        event_post(UIEVENT_PRESS, highElfFemale, 0, 0);
                        event_post(UIEVENT_PRESS, darkElfFemale, 0, 0);
                        event_post(UIEVENT_PRESS, halfElfFemale, 0, 0);
                    }
                    gameOptions[OPTION_WOOD_ELF_FEMALE] = woodElfFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == highElfMale) {
                    if (highElfMale->checked == 1 && woodElfMale->checked == 0) {
                        woodElfMale->checked = 1;
                        element_draw(woodElfMale);
                        event_post(UIEVENT_PRESS, woodElfMale, 0, 0);
                    }
                    gameOptions[OPTION_HIGH_ELF_MALE] = highElfMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == highElfFemale) {
                    if (highElfFemale->checked == 1 && woodElfFemale->checked == 0) {
                        woodElfFemale->checked = 1;
                        element_draw(woodElfFemale);
                        event_post(UIEVENT_PRESS, woodElfFemale, 0, 0);
                    }
                    gameOptions[OPTION_HIGH_ELF_FEMALE] = highElfFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == darkElfMale) {
                    if (darkElfMale->checked == 1 && woodElfMale->checked == 0) {
                        woodElfMale->checked = 1;
                        element_draw(woodElfMale);
                        event_post(UIEVENT_PRESS, woodElfMale, 0, 0);
                    }
                    gameOptions[OPTION_DARK_ELF_MALE] = darkElfMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == darkElfFemale) {
                    if (darkElfFemale->checked == 1 && woodElfFemale->checked == 0) {
                        woodElfFemale->checked = 1;
                        element_draw(woodElfFemale);
                        event_post(UIEVENT_PRESS, woodElfFemale, 0, 0);
                    }
                    gameOptions[OPTION_DARK_ELF_FEMALE] = darkElfFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == halfElfMale) {
                    if (halfElfMale->checked == 1 && woodElfMale->checked == 0) {
                        woodElfMale->checked = 1;
                        element_draw(woodElfMale);
                        event_post(UIEVENT_PRESS, woodElfMale, 0, 0);
                    }
                    gameOptions[OPTION_HALF_ELF_MALE] = halfElfMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == halfElfFemale) {
                    if (halfElfFemale->checked == 1 && woodElfFemale->checked == 0) {
                        woodElfFemale->checked = 1;
                        element_draw(woodElfFemale);
                        event_post(UIEVENT_PRESS, woodElfFemale, 0, 0);
                    }
                    gameOptions[OPTION_HALF_ELF_FEMALE] = halfElfFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == dwarfMale) {
                    gameOptions[OPTION_DWARF_MALE] = dwarfMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == dwarfFemale) {
                    gameOptions[OPTION_DWARF_FEMALE] = dwarfFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == trollMale) {
                    gameOptions[OPTION_TROLL_MALE] = trollMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == trollFemale) {
                    gameOptions[OPTION_TROLL_FEMALE] = trollFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == ogreMale) {
                    gameOptions[OPTION_OGRE_MALE] = ogreMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == ogreFemale) {
                    gameOptions[OPTION_OGRE_FEMALE] = ogreFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == halflingMale) {
                    gameOptions[OPTION_HALFLING_MALE] = halflingMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == halflingFemale) {
                    gameOptions[OPTION_HALFLING_FEMALE] = halflingFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == gnomeMale) {
                    gameOptions[OPTION_GNOME_MALE] = gnomeMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == gnomeFemale) {
                    gameOptions[OPTION_GNOME_FEMALE] = gnomeFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == iksarMale) {
                    gameOptions[OPTION_IKSAR_MALE] = iksarMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == iksarFemale) {
                    gameOptions[OPTION_IKSAR_FEMALE] = iksarFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == elementals) {
                    gameOptions[OPTION_ELEMENTALS] = elementals->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == vahShirMale) {
                    gameOptions[OPTION_VAH_SHIR_MALE] = vahShirMale->checked;   // 0x1006762c
                    remove("texcache.txc");
                } else if (event->element == vahShirFemale) {
                    gameOptions[OPTION_VAH_SHIR_FEMALE] = vahShirFemale->checked;   // 0x1006762c
                    remove("texcache.txc");
                }
                break;
            case UIEVENT_KEY:
                switch (event->key) {
                case UIKEY_ESCAPE:
                    gfx_update();
                    result = 0;
                    done = true;
                    break;
                case UIKEY_ENTER:
                    done = true;
                    result = 1;
                    break;
                }
                break;
            }
            free(event);
        }
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(defaultsButton);
    button_destroy(nextButton);
    checkbox_destroy(humanMale);
    checkbox_destroy(humanFemale);
    checkbox_destroy(barbarianMale);
    checkbox_destroy(barbarianFemale);
    checkbox_destroy(woodElfMale);
    checkbox_destroy(woodElfFemale);
    checkbox_destroy(highElfMale);
    checkbox_destroy(highElfFemale);
    checkbox_destroy(darkElfMale);
    checkbox_destroy(darkElfFemale);
    checkbox_destroy(halfElfMale);
    checkbox_destroy(halfElfFemale);
    checkbox_destroy(dwarfMale);
    checkbox_destroy(dwarfFemale);
    checkbox_destroy(trollMale);
    checkbox_destroy(trollFemale);
    checkbox_destroy(ogreMale);
    checkbox_destroy(ogreFemale);
    checkbox_destroy(halflingMale);
    checkbox_destroy(halflingFemale);
    checkbox_destroy(gnomeMale);
    checkbox_destroy(gnomeFemale);
    checkbox_destroy(iksarMale);
    checkbox_destroy(iksarFemale);
    checkbox_destroy(elementals);
    checkbox_destroy(vahShirMale);
    checkbox_destroy(vahShirFemale);
    textbox_destroy(box);
    surface_release(image);
    dialog_pop();
    return result;
}
