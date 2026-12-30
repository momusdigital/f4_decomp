#include "f4_common.h"
#include "types/ControlMap.h"
#include "types/PlayerControls.h"
#include "types/UI.h"

class BSInputEnableManager;
class DialogueMenu;
class PlayerCamera;
namespace UserEvents {
enum INPUT_CONTEXT_ID {};
enum SENDER_ID {};
}
class BSInputEnableManager {
    friend class ::DialogueMenu;
private:
    void EnableUserEvent(unsigned int, unsigned int, bool, ::UserEvents::SENDER_ID);
};
class DialogueMenu {
protected:
    void UpdateInputContext();
};
class PlayerCamera {
    friend class ::DialogueMenu;
private:
    bool QCameraEquals(unsigned int) const;
};

extern char bUseDialogueCursor_uValue_str;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_BSInputEnableManager;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_ControlMap;
extern uint8_t * BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern uint64_t BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager;

char BSInputDeviceManager_QUsingGamepad(uint64_t);

// src: PC_PDB_2019 0x14126be00
void DialogueMenu::UpdateInputContext()
{
    uint8_t *self = (uint8_t *)this;
    bool v1;
    char usingGamepad;
    uint32_t IVar3;

    if (self[0x164] == (uint8_t)0x0) {
        v1 = ((::PlayerCamera *)(BSTSingletonSDMBase_pinstanceS_PlayerCamera))->QCameraEquals(0xc);
        if (v1) goto LAB;
        IVar3 = 0x22;
    }
    else {
LAB:
        IVar3 = 0xf;
    }
    if (IVar3 != *(uint32_t *)(self + 0x160)) {
        ((::ControlMap *)(BSTSingletonSDMBase_pinstanceS_ControlMap))->PopInputContext((::UserEvents::INPUT_CONTEXT_ID)(*(uint32_t *)(self + 0x160)));
        ((::ControlMap *)(BSTSingletonSDMBase_pinstanceS_ControlMap))->PushInputContext((::UserEvents::INPUT_CONTEXT_ID)(IVar3));
        *(uint32_t *)(self + 0x160) = IVar3;
        if (*(uint32_t **)(self + 0x158) != (uint32_t *)0x0) {
            ((::BSInputEnableManager *)(BSTSingletonSDMBase_pinstanceS_BSInputEnableManager))->EnableUserEvent(**(uint32_t **)(self + 0x158), 0x940, IVar3 != 0xf, (::UserEvents::SENDER_ID)(2));
        }
        if (IVar3 == 0xf) {
            ((::PlayerControls *)(BSTSingletonSDMBase_pinstanceS_PlayerControls))->SetupHeldStatesForForceRelease();
            ((::PlayerControls *)(BSTSingletonSDMBase_pinstanceS_PlayerControls))->ForceReleaseHeldStateHandlers();
        }
    }
    if (self[0x165] != (uint8_t)0x0) {
        usingGamepad = BSInputDeviceManager_QUsingGamepad(BSTSingletonSDMBase_pinstanceS_BSInputDeviceManager);
        if ((usingGamepad == '\0') && (bUseDialogueCursor_uValue_str != '\0')) {
            *(uint32_t *)(self + 0x58) = *(uint32_t *)(self + 0x58) | 4;
            goto LocalLAB;
        }
    }
    *(uint32_t *)(self + 0x58) = *(uint32_t *)(self + 0x58) & 0xfffffffb;
LocalLAB:
    ((::UI *)(BSTSingletonSDMBase_pinstanceS_UI_BSTSingletonSDMOpStaticBuffer))->RefreshCursor();
    return;
}
