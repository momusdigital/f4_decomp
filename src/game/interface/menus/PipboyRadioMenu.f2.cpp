// Functions of game/interface/menus/PipboyRadioMenu in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "types/PipboyRadioController.h"

// @f4 0x140b9b250  game/interface/menus/PipboyRadioMenu.cpp:70
extern __declspec(thread) int32_t etMemContextS;

struct AllocationContextScope {
    int32_t previous;

    void Enter(int32_t context) {
        previous = etMemContextS;
        etMemContextS = context;
    }

    void Leave() {
        etMemContextS = previous;
    }
};

enum DEFAULT_OBJECT {
    kRadioModeOff = 0x85,
    kRadioModeOn = 0x86
};

namespace ActionInput {
enum ACTIONPRIORITY {
    kPriorityMedium = 2
};
}

class PlayerControls {
public:
    bool DoAction(DEFAULT_OBJECT action, ActionInput::ACTIONPRIORITY priority);
};

namespace RadioManager {
float QCurrentPlayerFreq();
float QInvalidStation();
}


class PipboyManager {
public:
    uint64_t m000, m008, m010, m018, m020, m028, m030, m038;
    uint64_t m040, m048, m050, m058, m060, m068, m070, m078;
    uint64_t m080, m088, m090, m098, m0A0, m0A8, m0B0, m0B8;
    uint64_t m0C0, m0C8, m0D0, m0D8, m0E0, m0E8, m0F0, m0F8;
    uint64_t m100, m108, m110, m118, m120, m128, m130, m138;
    uint64_t m140, m148, m150, m158, m160, m168, m170, m178;
    uint64_t m180, m188, m190, m198, m1A0;
    uint32_t eLoweringReason;
    PipboyRadioController radioController;
};

class BGSNote;

class PlayerCharacter {
public:
    void StopHolotape(BGSNote* note);
};

extern PlayerControls* BSTSingletonSDMBase_pinstanceS_PlayerControls;
extern PipboyManager* BSTSingletonSDMBase_pinstanceS_PipboyManager;
extern PlayerCharacter* pPlayer_2;

float BGSAudio_QPipboyRadioMinFrequency();
float BGSAudio_QPipboyRadioMaxFrequency();

class PipboySubMenu {
public:
    void* vftable;
    void* menuData;
    void* displayObject;
};

class PipboyRadioMenu : public PipboySubMenu {
public:
    bool bRadioModeOn;

    void ToggleRadioMode();
};

// src: PC_PDB_2019 0x140b9b250
void PipboyRadioMenu::ToggleRadioMode()
{
    AllocationContextScope scope;
    scope.Enter(0x42);

    if (bRadioModeOn) {
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kRadioModeOn, ActionInput::kPriorityMedium);
    } else {
        BSTSingletonSDMBase_pinstanceS_PlayerControls->DoAction(kRadioModeOff, ActionInput::kPriorityMedium);
        if (RadioManager::QCurrentPlayerFreq() == RadioManager::QInvalidStation()) {
            PipboyRadioController& controller = BSTSingletonSDMBase_pinstanceS_PipboyManager->radioController;
            float offset = (BGSAudio_QPipboyRadioMaxFrequency() - BGSAudio_QPipboyRadioMinFrequency()) * 0.5f;
            float freq = BGSAudio_QPipboyRadioMinFrequency() + offset;
            controller.SetRadioStation(freq, false);
        }
        pPlayer_2->StopHolotape(0);
    }

    bRadioModeOn = !bRadioModeOn;
    scope.Leave();
}
