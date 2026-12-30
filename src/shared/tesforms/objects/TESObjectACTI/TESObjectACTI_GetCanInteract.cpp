#include "TESForm.h"
#include "OBJ_REFR.h"
#include "shared/TESCondition.h"
#include "types/TESObject.h"
#include "types/TESObjectCELL.h"
#include "TESObjectREFR.h"


class TESBoundObject : public TESObject {};
class TESBoundAnimObject : public TESBoundObject {};

class TESObjectACTI : public TESBoundAnimObject {
public:
    TESCondition* GetConditions();
    static bool GetCanInteract(TESObjectREFR& arActorRef, TESObjectREFR& arActivatorRef);
};



// src: PC_PDB_2019 0x140328bd0
bool TESObjectACTI::GetCanInteract(TESObjectREFR& arActorRef, TESObjectREFR& arActivatorRef) {
    bool bCanInteract = true;
    uint32_t eType = arActivatorRef.data.pObjectReference->cFormType;
    if (eType == 0x1b || ((eType == 0x2a || eType == 0x37) && (bCanInteract = arActivatorRef.QIsUpright()))) {
        TESCondition* pConditions = static_cast<TESObjectACTI*>(arActivatorRef.data.pObjectReference)->GetConditions();
        if (pConditions) {
            bCanInteract = pConditions->IsTrue(&arActorRef, &arActivatorRef);
        }
    }
    return bCanInteract;
}
