// Functions of game/ai/PlayerCharacter in the original source (src: PDB 1.10.155).
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_PlayerCharacter
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/PlayerCamera.h"
#include "types/TESWaterSystem.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_PlayerCharacter[16 * 4];

// @f4 0x140e9a370  game/ai/PlayerCharacter.cpp:15156
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_PlayerCharacter_ProcessInWater {

#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_PlayerCharacter



class hknpWorld;
class hknpMotionManager;
class hknpBodyManager {
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody> m_bodies;
};


class hknpWorld : public hkReferencedObject {
public:
    const hknpBody& getBody(const hknpBodyId& bodyId) const
    {
        const ReadAccess access(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

private:
    class ReadAccess {
    public:
        explicit ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }

    private:
        hknpThreadSafetyCheck& m_check;
    };

    hknpBodyManager m_bodyManager;
    hkUint8 m_simulationState[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

class hknpBSWorld : public hknpWorld {};

class bhkWorld {
public:
    char beforeWorldNP[0x60];
    hkRefPtr<hknpBSWorld> spWorldNP;
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};

class TESObjectREFR {
protected:
    virtual bool ProcessInWater(hknpBodyId bodyId, float waterHeight, float deltaTime);

    char beforeParentCell[0xb8 - sizeof(void*)];
    TESObjectCELL* pParentCell;
};

class Actor : public TESObjectREFR {
public:
    virtual bool ProcessInWater(hknpBodyId bodyId, float waterHeight, float deltaTime);
};



extern "C" PlayerCamera* BSTSingletonSDMBase_pinstanceS_PlayerCamera;
extern "C" TESWaterSystem* BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
extern "C" const float fHk2BSScaleSC_PlayerCharacter;
extern "C" const float real_7f7fffff;

class PlayerCharacter : public Actor {
public:
    virtual bool ProcessInWater(hknpBodyId bodyId, float waterHeight, float deltaTime);
};

// src: PC_PDB_2019 0x140e9a370
bool PlayerCharacter::ProcessInWater(hknpBodyId aBodyId, float afWaterHeight, float afDeltaTime)
{
    enum { kLayerMask = 0x7f, kCameraWaterLayer = 0x24 };
    const hknpWorld* world = pParentCell->GetHavokWorld()->spWorldNP.operator->();
    if ((world->getBody(aBodyId).m_collisionFilterInfo & kLayerMask) == kCameraWaterLayer) {
        const hknpBodyId cameraBodyId = BSTSingletonSDMBase_pinstanceS_PlayerCamera->CameraBodyId;
        if (cameraBodyId.isValid()) {
            const hknpBody& cameraBody = world->getBody(cameraBodyId);
            TESWaterSystem* waterSystem = BSTSingletonSDMBase_pinstanceS_TESWaterSystem;
            const float cameraHeight = cameraBody.m_transform.getTranslation().getComponent(2).getReal();
            const bool underwater = afWaterHeight > cameraHeight;
            if (underwater) {
                waterSystem->SetUnderwaterVariables(true, fHk2BSScaleSC_PlayerCharacter * afWaterHeight);
            } else {
                waterSystem->SetUnderwaterVariables(false, real_7f7fffff);
            }
            return underwater;
        }
        return false;
    }
    return Actor::ProcessInWater(aBodyId, afWaterHeight, afDeltaTime);
}
}   // namespace ns_PlayerCharacter_ProcessInWater
#pragma pop_macro("HK_MASKTOCMP_F")
