#include "f4_common.h"
#include "types/BSPathBuilder.h"
#include "NiPoint3.h"

namespace BSPathing {
enum UPDATE_DETAILED_PATH_RESULT {};
}
uint32_t BSPathing_UpdateSolution(uint8_t *self, uint8_t *a1, uint8_t *a2, uint32_t a3,uint8_t *a4);

extern __declspec(thread) uint32_t etMemContextS;
uint8_t BSPathBuilder_ctor(uint8_t *, uint8_t *, uint8_t *);
void BSPathBuilder_dtor(uint8_t *);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
uint32_t BSPathing_UpdateSolution(uint8_t *self, uint8_t *aspRequest, uint8_t *aspSolution, uint32_t aiCurrentVirtualNodeIndex,uint8_t *aCurrentActorLocation)
{
    uint32_t UVar2;
    uint8_t builder[96];

    MemoryContextScope ctx0(0x4a);
    BSPathBuilder_ctor(builder,aspRequest,aspSolution);
    UVar2 = ((uint32_t)(((::BSPathBuilder *)(builder))->UpdateDetailedPath(aiCurrentVirtualNodeIndex, *(::NiPoint3 const *)(aCurrentActorLocation))));
    BSPathBuilder_dtor(builder);
    return UVar2;
}
