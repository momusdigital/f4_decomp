#include "f4_common.h"
#include "types/BSFadeNode.h"
#include "types/BSShaderPropertyLightData.h"
#include "enums/BSContainer.h"

uint64_t BSTObjectArena_ForEach_RemoveFencedLightsTask(int64_t *a1);

uint64_t BSTObjectArena_ForEach_RemoveFencedLightsTask(int64_t *self)
{
    uint64_t *v1;
    uint64_t *v2;
    int v3;
    uint64_t *v4;

    v1 = (uint64_t *)*self;
    v3 = (int)self[6];
    v2 = v1 + 0x200;
    v4 = (uint64_t *)self[5];
    while (v3 != 0) {
        v3 = v3 + -1;
        ((::BSShaderPropertyLightData *)((uint8_t *)((uint8_t *)*v4 + 0x140)))->RemoveFencedLights((::BSFadeNode *)((uint8_t *)*v4));
        v4 = v4 + 1;
        if ((v4 >= v2) && (v1 = (uint64_t *)v1[0x200], v1 != (uint64_t *)0x0)) {
            v4 = v1;
            v2 = v1 + 0x200;
        }
    }
    return BSContainer::Continue;
}
