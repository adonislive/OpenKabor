#include "Account.h"

// 0x10018830 -- starts installerconfig.exe, which tells the patch program about Legends; when it can't be started, says how to do it by hand
void __cdecl launchInstallerConfig()
{
    PROCESS_INFORMATION process;
    STARTUPINFOA startup;

    startup.cb = sizeof(startup);
    startup.lpReserved = 0;
    startup.lpDesktop = 0;
    startup.lpTitle = 0;
    startup.dwFlags = 0;
    startup.cbReserved2 = 0;
    startup.lpReserved2 = 0;
    if (CreateProcessA("installerconfig.exe", "installerconfig.exe eqp_config.xml Options Legends true", 0, 0, 0, NORMAL_PRIORITY_CLASS, 0, 0, &startup,
        &process)) {
        CloseHandle(process.hProcess);
        CloseHandle(process.hThread);
    } else {
        showConfirmationDialog(screenSurface, eqText.strings[PLEASE_SET_PATCHER_TO_LEGENDS], eqText.strings[SISATEXT_OKBUTTON], 0);   // 0x1005e1b0, 0x1007ff60
    }
}
