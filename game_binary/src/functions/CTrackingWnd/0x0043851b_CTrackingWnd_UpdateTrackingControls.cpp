#include "CTrackingWnd.h"
#include "EQ_PC.h"
#include "CButtonWnd.h"
#include "CComboWnd.h"
// 0x0043851b CTrackingWnd_UpdateTrackingControls



#include "EQMisc.h"   // g_TrackPlayers
void CTrackingWnd::UpdateTrackingControls()   // 0x0043851b
{
    int zero = 0;  // EBX

    if (TrackSortCombobox) {
        if (g_pCharInfo == 0 || (char)g_pCharInfo->Class != CLASS_RANGER) {
            g_TrackSortType = zero;
            g_TrackFilter = zero;
        }
        TrackSortCombobox->SetChoice(g_TrackSortType); // 0x005a1860
    }
    if (TrackPlayersCombobox) {
        TrackPlayersCombobox->SetChoice(g_TrackPlayers); // 0x005a1860
    }
    if (FilterGreenButton) {
        if (g_TrackFilter & 1) (FilterGreenButton)->SetCheck(1); // 0x00595790
        else FilterGreenButton->SetCheck(0); // 0x00595790
    }
    if (FilterBlueButton) {
        if (g_TrackFilter & 2) (FilterBlueButton)->SetCheck(1); // 0x00595790
        else FilterBlueButton->SetCheck(0); // 0x00595790
    }
    if (FilterWhiteButton) {
        if (g_TrackFilter & 4) (FilterWhiteButton)->SetCheck(1); // 0x00595790
        else FilterWhiteButton->SetCheck(0); // 0x00595790
    }
    if (FilterYellowButton) {
        if (g_TrackFilter & 8) (FilterYellowButton)->SetCheck(1); // 0x00595790
        else FilterYellowButton->SetCheck(0); // 0x00595790
    }
    if (FilterRedButton) {
        if (g_TrackFilter & 0x10) (FilterRedButton)->SetCheck(1); // 0x00595790
        else FilterRedButton->SetCheck(0); // 0x00595790
    }
    if (FilterLightBlueButton) {
        if (g_TrackFilter & 0x20) (FilterLightBlueButton)->SetCheck(1); // 0x00595790
        else FilterLightBlueButton->SetCheck(0); // 0x00595790
    }
    if (g_pCharInfo == 0 || (char)g_pCharInfo->Class != CLASS_RANGER) {
        if (TrackSortCombobox) TrackSortCombobox->IsEnabled = zero;
        if (FilterRedButton) FilterRedButton->IsEnabled = zero;
        if (FilterYellowButton) FilterYellowButton->IsEnabled = zero;
        if (FilterWhiteButton) FilterWhiteButton->IsEnabled = zero;
        if (FilterBlueButton) FilterBlueButton->IsEnabled = zero;
        if (FilterLightBlueButton) FilterLightBlueButton->IsEnabled = zero;
        if (FilterGreenButton) FilterGreenButton->IsEnabled = zero;
    }
}
