#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <wchar.h>
#include "LocalizedText.h"
#include "Options.h"
#include "Comms.h"
#include "Text.h"

// The code of this function depends on how many declarations stand in front of it, those of the headers included; about half of all numbers give the
// DLL's bytes. Check it again after any change to a header that it includes: one #include more or less puts it right.

// 0x1001fc80 -- the options screen for graphics and sound, with a help text for the element under the mouse. Returns 1 when the player is done, 0 to go
// back to the models: after BACK, Escape, or No to the question about memory. On Windows XP the screen sizes begin with 800 by 600, so the places in
// their list are one less than the option (firstMode). Mistakes of the DLL: the warning about memory adds up the options as they were before this
// screen; the Enter key leaves without taking over what was changed; the checkbox for social animations, the two rollouts and the list of texture
// qualities are never destroyed
int __cdecl displayGraphicsOptionsScreen()
{
    bool done;
    int result;
    int memory;
    int firstMode;
    int font;
    int count;
    int i;
    int recommended[OPTION_COUNT];
    wchar_t text[0x400];
    wchar_t *token;
    const wchar_t *yes;
    const wchar_t *no;
    UISurface *image;
    UIButton *backButton;
    UIButton *okButton;
    UIButton *defaultsButton;
    UITextBox *introBox;
    UITextBox *helpBox;
    UICheckbox *textureCompression;
    UICheckbox *sound;
    UICheckbox *mipMapping;
    UICheckbox *dynamicLights;
    UICheckbox *socialAnimations;
    UICheckbox *textureCache;
    RegisterEntry *modes;
    RegisterEntry *qualities;
    UIRollout *videoMode;
    UIRollout *textureQuality;
    UIEvent *event;

    done = false;
    result = 0;
    textureCompression = 0;         // the six zeros are never read, but their order here decides the stack slots
    sound = 0;
    mipMapping = 0;
    dynamicLights = 0;
    socialAnimations = 0;
    textureCache = 0;
    memory = getSystemMemoryInMegabytes();
    loadDefaultOptions(memory, recommended);
    dialog_push();
    surface_darken(screenSurface);   // 0x1005e1b0
    firstMode = isWindowsXP() != 0;   // the bytes need the "!= 0"
    image = surface_load_cached(L"news.bmp", 0x10);
    surface_blit(screenSurface, 0, 0, image, 0, 0, 640, 480, 0);   // 0x1005e1b0
    title_text(screenSurface, getLocalizedImageName(L"txLuclinOptions.bmp"), 0, 0);   // 0x1005e1b0
    backButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_INDENT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    okButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_RIGHT, UISTANDARD_MEDIUM);   // 0x1005e1b0
    defaultsButton = button_create_standard(screenSurface, 0, 0, UIPLACE_BOTTOM | UIPLACE_CENTER_X, UISTANDARD_MEDIUM);   // 0x1005e1b0
    font = text_fit_font(screenSurface, 100, 34, eqText.strings[SISATEXT_PREVBUTTON], 25, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 100, 34, eqText.strings[SISATEXT_OKBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    font = text_fit_font(screenSurface, 100, 34, eqText.strings[SISATEXT_DEFAULTBUTTON], font, 0);   // 0x1005e1b0, 0x1007ff60
    button_text(backButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_PREVBUTTON], font, 0);   // 0x1007ff60
    button_text(okButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_OKBUTTON], font, 0);   // 0x1007ff60
    button_text(defaultsButton, TEXTCOLOR_BLACK, eqText.strings[SISATEXT_DEFAULTBUTTON], font, 0);   // 0x1007ff60
    introBox = textbox_create(screenSurface, 0x3c, 0x4c, 0x208, 0x60, 5, TEXTCOLOR_BLACK, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_OPTIONS_INTRO_2], memory);   // 0x101eb590, 0x1007ff60
    textbox_add_lines(introBox, sisaScratchBuffer);   // 0x101eb590
    textureCompression = checkbox_create(screenSurface, 0x8c, 0xf4, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_TEXTURE_COMPRESSION], TEXTCOLOR_DARK_BROWN, eqText.strings[TEXTURE_COMPRESSION], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    sound = checkbox_create(screenSurface, 0x8c, 0x94, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_SOUND], TEXTCOLOR_DARK_BROWN, eqText.strings[SISATEXT_SOUND], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    mipMapping = checkbox_create(screenSurface, 0x15e, 0x94, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_MIP_MAPPING], TEXTCOLOR_DARK_BROWN, eqText.strings[MIP_MAPPING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    dynamicLights = checkbox_create(screenSurface, 0x15e, 0xc4, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_DYNAMIC_LIGHTS], TEXTCOLOR_DARK_BROWN, eqText.strings[DYNAMIC_LIGHTING], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    socialAnimations = checkbox_create(screenSurface, 0x8c, 0xc4, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_SOCIAL_ANIMATIONS], TEXTCOLOR_DARK_BROWN, eqText.strings[SOCIAL_ANIMATIONS], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    memset(text, 0, sizeof(text));
    count = _wtol(eqText.strings[NUM_RESOLUTION]);   // 0x1007ff60
    if (firstMode) {
        wcsncpy(text, eqText.strings[RESOLUTIONS_XP], 0x3ff);   // 0x1007ff60
        count -= firstMode;
    } else {
        wcsncpy(text, eqText.strings[SISATEXT_RESOLUTIONS], 0x3ff);   // 0x1007ff60
    }
    modes = new RegisterEntry(emptyWideText, count);   // 0x1005e12c
    token = wcstok(text, L"~");
    for (i = 0; i < count; i++) {
        modes->addItemToList(token);
        token = wcstok(0, L"~");
    }
    text_draw(screenSurface, 0x8c, 0x118, TEXTCOLOR_DARK_BROWN, eqText.strings[RESOLUTION_TITLE], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    videoMode = rollout_create(screenSurface, 0x32, 0x124, 0, eqText.strings[RESOLUTION_TITLE], modes, false, true);   // 0x1005e1b0, 0x1007ff60
    if (firstMode) {
        if (gameOptions[OPTION_VIDEO_MODE] >= firstMode) {   // 0x1006762c
            videoMode->selected = gameOptions[OPTION_VIDEO_MODE] - firstMode;   // 0x1006762c
        } else {
            videoMode->selected = 0;
            gameOptions[OPTION_VIDEO_MODE] = firstMode;   // 0x1006762c
        }
    } else {
        if (gameOptions[OPTION_VIDEO_MODE] < 0)   // 0x1006762c
            gameOptions[OPTION_VIDEO_MODE] = VIDEOMODE_800_600;   // 0x1006762c
        videoMode->selected = gameOptions[OPTION_VIDEO_MODE];   // 0x1006762c
    }
    element_draw(videoMode);
    count = _wtol(eqText.strings[NUM_TEXTUREQUALITY]);   // 0x1007ff60
    qualities = new RegisterEntry(emptyWideText, count);   // 0x1005e12c
    memset(text, 0, sizeof(text));
    wcsncpy(text, eqText.strings[SISATEXT_TEXTUREQUALITY], 0x3ff);   // 0x1007ff60
    token = wcstok(text, L"~");
    for (i = 0; i < count; i++) {
        qualities->addItemToList(token);
        token = wcstok(0, L"~");
    }
    text_draw(screenSurface, 0x19f, 0x118, TEXTCOLOR_DARK_BROWN, eqText.strings[TEXTUREQUALITY_TITLE], TEXTSIZE_NORMAL, 0);   // 0x1005e1b0, 0x1007ff60
    textureQuality = rollout_create(screenSurface, 0x145, 0x124, 0, eqText.strings[TEXTUREQUALITY_TITLE],   // 0x1005e1b0, 0x1007ff60
                                    qualities, false, true);
    if (gameOptions[OPTION_TEXTURE_QUALITY]) {   // 0x1006762c
        textureQuality->selected = gameOptions[OPTION_TEXTURE_QUALITY] - 1;   // 0x1006762c
    } else {
        textureQuality->selected = 1;
        gameOptions[OPTION_TEXTURE_QUALITY] = TEXTURES_MEDIUM;   // 0x1006762c
    }
    element_draw(textureQuality);
    textureCache = checkbox_create(screenSurface, 0x15e, 0xf4, L"chekbox1.bmp", L"chekbox2.bmp",   // 0x1005e1b0
        gameOptions[OPTION_TEXTURE_CACHE], TEXTCOLOR_DARK_BROWN, eqText.strings[TEXTURE_CACHE], TEXTSIZE_NORMAL, 0);   // 0x1006762c, 0x1007ff60
    input_draw_box(0x4b, 0x13b, 0x1e5, 6);
    helpBox = textbox_create(screenSurface, 0x4d, 0x13b, 0x1e3, 0x54, 6, TEXTCOLOR_BLACK, normalFont, 0);   // 0x1005e1b0, 0x1005e1c0
    cursorVisible = true;   // 0x1005e174
    gfx_update();
    while (!done) {
        event = event_get();
        if (event) {
            switch (event->type) {
            case UIEVENT_CLICK:
                if (event->element == backButton) {
                    done = true;
                    result = 0;
                    if (gameOptions[OPTION_TEXTURE_COMPRESSION] != textureCompression->checked   // 0x1006762c
                        || gameOptions[OPTION_MIP_MAPPING] != mipMapping->checked   // 0x1006762c
                        || gameOptions[OPTION_TEXTURE_QUALITY] != textureQuality->selected + 1 || !gameOptions[OPTION_TEXTURE_CACHE])   // 0x1006762c
                        remove("texcache.txc");
                    gameOptions[OPTION_TEXTURE_COMPRESSION] = textureCompression->checked;   // 0x1006762c
                    gameOptions[OPTION_SOUND] = sound->checked;   // 0x1006762c
                    gameOptions[OPTION_MIP_MAPPING] = mipMapping->checked;   // 0x1006762c
                    gameOptions[OPTION_DYNAMIC_LIGHTS] = dynamicLights->checked;   // 0x1006762c
                    gameOptions[OPTION_SOCIAL_ANIMATIONS] = socialAnimations->checked;   // 0x1006762c
                    gameOptions[OPTION_VIDEO_MODE] = videoMode->selected + firstMode;   // 0x1006762c
                    gameOptions[OPTION_TEXTURE_QUALITY] = textureQuality->selected + 1;   // 0x1006762c
                    gameOptions[OPTION_TEXTURE_CACHE] = textureCache->checked;   // 0x1006762c
                } else if (event->element == okButton) {
                    done = true;
                    no = 0;
                    neededMemory = 0;   // 0x10067970
                    for (i = 0; i < OPTION_MODELS; i++)
                        neededMemory += (modelAnimationMemory[i] * gameOptions[OPTION_SOCIAL_ANIMATIONS]   // 0x10067970, 0x100675a0, 0x1006762c
                                         + modelMemory[i]) * gameOptions[i];   // 0x100673ec, 0x1006762c
                    neededMemory += gameOptions[OPTION_SOUND] * soundMemory   // 0x10067970, 0x1006762c, 0x10067974
                                    + gameOptions[OPTION_MIP_MAPPING] * mipMapMemory + baseMemory;   // 0x1006762c, 0x10067978, 0x1006797c
                    neededMemory /= 1024;   // 0x10067970
                    if (memory < neededMemory) {   // 0x10067970
                        yes = eqText.strings[SISATEXT_YES];   // 0x1007ff60
                        no = eqText.strings[SISATEXT_NO];   // 0x1007ff60
                        swprintf(sisaScratchBuffer, eqText.strings[MEMORY_OVERLOAD], neededMemory, memory);   // 0x101eb590, 0x1007ff60, 0x10067970
                    } else {
                        yes = eqText.strings[SISATEXT_OKBUTTON];   // 0x1007ff60
                        swprintf(sisaScratchBuffer, eqText.strings[SISATEXT_OPTIONSEXITDIRECTIONS]);   // 0x101eb590, 0x1007ff60
                    }
                    if (showConfirmationDialog(screenSurface, sisaScratchBuffer, yes, no)) {   // 0x1005e1b0, 0x101eb590
                        done = true;   // the second time: the DLL has it twice
                        result = 1;
                    }
                    if (gameOptions[OPTION_TEXTURE_COMPRESSION] != textureCompression->checked   // 0x1006762c
                        || gameOptions[OPTION_MIP_MAPPING] != mipMapping->checked   // 0x1006762c
                        || gameOptions[OPTION_TEXTURE_QUALITY] != textureQuality->selected + 1 || !gameOptions[OPTION_TEXTURE_CACHE])   // 0x1006762c
                        remove("texcache.txc");
                    gameOptions[OPTION_TEXTURE_COMPRESSION] = textureCompression->checked;   // 0x1006762c
                    gameOptions[OPTION_SOUND] = sound->checked;   // 0x1006762c
                    gameOptions[OPTION_MIP_MAPPING] = mipMapping->checked;   // 0x1006762c
                    gameOptions[OPTION_DYNAMIC_LIGHTS] = dynamicLights->checked;   // 0x1006762c
                    gameOptions[OPTION_SOCIAL_ANIMATIONS] = socialAnimations->checked;   // 0x1006762c
                    gameOptions[OPTION_VIDEO_MODE] = videoMode->selected + firstMode;   // 0x1006762c
                    gameOptions[OPTION_TEXTURE_QUALITY] = textureQuality->selected + 1;   // 0x1006762c
                    gameOptions[OPTION_TEXTURE_CACHE] = textureCache->checked;   // 0x1006762c
                } else if (event->element == defaultsButton) {
                    loadDefaultOptions(memory, gameOptions);   // 0x1006762c
                    if (gameOptions[OPTION_TEXTURE_COMPRESSION] != textureCompression->checked   // 0x1006762c
                        || gameOptions[OPTION_MIP_MAPPING] != mipMapping->checked   // 0x1006762c
                        || gameOptions[OPTION_TEXTURE_QUALITY] != textureQuality->selected + 1 || !gameOptions[OPTION_TEXTURE_CACHE])   // 0x1006762c
                        remove("texcache.txc");
                    textureCompression->checked = gameOptions[OPTION_TEXTURE_COMPRESSION];   // 0x1006762c
                    element_draw(textureCompression);
                    sound->checked = gameOptions[OPTION_SOUND];   // 0x1006762c
                    element_draw(sound);
                    mipMapping->checked = gameOptions[OPTION_MIP_MAPPING];   // 0x1006762c
                    element_draw(mipMapping);
                    dynamicLights->checked = gameOptions[OPTION_DYNAMIC_LIGHTS];   // 0x1006762c
                    element_draw(dynamicLights);
                    socialAnimations->checked = gameOptions[OPTION_SOCIAL_ANIMATIONS];   // 0x1006762c
                    element_draw(socialAnimations);
                    if (firstMode) {
                        if (gameOptions[OPTION_VIDEO_MODE] >= firstMode) {   // 0x1006762c
                            videoMode->selected = gameOptions[OPTION_VIDEO_MODE] - firstMode;   // 0x1006762c
                        } else {
                            videoMode->selected = 0;
                            gameOptions[OPTION_VIDEO_MODE] = firstMode;   // 0x1006762c
                        }
                    } else {
                        if (gameOptions[OPTION_VIDEO_MODE] < 0)   // 0x1006762c
                            gameOptions[OPTION_VIDEO_MODE] = VIDEOMODE_800_600;   // 0x1006762c
                        videoMode->selected = gameOptions[OPTION_VIDEO_MODE];   // 0x1006762c
                    }
                    element_draw(videoMode);
                    if (gameOptions[OPTION_TEXTURE_QUALITY]) {   // 0x1006762c
                        textureQuality->selected = gameOptions[OPTION_TEXTURE_QUALITY] - 1;   // 0x1006762c
                    } else {
                        textureQuality->selected = 1;
                        gameOptions[OPTION_TEXTURE_QUALITY] = TEXTURES_MEDIUM;   // 0x1006762c
                    }
                    element_draw(textureQuality);
                    textureCache->checked = gameOptions[OPTION_TEXTURE_CACHE];   // 0x1006762c
                    element_draw(textureCache);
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
            case UIEVENT_MOUSE_ENTER:
                if (event->element == textureCompression) {
                    swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_TEXTURE_COMPRESSION],   // 0x101eb590, 0x1007ff60
                        recommended[OPTION_TEXTURE_COMPRESSION] ? eqText.strings[SISATEXT_ON] : eqText.strings[SISATEXT_OFF]);   // 0x1007ff60
                    textbox_set_text(helpBox, sisaScratchBuffer);   // 0x101eb590
                } else if (event->element == sound) {
                    swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_SOUND],   // 0x101eb590, 0x1007ff60
                        recommended[OPTION_SOUND] ? eqText.strings[SISATEXT_ON] : eqText.strings[SISATEXT_OFF]);   // 0x1007ff60
                    textbox_set_text(helpBox, sisaScratchBuffer);   // 0x101eb590
                } else if (event->element == mipMapping) {
                    swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_MIP_MAPPING],   // 0x101eb590, 0x1007ff60
                        recommended[OPTION_MIP_MAPPING] ? eqText.strings[SISATEXT_ON] : eqText.strings[SISATEXT_OFF]);   // 0x1007ff60
                    textbox_set_text(helpBox, sisaScratchBuffer);   // 0x101eb590
                } else if (event->element == dynamicLights) {
                    swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_DYNAMIC_LIGHTING],   // 0x101eb590, 0x1007ff60
                        recommended[OPTION_DYNAMIC_LIGHTS] ? eqText.strings[SISATEXT_ON] : eqText.strings[SISATEXT_OFF]);   // 0x1007ff60
                    textbox_set_text(helpBox, sisaScratchBuffer);   // 0x101eb590
                } else if (event->element == socialAnimations) {
                    swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_SOCIAL_ANIMATIONS],   // 0x101eb590, 0x1007ff60
                        recommended[OPTION_SOCIAL_ANIMATIONS] ? eqText.strings[SISATEXT_ON] : eqText.strings[SISATEXT_OFF]);   // 0x1007ff60
                    textbox_set_text(helpBox, sisaScratchBuffer);   // 0x101eb590
                } else if (event->element == videoMode) {
                    textbox_set_text(helpBox, eqText.strings[LUCLIN_RESOLUTION]);   // 0x1007ff60
                } else if (event->element == textureQuality) {
                    switch (recommended[OPTION_TEXTURE_QUALITY]) {
                    case TEXTURES_MEDIUM:
                        swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_TEXTUREQUALITY], eqText.strings[SISATEXT_MEDIUM]);   // 0x101eb590, 0x1007ff60
                        break;
                    case TEXTURES_HIGH:
                        swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_TEXTUREQUALITY], eqText.strings[SISATEXT_HIGH]);   // 0x101eb590, 0x1007ff60
                        break;
                    default:
                        swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_TEXTUREQUALITY], eqText.strings[SISATEXT_LOW]);   // 0x101eb590, 0x1007ff60
                        break;
                    }
                    textbox_set_text(helpBox, sisaScratchBuffer);   // 0x101eb590
                } else if (event->element == textureCache) {
                    swprintf(sisaScratchBuffer, eqText.strings[LUCLIN_TEXTURE_CACHE],   // 0x101eb590, 0x1007ff60
                        recommended[OPTION_TEXTURE_CACHE] ? eqText.strings[SISATEXT_ON] : eqText.strings[SISATEXT_OFF]);   // 0x1007ff60
                    textbox_set_text(helpBox, sisaScratchBuffer);   // 0x101eb590
                }
                break;
            case UIEVENT_MOUSE_LEAVE:
                if (event->element->type == UIELEMENT_CHECKBOX || event->element->type == UIELEMENT_ROLLOUT)
                    textbox_clear(helpBox);
                break;
            }
            free(event);
        }
        if (helpBox->lineCount == 0)
            textbox_add_lines(helpBox, eqText.strings[LUCLIN_NEW_TEXTURES]);   // 0x1007ff60
    }
    cursorVisible = false;   // 0x1005e174
    button_destroy(backButton);
    button_destroy(defaultsButton);
    button_destroy(okButton);
    textbox_destroy(introBox);
    checkbox_destroy(sound);
    checkbox_destroy(mipMapping);
    checkbox_destroy(dynamicLights);
    checkbox_destroy(textureCompression);
    checkbox_destroy(textureCache);
    textbox_destroy(helpBox);
    delete modes;
    surface_release(image);
    dialog_pop();
    return result;
}