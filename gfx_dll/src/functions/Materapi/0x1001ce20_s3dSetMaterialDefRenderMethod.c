/* 0x1001ce20 s3dSetMaterialDefRenderMethod: sets how the material is drawn (the bits: Renderinfo.h). 0x80000000 and a number is a method of
   the user's own; the context must have more of them than that number. Any other number is taken as it is: the test for those is never
   true, the DLL's own mistake. Gives 0, or -49858 and changes nothing. */
#include "Materapi.h"

int __cdecl s3dSetMaterialDefRenderMethod(MaterialContext* context, MaterialDefinition* material, unsigned int method)   /* 0x1001ce20 */
{
    int result = 0;

    if (((method & 0x80000000) && (method & 0x7fffffff) >= context->numUserDefinedRenderMethods)
        || (!(method & 0x80000000) && (method & 0xfeefffff) > 0x7fffffff))
        result = -49858;
    else
        material->renderMethod = method;
    return result;
}
