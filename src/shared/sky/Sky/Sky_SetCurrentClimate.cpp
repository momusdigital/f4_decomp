#include "f4_common.h"
#include "fields/Sky.h"
#include "types/Sky.h"

class TESForm;
void Sky_SetCurrentClimate(uint8_t *self,uint8_t *a1,bool a2);
class TESForm {
public:
    static ::TESForm * GetFormByNumericID(unsigned int);
};

extern uint8_t TESForm_RTTI_Type_Descriptor;
extern uint8_t TESClimate_RTTI_Type_Descriptor;
extern __declspec(thread) uint32_t etMemContextS;

uint64_t RTDynamicCast(uint8_t *, uint64_t, uint8_t * *, uint8_t * *, uint32_t);

class MemoryContextScope {
public:
    MemoryContextScope(uint32_t auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
    uint32_t uiPrevious;
};
void Sky_SetCurrentClimate(uint8_t *self,uint8_t *apClimate,bool abForce)
{
    uint8_t *v2;

    MemoryContextScope ctx0(0x5a);
    if (apClimate == (uint8_t *)0x0) {
        if ((*(int64_t *)&((fields::Sky *)self)->pCurrentClimate != 0) && (!abForce)) goto LAB;
        v2 = ((uint8_t *)(::TESForm::GetFormByNumericID(0x15f)));
        apClimate = (uint8_t *) RTDynamicCast(v2,0,(uint8_t **)(&TESForm_RTTI_Type_Descriptor), (uint8_t **)(&TESClimate_RTTI_Type_Descriptor),0);
        if (apClimate == (uint8_t *)0x0) goto LAB;
    }
    if ((*(uint8_t * *)&((fields::Sky *)self)->pCurrentClimate != apClimate) || (abForce)) {
        ((fields::Sky *)self)->uiFlags = ((fields::Sky *)self)->uiFlags | 0x7e00;
        *(uint8_t * *)&((fields::Sky *)self)->pCurrentClimate = apClimate;
        ((::Sky *)(self))->ResetWeather();
        ((fields::Sky *)self)->uiFlags = ((fields::Sky *)self)->uiFlags | 0x40;
    }
LAB:
    ;
    return;
}
