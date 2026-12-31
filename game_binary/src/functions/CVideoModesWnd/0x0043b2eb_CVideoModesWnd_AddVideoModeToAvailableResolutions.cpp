extern int g_0x0063ae88; // best guess: null_00000000h_0063ae88, g_videoModeCount
// 0x0043b2eb CVideoModesWnd_AddVideoModeToAvailableResolutions
// t36 - index-form inner loops (no explicit p); let strength reduction build walker after guard


struct VideoModeSlot {
    int width;            // +0x00
    int height;           // +0x04
    int refreshRates[32]; // +0x08
    int refreshCount;     // +0x88
    int bitDepths[4];     // +0x8c
    int bitDepthCount;    // +0x9c
};
extern "C" VideoModeSlot g_0x00630e88[256];

void __cdecl CVideoModesWnd_AddVideoModeToAvailableResolutions(int *videoModeInfo)  // 0x0043b2eb; CVideoModesWnd::AddVideoModeToAvailableResolutions
{
    int *originalInfo = videoModeInfo;
    unsigned int i = 0;
    int rc;
    int j;

    while (i < (unsigned)g_0x0063ae88) {
        if (videoModeInfo[0] == g_0x00630e88[i].width && videoModeInfo[1] == g_0x00630e88[i].height)
            goto matched;
        i++;
    }

    if ((unsigned)g_0x0063ae88 >= 0x100) return;

    g_0x00630e88[g_0x0063ae88].width = videoModeInfo[0];
    g_0x00630e88[g_0x0063ae88].height = videoModeInfo[1];
    g_0x00630e88[g_0x0063ae88].refreshCount = 1;
    g_0x00630e88[g_0x0063ae88].refreshRates[0] = videoModeInfo[2];
    g_0x00630e88[g_0x0063ae88].bitDepthCount = 1;
    g_0x00630e88[g_0x0063ae88].bitDepths[0] = videoModeInfo[3];
    g_0x0063ae88++;
    return;

matched:
    j = 0;
    rc = g_0x00630e88[i].refreshCount;
    while ((unsigned)j < (unsigned)rc) {
        if (g_0x00630e88[i].refreshRates[j] == originalInfo[2]) break;
        j++;
    }
    if (j == rc && (unsigned)rc < 32) {
        g_0x00630e88[i].refreshRates[j] = originalInfo[2];
        g_0x00630e88[i].refreshCount++;
    }

    j = 0;
    rc = g_0x00630e88[i].bitDepthCount;
    while ((unsigned)j < (unsigned)rc) {
        if (g_0x00630e88[i].bitDepths[j] == originalInfo[3]) break;
        j++;
    }
    if (j == rc && (unsigned)rc < 4) {
        g_0x00630e88[i].bitDepths[j] = originalInfo[3];
        g_0x00630e88[i].bitDepthCount++;
    }
}
