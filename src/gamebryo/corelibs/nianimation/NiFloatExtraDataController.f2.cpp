// Functions of gamebryo/corelibs/nianimation/NiFloatExtraDataController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <emmintrin.h>
#include <stddef.h>
#include <intrin.h>
#include <float.h>
#include "NiObjectNET.h"

// @f4 0x141c25c70  gamebryo/corelibs/nimain/NiTimeController.inl:131
namespace ns_NiTimeController_DontDoUpdate {

class NiObject {
public:
    virtual ~NiObject();
    virtual void DeleteThis(); virtual void GetRTTI(); virtual void V03(); virtual void V04();
    virtual void IsSwitchNode(); virtual void IsFadeNode(); virtual void IsMultiBoundNode(); virtual void IsGeometry();
    virtual void IsTriStrips(); virtual void IsTriShape(); virtual void IsDynamicTriShape(); virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape(); virtual void IsNiGeometry(); virtual void IsNiTriBasedGeom(); virtual void IsNiTriShape();
    virtual void IsParticlesGeom(); virtual void IsParticleSystem(); virtual void IsLinesGeom(); virtual void IsLight();
    virtual void IsBhkNiCollisionObject(); virtual void IsBhkBlendCollisionObject(); virtual void IsBhkRigidBody(); virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject(); virtual void CreateClone(); virtual void LoadBinary(); virtual void LinkObject();
    virtual void RegisterStreamables(); virtual void SaveBinary(); virtual void IsEqual(); virtual void ProcessClone();
    virtual void PostLinkObject(); virtual void StreamCanSkip(); virtual void GetStreamableRTTI(); virtual void GetBlockAllocationSize();
    virtual void GetGroup(); virtual void SetGroup(); virtual void IsNiControllerManager(); virtual void Start();
    virtual void Stop(); virtual void Update(); virtual void SetTarget(); virtual void IsTransformController();
    virtual void IsVertexController();
    virtual float ComputeScaledTime(float fTime);

    uint64_t pad08;
};

class NiTimeController : public NiObject {
public:
    bool DontDoUpdate(float fTime);

    uint16_t m_uFlags;
    float m_fFrequency;
    float m_fPhase;
    float m_fLoKeyTime;
    float m_fHiKeyTime;
    float m_fStartTime;
    float m_fLastTime;
    float m_fWeightedLastTime;
    float m_fScaledTime;
    NiObjectNET* m_pkTarget;
    NiTimeController* m_spNext;
};

// src: PC_PDB_2019 0x141c25c70
bool NiTimeController::DontDoUpdate(float fTime) {
    if ((uint8_t)(m_uFlags >> 3) & 1) {
        if (fTime != m_fLastTime || ((uint8_t)(m_uFlags >> 7) & 1)) {
            if ((uint8_t)(m_uFlags >> 6) & 1) {
                float fScaledTime = ComputeScaledTime(fTime);
                if (fScaledTime == m_fScaledTime && !((uint8_t)(m_uFlags >> 7) & 1)) {
                    return true;
                }
                m_fScaledTime = fScaledTime;
            }
            m_uFlags &= static_cast<uint16_t>(~0x0080);
            return false;
        }
    }
    return true;
}
}   // namespace ns_NiTimeController_DontDoUpdate
