// Functions of game/ai/ViewCaster in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <cstdint>
#include "NiPoint3.h"
#include "AIProcess.h"
#include "hkPlanarPrelude.h"
#include "NiPointer.h"
#include "types/PlayerCamera.h"

// @f4 0x1409e03a0  game/ai/ViewCaster.cpp:1007
namespace ns_ViewCaster_IsCameraLookingAtTeammate {

class TESObjectREFR {
public:
    uint8_t pad00[0xD0];
    NiPoint3 location;
};

class NiAVObject {
public:
    uint8_t pad00[0xA0];
    NiPoint3 worldTranslate;
};

extern "C" NiAVObject* AIProcess_GetHeadNode(AIProcess*);
extern "C" NiAVObject* AIProcess_GetTorsoNode(AIProcess*);

class Actor : public TESObjectREFR {
public:
    uint8_t padDC[0x300 - 0xDC];
    AIProcess* pCurrentProcess;

    bool GetCanDoFavor(bool abCheck) const;
    float GetHeight() const;
};


class PlayerCharacter : public Actor {
public:
    bool CloseEnoughForPlayerToActivate(const TESObjectREFR* apRef) const;
};

namespace ActorUtils {
    bool IsRobot(const TESObjectREFR& arRef);
}

extern PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern NiPointer<PlayerCharacter> pPlayer;

class ViewCaster {
private:
    bool TargetPositionIsWithinCommandCone(const NiPoint3& arCamPos, const NiPoint3& arTargetPos) const;
    bool CheckConeWithZOffset(const NiPoint3& arCamPos, NiPoint3 aTargetPos, float afDeltaZ) const {
        aTargetPos.z += afDeltaZ;
        return TargetPositionIsWithinCommandCone(arCamPos, aTargetPos);
    }
    bool IsCameraLookingAtTeammate(const Actor* apTeammate) const;
};

// src: PC_PDB_2019 0x1409e03a0
bool ViewCaster::IsCameraLookingAtTeammate(const Actor* apTeammate) const {
    bool bResult = true;
    if (apTeammate && apTeammate->pCurrentProcess && apTeammate->GetCanDoFavor(true)) {
        NiPoint3 cameraPos;
        BSTSingletonSDMBase_pinstanceS_PlayerCamera->GetCameraPosition(cameraPos, true);

        NiAVObject* p1 = AIProcess_GetHeadNode(apTeammate->pCurrentProcess);
        if (p1) {
            bResult = TargetPositionIsWithinCommandCone(cameraPos, p1->worldTranslate);
        }

        NiAVObject* p2 = AIProcess_GetTorsoNode(apTeammate->pCurrentProcess);
        bool bCheck2 = p2 &&
            ActorUtils::IsRobot(*apTeammate) &&
            (!p1 || pPlayer->CloseEnoughForPlayerToActivate(apTeammate));

        if (!bResult && bCheck2) {
            bResult = TargetPositionIsWithinCommandCone(cameraPos, p2->worldTranslate);
        }

        if (!p1 && !bCheck2) {
            bResult = CheckConeWithZOffset(cameraPos, apTeammate->location, apTeammate->GetHeight() * 0.75f);
        }
    }

    return bResult;
}
}   // namespace ns_ViewCaster_IsCameraLookingAtTeammate
