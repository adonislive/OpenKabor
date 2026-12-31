
// 0x004eef9e initializeWindowObjects
// Constructor: calls createAndInitializeObject on two sub-objects
// __EH_prolog (default /O1, no pragma)

struct Creator {   // definers' declarations: ??0Creator@@QAE@HH@Z (0x00556b47) and the dtor ??1Creator@@QAE@XZ (0x00556bf1)
    int pObj;
    int field4;
    Creator(int initFlag, int initParam);   // 0x00556b47 the ctor
    ~Creator();
};

struct Creator_plain {
    int pObj;
    int field4;
};

struct WndObj_wo {
    Creator obj1;            // was the stand-in Creator_with_dtor (ctor 0x00556b47, dtor 0x00556bf1)  // offset 0 (8 bytes)
    Creator_plain obj2;      // offset 8 (8 bytes)
    WndObj_wo();
};

WndObj_wo::WndObj_wo() : obj1(0, 0)
{
    ((Creator*)(&obj2))->Creator::Creator(0, 0);   // 0x00556b47 (an explicit ctor call)
}
