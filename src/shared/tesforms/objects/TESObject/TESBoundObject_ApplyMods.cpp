#include "f4_common.h"
#include <intrin.h>
typedef uint64_t vfunc_t(...);

class IFormFactory;
void TESBoundObject_ApplyMods_BGSObjectInstanceExtra(uint8_t *self, uint8_t *a1, uint8_t *a2);
class IFormFactory {
public:
    static ::IFormFactory * GetFormFactory(unsigned char);
};

extern __declspec(thread) uint32_t etMemContextS;

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void TESBoundObject_ApplyMods_BGSObjectInstanceExtra(uint8_t *self, uint8_t *arDest, uint8_t *apExtra)
{
    int *v1;
    uint64_t *v3;
    uint8_t *v4;
    int64_t *v5;
    uint64_t *v6;

    MemoryContextScope ctx0(0x57);
    v4 = ((uint8_t *)(::IFormFactory::GetFormFactory((uint8_t)self[0x1a])));
    if (v4 != (uint8_t *)0x0) {
        v5 = (int64_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)v4 + 0x38)))(v4);
        if ((v5 != (int64_t *)0x0) && (apExtra != (uint8_t *)0x0)) {
            if (*(int64_t *)arDest == 0) {
                v6 = (uint64_t *)(*(vfunc_t *)(*(vfunc_t **)(*(int64_t *)self + 0x2b0)))(self,0);
                v3 = *(uint64_t **)arDest;
                if (v6 != v3) {
                    if (v6 != (uint64_t *)0x0) {
                        _InterlockedIncrement((long *)&*(int *)(v6 + 1));
                    }
                    *(uint64_t **)arDest = v6;
                    if (v3 != (uint64_t *)0x0) {
                        v1 = (int *)(v3 + 1);
                        if (_InterlockedDecrement((long *)&*v1) == 0) {
                            (*(vfunc_t *)(*(vfunc_t **)*v3))(v3,1);
                        }
                    }
                }
            }
            (*(vfunc_t *)(*(vfunc_t **)(*v5 + 0x48)))(v5,*(uint64_t *)arDest,apExtra,self);
        }
    }
    else {
    }
    return;
}
