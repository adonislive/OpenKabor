
// 0x0055895b logCrashInfo (our name: no source names it; our earlier name validateObjectHeader)

int __cdecl fdebug(const char* fmt, ...);   // definer's C++ declaration; 0x00564b10

struct ExceptionRecord_co {
    unsigned int ExceptionCode;       // 0x00
    unsigned int ExceptionFlags;      // 0x04
    void* prev;                       // 0x08
    void* ExceptionAddress;           // 0x0c
    unsigned int NumberParameters;    // 0x10
    unsigned int ExceptionInformation[15]; // 0x14
};
struct ExceptionPointers_co {
    ExceptionRecord_co* ExceptionRecord;
    void* ContextRecord;
};

extern "C" int __cdecl logCrashInfo(ExceptionPointers_co* ep, int context)   // 0x0055895b
{
    if (ep != 0) {
        fdebug("%s Code = %08x  Addr = %08x\n", context, ep->ExceptionRecord->ExceptionCode, ep->ExceptionRecord->ExceptionAddress);   // 0x00564b10; 0x006258e0
 // fdebug
        if (ep->ExceptionRecord->ExceptionCode == 0xc0000005) {
            if (ep->ExceptionRecord->NumberParameters > 1) {
                if (ep->ExceptionRecord->ExceptionInformation[0] == 0) {
                    fdebug("Process was trying to READ invalid data.\n");   // 0x00564b10; 0x006258b4
 // fdebug
                } else {
                    fdebug("Process was trying to WRITE invalid data.\n");   // 0x00564b10; 0x00625888
 // fdebug
                }
                fdebug("Invalid access occurred at virtual address 0x%08x.\n", ep->ExceptionRecord->ExceptionInformation[1]);   // 0x00564b10; 0x00625854
 // fdebug
            } else {
                fdebug("Exception record contained no address or read/write information.\n");   // 0x00564b10; 0x00625810
 // fdebug
            }
        }
    } else {
        fdebug("%s  ep is NULL.\n", context);   // 0x00564b10; 0x006257fc
 // fdebug
    }
    return 1;
}
