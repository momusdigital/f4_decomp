#include "f4_common.h"
#include "SEX.h"
typedef uint64_t vfunc_t(...);

class BGSChargenUtils;
class BGSColorForm;
class BGSHeadPart;
class TESActorBase;
class TESNPC;
class TESRace;
class BGSChargenUtils {
public:
    unsigned int GetHairColorDefaultIndex() const;
    unsigned int GetComplexionDefaultIndex() const;
    void ResetHead();
};
class BGSHeadPart {
public:
    enum HeadPartType {};
public:
    static bool GetMustHeadPartBeUnique(::BGSHeadPart::HeadPartType);
};
class TESActorBase {
public:
    ::SEX GetSex() const;
};
class TESNPC {
public:
    void SetHairColor(::BGSColorForm *);
    void SetFaceDetails(void *);
};
class TESRace {
public:
    ::BGSHeadPart * GetDefaultHeadPart(::SEX, ::BGSHeadPart::HeadPartType) const;
};

void BGSChargenUtils_SetHeadPart(uint8_t *, uint32_t, uint32_t);

// src: PC_PDB_2019 0x140cadac0
void BGSChargenUtils::ResetHead()
{
    uint8_t *self = (uint8_t *)this;
    uint8_t *v1;
    uint8_t *v2;
    uint8_t *this_00;
    bool v3;
    uint32_t v4;
    uint32_t SVar5;
    uint8_t *v6;
    uint32_t index;
    uint8_t *v8;
    uint32_t HVar9;
    int64_t index2;

    v4 = ((::BGSChargenUtils *)(self))->GetHairColorDefaultIndex();
    if ((v4 < *(uint32_t *)(self + 0x88)) && (v1 = *(uint8_t **)(*(int64_t *)(self + 0x78) + (uint64_t)v4 * 8), v1 != (uint8_t *)0x0)) {
        ((::TESNPC *)(*(uint8_t **)(self + 0x60)))->SetHairColor((::BGSColorForm *)(v1));
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x60) + 0x68)))(*(int64_t **)(self + 0x60),0x800);
        self[0x518] = (uint8_t)0x1;
    }
    v4 = ((::BGSChargenUtils *)(self))->GetComplexionDefaultIndex();
    if ((v4 < *(uint32_t *)(*(int64_t **)(self + 0x90) + 2)) && (v2 = *(uint8_t **)(**(int64_t **)(self + 0x90) + (uint64_t)v4 * 8), v2 != (uint8_t *)0x0)) {
        ((::TESNPC *)(*(uint8_t **)(self + 0x60)))->SetFaceDetails((void *)(v2));
        (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x60) + 0x68)))(*(int64_t **)(self + 0x60),0x800);
        self[0x515] = (uint8_t)0x1;
    }
    HVar9 = 0;
    v8 = self + 0x98;
    do {
        v3 = ::BGSHeadPart::GetMustHeadPartBeUnique((::BGSHeadPart::HeadPartType)(HVar9));
        if (v3) {
            this_00 = *(uint8_t **)(*(uint8_t **)(self + 0x60) + 0x1b8);
            SVar5 = ((uint32_t)(((::TESActorBase *)(*(uint8_t **)(self + 0x60)))->GetSex()));
            v6 = ((uint8_t *)(((::TESRace *)(this_00))->GetDefaultHeadPart((::SEX)(SVar5), (::BGSHeadPart::HeadPartType)(HVar9))));
            v4 = 0xffffffff;
            index = 0;
            if (*(uint32_t *)(v8 + 0x10) != 0) {
                index2 = 0;
                do {
                    if (v4 != 0xffffffff) break;
                    if (*(uint8_t **)(index2 + *(int64_t *)v8) == v6) {
                        v4 = index;
                    }
                    index = index + 1;
                    index2 = index2 + 8;
                } while (index < *(uint32_t *)(v8 + 0x10));
            }
            BGSChargenUtils_SetHeadPart(self,HVar9,v4);
        }
        HVar9 = HVar9 + 1;
        v8 = v8 + 0x18;
        if (10 <= HVar9) {

            (*(vfunc_t *)(*(vfunc_t **)(**(int64_t **)(self + 0x60) + 0x68)))(*(int64_t **)(self + 0x60),0x800);
            return;
        }
    } while(true);
}
