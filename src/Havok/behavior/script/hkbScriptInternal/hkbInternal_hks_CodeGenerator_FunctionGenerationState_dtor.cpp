#include "f4_common.h"

namespace hkbInternal {
namespace hks {
enum AllocTypes {};
class MemoryManager;
}
}
void hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(uint8_t *self);
namespace hkbInternal {
namespace hks {
class MemoryManager {
public:
    void release(void *, unsigned __int64, ::hkbInternal::hks::AllocTypes);
};
}
}

void hkbInternal_hks_HksDynamicDestructVector_dtor_Method(uint8_t *);
void hkbInternal_hks_HksDynamicDestructVector_dtor_BlockState(uint8_t *);
void hkbInternal_hks_HksDynamicDestructVector_dtor_ExpDescription_4(uint8_t *);
void hkbInternal_hks_HksDynamicDestructVector_dtor_ExpDescription_8(uint8_t *);
void hkbInternal_hks_HksDynamicDestructVector_dtor_ExpListEntry(uint8_t *);
void hkbInternal_hks_HksDynamicDestructVector_dtor_LoopState(uint8_t *);
void hkbInternal_hks_HksDynamicDestructVector_dtor_UpvalueDescription(uint8_t *);
void hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_dtor(uint8_t *);
void hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_dtor(uint8_t *);
void hkbInternal_hks_HksDynamicVector_hkbInternal_hksInstruction_256_2_dtor(uint8_t *);
void hkbInternal_hks_HksDynamicVector_dtor_FunctionGenerationState_TypeInfo_16(uint8_t *);

void hkbInternal_hks_CodeGenerator_FunctionGenerationState_dtor(uint8_t *self)
{
    uint8_t *v1;
    uint8_t *v2;

    v2 = *(uint8_t **)(*(int64_t *)(self + 0x1de8) + 0x68);
    while (v2 != (uint8_t *)0x0) {
        v1 = *(uint8_t **)((int64_t)v2 + 0x68);
        ((::hkbInternal::hks::MemoryManager *)(*(uint8_t **)(*(int64_t *)(self + 0x1d68) + 0x10)))->release((void *)(v2), 0x78, (::hkbInternal::hks::AllocTypes)(0x21));
        v2 = v1;
    }
    hkbInternal_hks_HksDynamicDestructVector_dtor_ExpListEntry ((uint8_t *)(self + 0x17c0));
    hkbInternal_hks_HksDynamicDestructVector_dtor_LoopState ((uint8_t *)(self + 0x1708));
    hkbInternal_hks_HksDynamicDestructVector_dtor_ExpDescription_8 ((uint8_t *)(self + 0x1340));
    hkbInternal_hks_HksDynamicDestructVector_dtor_ExpDescription_4 ((uint8_t *)(self + 0x1138));
    hkbInternal_hks_HksDynamicVector_dtor_FunctionGenerationState_TypeInfo_16 ((uint8_t *)(self + 0xf70));
    hkbInternal_hks_HksDynamicDestructVector_dtor_UpvalueDescription ((uint8_t *)(self + 0xe90));
    v2 = *(uint8_t **)(*(int64_t *)(self + 0xe60) + 0x28);
    while (v2 != (uint8_t *)0x0) {
        v1 = *(uint8_t **)((int64_t)v2 + 0x28);
        ((::hkbInternal::hks::MemoryManager *)(*(uint8_t **)(*(int64_t *)(self + 0xe20) + 0x10)))->release((void *)(v2), 0x38, (::hkbInternal::hks::AllocTypes)(0x21));
        v2 = v1;
    }
    hkbInternal_hks_HksDynamicDestructVector_dtor_Method ((uint8_t *)(self + 0xcd8));
    v2 = *(uint8_t **)(*(int64_t *)(self + 0xcb0) + 0x48);
    while (v2 != (uint8_t *)0x0) {
        v1 = *(uint8_t **)((int64_t)v2 + 0x48);
        ((::hkbInternal::hks::MemoryManager *)(*(uint8_t **)(*(int64_t *)(self + 0xc50) + 0x10)))->release((void *)(v2), 0x58, (::hkbInternal::hks::AllocTypes)(0x21));
        v2 = v1;
    }
    hkbInternal_hks_HksDynamicVector_unsigned_int_256_2_dtor((uint8_t *)(self + 0x7f0));
    hkbInternal_hks_HksDynamicVector_hkbInternal_hksInstruction_256_2_dtor ((uint8_t *)(self + 0x3a8));
    hkbInternal_hks_HksDynamicDestructVector_dtor_BlockState ((uint8_t *)(self + 0x260));
    hkbInternal_hks_HksDynamicVector_hkbInternal_HksObject_32_2_dtor ((uint8_t *)(self + 0x18));
    return;
}
