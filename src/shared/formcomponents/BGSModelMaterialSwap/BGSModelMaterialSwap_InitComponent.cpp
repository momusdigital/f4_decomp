#include "f4_common.h"

class BGSModelMaterialSwap;
class TESFile;
class TESForm;
class BGSModelMaterialSwap {
public:
    virtual void InitComponent(::TESForm * apOwner);
};
class TESForm {
public:
    static ::TESForm * GetFormByNumericID(unsigned int);
    ::TESFile * GetFile(int);
    static void AddCompileIndex(unsigned int &, ::TESFile *);
};

extern uint8_t TESForm_RTTI_Type_Descriptor;
extern uint8_t BGSMaterialSwap_RTTI_Type_Descriptor;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t RTDynamicCast(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
// src: PC_PDB_2019 0x140052e70
void BGSModelMaterialSwap::InitComponent(::TESForm * apOwner)
{
    uint8_t *self = (uint8_t *)this;
    uint8_t * a1 = (uint8_t *)apOwner;
    uint8_t *v2;
    uint8_t *v3;
    uint64_t v4;
    uint32_t uiid [2];

    MemoryContextScope ctx0(0x62);
    uiid[0] = *(uint32_t *)(self + 0x30);
    if ((uiid[0] != 0) && (a1 != (uint8_t *)0x0)) {
        v2 = ((uint8_t *)(((::TESForm *)(a1))->GetFile(-1)));
        ::TESForm::AddCompileIndex(*(unsigned int *)(uiid), (::TESFile *)(v2));
        v3 = ((uint8_t *)(::TESForm::GetFormByNumericID(uiid[0])));
        v4 = RTDynamicCast(v3,0,(uint8_t **)(&TESForm_RTTI_Type_Descriptor), (uint8_t **)(&BGSMaterialSwap_RTTI_Type_Descriptor),0);
        *(uint64_t *)(self + 0x30) = v4;
    }
    return;
}
