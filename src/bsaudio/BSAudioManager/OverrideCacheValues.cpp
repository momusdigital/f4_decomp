#include "f4_common.h"
#include "types/BSGameSound.h"
#include "shared/BSISoundOutputModel.h"
typedef uint64_t vfunc_t(...);

void OverrideCacheValues(int64_t a1,uint8_t *a2);

bool BSTArray_CopyTo_BSAudioMonitor(uint8_t *, uint8_t *);

inline bool bit_7(uint32_t f) { return (f >> 7) & 1; }

void OverrideCacheValues(int64_t arSourceSound,uint8_t *arCacheSound)
{
    uint32_t v1;
    float v2;
    float v3;

    v1 = *(uint32_t *)(arSourceSound + 0x94);
    *(uint32_t *)(arCacheSound + 0x98) = *(uint32_t *)(arCacheSound + 0x98) & 0xfffffbff;
    *(uint32_t *)(arCacheSound + 0x94) = v1;
    ((::BSGameSound *)(arCacheSound))->SetVolume(1.0f);
    *(uint64_t *)(arCacheSound + 0x70) = *(uint64_t *)(arSourceSound + 0x70);
    ((::BSGameSound *)(arCacheSound))->SetOutputModel((::BSISoundOutputModel const *)(*(uint8_t **)(arSourceSound + 0x78)));
    if (*(int64_t *)(arCacheSound + 0x80) != *(int64_t *)(arSourceSound + 0x80)) {
        *(int64_t *)(arCacheSound + 0x80) = *(int64_t *)(arSourceSound + 0x80);
        (*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)arCacheSound + 200)))(arCacheSound);
    }
    *(uint16_t *)(arCacheSound + 0xb4) = *(uint16_t *)(arSourceSound + 0xb4);
    ((::BSGameSound *)(arCacheSound))->SetVolume(*(float *)(arCacheSound + 0xa4));
    *(uint16_t *)(arCacheSound + 0xb6) = *(uint16_t *)(arSourceSound + 0xb6);
    ((::BSGameSound *)(arCacheSound))->SetVolume(*(float *)(arCacheSound + 0xa4));
    *(uint16_t *)(arCacheSound + 0xb8) = 10000;
    ((::BSGameSound *)(arCacheSound))->SetVolume(*(float *)(arCacheSound + 0xa4));
    v3 = (float)*(uint8_t *)(arSourceSound + 0xbc) * 0.01f;
    v2 = 2.0f;
    if ((v3 <= 2.0f) && (v2 = 0.1f, 0.1f <= v3)) {
        v2 = v3;
    }
    arCacheSound[0xbc] = ((uint8_t)((int64_t)(v2 * 100.0f)));
    if (bit_7(*(uint32_t *)(arCacheSound + 0x98))) {
        ((::BSGameSound *)(arCacheSound))->CalcInitialFrequency();
        *(uint32_t *)(arCacheSound + 0x98) = *(uint32_t *)(arCacheSound + 0x98) | 0x8000;
    }
    arCacheSound[0xbd] = *(uint8_t *)(arSourceSound + 0xbd);
    arCacheSound[0xbe] = *(uint8_t *)(arSourceSound + 0xbe);
    BSTArray_CopyTo_BSAudioMonitor ((uint8_t *)(arSourceSound + 8), (uint8_t *)(arCacheSound + 8));
    if (((uint64_t)(uint32_t)(*(uint32_t *)(arCacheSound + 0x50)) << 32 | (uint64_t)(uint32_t)(*(uint32_t *)(arCacheSound + 0x48))) == ((uint64_t)(uint32_t)(*(uint32_t *)(arSourceSound + 0x50)) << 32 | (uint64_t)(uint32_t)(*(uint32_t *)(arSourceSound + 0x48)))) {
        *(uint32_t *)(arCacheSound + 0x9c) = *(uint32_t *)(arSourceSound + 0x9c);
        *(uint32_t *)(arCacheSound + 0xa0) = *(uint32_t *)(arSourceSound + 0xa0);
    }
    return;
}
