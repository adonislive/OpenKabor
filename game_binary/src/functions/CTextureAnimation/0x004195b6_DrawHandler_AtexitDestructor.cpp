class SendCommandB6 { public: ~SendCommandB6(); };   // definer's destructor (??1SendCommandB6@@QAE@XZ)
extern "C" SendCommandB6 g_0x00630398[];   // 0x00630398
// 0x004195b6 DrawHandler_AtexitDestructor -- thiscall thunk to the destructor 0x004195c0
void DrawHandler_AtexitDestructor() { (g_0x00630398)->SendCommandB6::~SendCommandB6(); }   // 0x004195b6; 0x00630398
