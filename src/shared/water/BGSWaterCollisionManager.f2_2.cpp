// Functions of shared/water/BGSWaterCollisionManager in the original source (src: PDB 1.10.155).
#define HKMASKALIGN_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BGSWaterCollisionManager
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include <math.h>
#include "hknpCollisionTypes.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/TESObjectCELL.h"
#include "types/TaskQueueInterface.h"

// @f4 0x1407d69d0  shared/water/BGSWaterCollisionManager.cpp:168
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
namespace ns_BGSWaterCollisionManager_PlaySplashEffects_hknpBodyId {
// src: PC_PDB_2019 0x1407d69d0
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_BGSWaterCollisionManager
#define HKMASKALIGN_SPECIAL_MEMBERS




// src: PC_PDB_2019 0x1407d69d0
struct hknpBody
{
    hkTransformf m_transform;   // +0x00 (m_translation at +0x30)
    uint32_t m_pad40;           // +0x40
    uint32_t m_flags;           // +0x44
    uint8_t m_pad48[0x20];      // +0x48
    int m_motionId;             // +0x68
    uint8_t m_pad6C[0x24];      // +0x6C
};

// src: PC_PDB_2019 0x1407d69d0
struct hknpMotion
{
    uint8_t m_pad00[0x20];                // +0x00
    hkHalf m_inverseInertiaAndMass[4];    // +0x20
    uint8_t m_pad28[0x58];                // +0x28

    __forceinline float getMass() const
    {
        hkVector4f invInertiaAndMass;
        invInertiaAndMass.load<4>(m_inverseInertiaAndMass);
        hkSimdFloat32 invMass = invInertiaAndMass.getComponent<3>();
        hkSimdFloat32 mass;
        mass.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_ZERO>(invMass);
        return mass.getReal();
    }
};

// src: PC_PDB_2019 0x1407d69d0
class hknpWorld
{
public:
    uint8_t m_pad00[0x20];                            // +0x00
    hknpBody* m_bodies;                               // +0x20
    uint8_t m_pad28[0xB8];                            // +0x28
    hknpMotion* m_motions;                            // +0xE0
    uint8_t m_padE8[0x5A8];                           // +0xE8
    mutable hknpThreadSafetyCheck m_threadSafetyCheck; // +0x690

    __forceinline const hknpBody& getBody(hknpBodyId id) const
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = m_bodies[static_cast<int>(id.value())];
        m_threadSafetyCheck.releaseReadAccess();
        return body;
    }

    __forceinline const hknpMotion& getMotion(int motionId) const
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpMotion& motion = m_motions[motionId];
        m_threadSafetyCheck.releaseReadAccess();
        return motion;
    }

    __forceinline const hkVector4f& getBodyPosition(hknpBodyId id) const
    {
        m_threadSafetyCheck.acquireReadAccess();
        const hknpBody& body = getBody(id);
        m_threadSafetyCheck.releaseReadAccess();
        return body.m_transform.getTranslation();
    }

    // src: PC_PDB_2019 0x1414b3570
    const hkVector4f& getBodyLinearVelocity(hknpBodyId id) const;
};

// src: PC_PDB_2019 0x1407d69d0
class hknpBSWorld : public hknpWorld
{
};

// src: PC_PDB_2019 0x1400f9fe0
class TES
{
public:
    uint8_t m_pad00[0x58];
    TESObjectCELL* pInteriorCell;

    bool GetLandHeight(const NiPoint3& arPoint, float& afHeight);
};

// src: PC_PDB_2019 0x145aa4288
extern TES* tes_2;


extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern float fSplashTimer;
extern const float fHk2BSScaleSC_BGSWaterCollisionManager;
extern float fSplashSoundVelocityMult_uValue_str;
extern float fSplashSoundOutMult_uValue_str;
extern float fSplashSoundTimer_uValue_str;

// src: PC_PDB_2019 0x1407d69d0
namespace bhkUtilFunctions
{
    __forceinline float HkToBS(float afValue)
    {
        return afValue * fHk2BSScaleSC_BGSWaterCollisionManager;
    }
}

// src: PC_PDB_2019 0x1407d69d0
namespace BGSWaterCollisionManager
{
    void PlaySplashEffects(hknpBodyId aBodyId, hknpBSWorld* apPhysicsWorld, float afWaterHeight)
    {
        if (!aBodyId.isValid() || fSplashTimer > 0.0f)
        {
            return;
        }

        const hknpBody& body = apPhysicsWorld->getBody(aBodyId);
        if ((body.m_flags & 0x7F) == 8)
        {
            return;
        }

        const hknpMotion& motion = apPhysicsWorld->getMotion(body.m_motionId);
        float mass = motion.getMass();

        const hkVector4f& linearVel = apPhysicsWorld->getBodyLinearVelocity(aBodyId);
        float zVel = bhkUtilFunctions::HkToBS(linearVel.getComponent(2).getReal());
        float absZVel = fabsf(zVel);
        if (absZVel < 0.001f)
        {
            return;
        }

        float splashForce = absZVel * fSplashSoundVelocityMult_uValue_str + mass;
        if (zVel > 0.0f)
        {
            splashForce *= fSplashSoundOutMult_uValue_str;
        }

        const hkVector4f& pos = apPhysicsWorld->getBodyPosition(aBodyId);
        NiPoint3 location;
        location.x = bhkUtilFunctions::HkToBS(pos.getComponent(0).getReal());
        location.y = bhkUtilFunctions::HkToBS(pos.getComponent(1).getReal());
        location.z = bhkUtilFunctions::HkToBS(pos.getComponent(2).getReal());

        float flandHeight = afWaterHeight;
        if (!tes_2->pInteriorCell && tes_2->GetLandHeight(location, flandHeight) && flandHeight > afWaterHeight)
        {
            return;
        }

        location.z = afWaterHeight;
        TaskQueueInterface_pInstance->QueueWaterSplashEffects(splashForce, location);
        TaskQueueInterface_pInstance->QueueAddRipple(0.01f, location);
        fSplashTimer = fSplashSoundTimer_uValue_str;
    }
}
}   // namespace ns_BGSWaterCollisionManager_PlaySplashEffects_hknpBodyId
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
