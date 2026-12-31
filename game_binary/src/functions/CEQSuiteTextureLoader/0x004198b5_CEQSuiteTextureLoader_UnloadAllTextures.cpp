// Import cached and folded:
// the IAT callee at [0x7f9bc0] was modelled as a literal-address fn-ptr CAST, which is a phantom
// weight-4 colouring candidate with NO byte symptom at the call site. Symptom matches exactly:
// savedCount is SPILLED where the original keeps it in EBP, and levers are inert.
// ASSUMPTION UNDER TEST: "the extra region node comes from the in-loop literal zero."
#include "EQGfx_Dx8.h"   // t3dUndefineBMInfo

#include "CEQSuiteTextureLoader.h"   // TextureEntry

#include "ArrayClass.h"   // the real template (its fields m_array / m_count / field08 are ArrayClass.h's data / count / alloc, the same offsets)

void CEQSuiteTextureLoader::UnloadAllTextures()   // 0x004198b5
{
    if (World != 0) {
        unsigned int savedCount = (unsigned int)Textures.count;
        int i;
        for (i = 0; (unsigned int)i < savedCount; i++) {
            if (Textures[i].renderCtx != 0) {
                t3dUndefineBMInfo(World, &Textures[i].renderCtx);   // 0x007f9bc0
                Textures[i].renderCtx = 0;
            }
        }
    }
}
