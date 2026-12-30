// Functions of bshavok/bhkRagdollPenetrationUtil in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSIntrusiveRefCounted.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include "shared/hkaNpRagdollRaycastInterface.h"
#include "hknpCollisionTypes.h"

// @f4 0x141db66b0  bshavok/bhkRagdollPenetrationUtil.cpp:180
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
namespace ns_bhkRagdollPenetrationUtil_lambda_058319d3_operator_call {
#define BSTARRAYHEAP_SPECIAL_MEMBERS

namespace BSContainer
{
    enum ForEachResult
    {
        Stop,
        Continue,
        SkipChildren
    };
}

class hkaSkeleton;
class hknpBody;
class hknpMotion;
struct hknpCollisionFlags;

class hkaNpRagdollPenetrationDetector : public hkReferencedObject
{
public:
    enum BonePenetrationStatus
    {
        HK_NOP = 0,
        HK_YESP = 1,
        HK_YESP_DESCENDANT = 2
    };

    struct BonePenetration
    {
        short m_boneBeginIndex;
        short m_boneEndIndex;
        uint8_t unknown004[0xc];
        hkVector4f m_penetrationPoint;
        hkVector4f m_penetrationNormal;
    };

    struct Output
    {
        hkArray<BonePenetration, hkContainerHeapAllocator> m_penetrations;
    };

    struct Setup
    {
        const hkaSkeleton* m_ragdollSkeleton;
        hkaNpRagdollRaycastInterface* m_raycastInterface;
    };

    Setup m_setup;
    int m_numBones;
    uint8_t unknown024[0x4];
    hkArray<BonePenetrationStatus, hkContainerHeapAllocator> m_boneStates;
    hkBool m_ragdollIsOut;
};

// src: PDB 1.10.155 (class template BSTArray over the kit's allocator and base: the default constructor and the element accessors)
template <class T, class BlockAllocator>
class BSTArray : protected BlockAllocator, public BSTArrayBase
{
public:
    BSTArray() {}

    T& operator[](uint32_t index) { return static_cast<T*>(this->QBuffer())[index]; }
    const T& operator[](uint32_t index) const { return this->QBuffer()[index]; }
};

// src: PDB 1.10.155 (class bhkRagdollPenetrationUtil: the bases, the nested constrained system and the active systems array)
class bhkRagdollPenetrationUtil : public hkaNpRagdollRaycastInterface, public BSIntrusiveRefCounted
{
public:
    class ConstrainedSystem
    {
    public:
        uint8_t unknown000[0x18];
        hkaNpRagdollPenetrationDetector::Output PenetratedBones;
        bool bPenetrating;
    };

    BSTArray<ConstrainedSystem*, BSTArrayHeapAllocator> ActiveSystems;
};



// src: PDB 1.10.155 (struct hknpCollisionFlags: the stored flags, the constructor from an integer and the conversion)
struct hknpCollisionFlags
{
    hknpCollisionFlags(const int& other) : m_storage(other) {}
    hknpCollisionFlags() : m_storage(0) {}

    operator int() const { return m_storage; }

    int m_storage;
};

// src: PDB 1.10.155 (class hknpThreadSafetyCheck: the read access calls and the size; the scoped accessor is tagged below)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    // src: PDB 1.10.155 (the scoped accessor and its reference member; access 0 is the read access used here)
    template <int ACCESS>
    struct Accessor
    {
        Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
        ~Accessor() { m_owner.releaseReadAccess(); }

        hknpThreadSafetyCheck& m_owner;
    };

    uint8_t unknown000[0x38];
};

// src: PDB 1.10.155 (class hknpBody: the flags and the motion id; untouched ranges are gaps named by their offset)
class hknpBody
{
public:
    uint8_t unknown000[0x40];
    hknpCollisionFlags m_flags;
    unsigned int m_collisionFilterInfo;
    uint8_t unknown048[0x20];
    hknpMotionId m_motionId;
    uint8_t unknown06c[0x24];
};

// src: PDB 1.10.155 (class hknpMotion: the centre of mass, the orientation and the two velocities; untouched ranges are gaps named by their offset)
class hknpMotion
{
public:
    hkVector4f centerOfMassAndMassFactor;
    hkQuaternionf orientation;
    uint8_t unknown020[0x20];
    hkVector4f linearVelocity;
    hkVector4f angularVelocity;
    uint8_t unknown060[0x20];
};

// src: PDB 1.10.155 (struct hknpBodyManager: the body array and the body getter; untouched ranges are gaps named by their offset)
struct hknpBodyManager
{
    const hknpBody& getBody(hknpBodyId id) const { return m_bodies[(int)id.m_value]; }

    uint8_t unknown000[0x10];
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    uint8_t unknown020[0xa8];
};

// src: PDB 1.10.155 (struct hknpMotionManager: the motion array; untouched ranges are gaps named by their offset)
struct hknpMotionManager
{
    uint8_t unknown000[0x8];
    hkArray<hknpMotion, hkContainerHeapAllocator> m_motions;
    uint8_t unknown018[0x30];
};

// src: PDB 1.10.155 (class hknpWorld: the body and motion managers, the thread safety check and the flag calls; the two unchecked readers are the text's own)
class hknpWorld : public hkReferencedObject
{
public:
    enum RebuildCachesMode
    {
    };

    void enableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode mode);
    void disableBodyFlags(hknpBodyId bodyId, hknpCollisionFlags flags, RebuildCachesMode mode);

    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_bodyManager.getBody(bodyId);
    }

    const hknpMotion& getMotionUnchecked(hknpMotionId motionId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_motionManager.m_motions[(int)motionId.m_value];
    }

private:
    hknpBodyManager m_bodyManager;
    hknpMotionManager m_motionManager;
    uint8_t unknown120[0x570];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
};

// src: PDB 1.10.155 (class hknpBSWorld: the base)
class hknpBSWorld : public hknpWorld
{
};

extern SettingT<INISettingCollection> bhkRagdollPenetrationUtil_fDesiredVel; // bhkRagdollPenetrationUtil::fDesiredVel
extern SettingT<INISettingCollection> bhkRagdollPenetrationUtil_fImpulseLimit; // bhkRagdollPenetrationUtil::fImpulseLimit

// src: PDB 1.10.155 (class bhkNPCollisionObject: the body, body id, world, mass and point impulse members)
class bhkNPCollisionObject
{
public:
    const hknpBody* GetBody() const;
    hknpBodyId GetBodyId() const;
    hknpBSWorld* AccessWorld() const; // bhkNPCollisionObject::AccessWorld
    float GetMass() const;
    bool ApplyPointImpulseAt(const hkVector4f& impulse, const hkVector4f& point);
};

// The lambda of bhkRagdollPenetrationUtil::Update, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the captures of <lambda_058319d3136ae36fa1da7d13a3c16fd8>, constructor, call operator; the size, 0x20)
class lambda_058319d3136ae36fa1da7d13a3c16fd8
{
public:
    lambda_058319d3136ae36fa1da7d13a3c16fd8(const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>& _BoneStatusArray,
        bhkRagdollPenetrationUtil* _This, unsigned int& _Ui, const hknpBSWorld*& _PnpWorld)
        : boneStatusArray(_BoneStatusArray), __this(_This), ui(_Ui), pnpWorld(_PnpWorld)
    {
    }

    BSContainer::ForEachResult operator()(int aiBoneIdx, bhkNPCollisionObject& arColObj) const;

    const hkArray<hkaNpRagdollPenetrationDetector::BonePenetrationStatus, hkContainerHeapAllocator>& boneStatusArray;
    bhkRagdollPenetrationUtil* __this;
    unsigned int& ui;
    const hknpBSWorld*& pnpWorld;
};

// src: PDB 1.10.155 0x141db66b0 (the lambda's call operator)
BSContainer::ForEachResult lambda_058319d3136ae36fa1da7d13a3c16fd8::operator()(int aiBoneIdx, bhkNPCollisionObject& arColObj) const
{
    if (boneStatusArray[aiBoneIdx] != hkaNpRagdollPenetrationDetector::HK_NOP)
    {
        if (!(arColObj.GetBody()->m_flags & 0x100))
        {
            arColObj.AccessWorld()->enableBodyFlags(arColObj.GetBodyId(), hknpCollisionFlags(0x100), (hknpWorld::RebuildCachesMode)0);
        }
        if (boneStatusArray[aiBoneIdx] == hkaNpRagdollPenetrationDetector::HK_YESP)
        {
            hkVector4f penetrationNormal(0.0f, 0.0f, 1.0f, 0.0f); // the penetration normal, unit Z until a penetration entry matches the bone (the PDB lists no such local)
            hkVector4f hitPoint(0.0f, 0.0f, 0.0f, 0.0f);
            for (int i = 0; i < __this->ActiveSystems[ui]->PenetratedBones.m_penetrations.getSize(); ++i)
            {
                if (aiBoneIdx == __this->ActiveSystems[ui]->PenetratedBones.m_penetrations[i].m_boneBeginIndex)
                {
                    hitPoint = __this->ActiveSystems[ui]->PenetratedBones.m_penetrations[i].m_penetrationPoint;
                    penetrationNormal = __this->ActiveSystems[ui]->PenetratedBones.m_penetrations[i].m_penetrationNormal;
                }
            }

            const hknpBody& body = pnpWorld->getBodyUnchecked(arColObj.GetBodyId());
            const hknpMotion& motion = pnpWorld->getMotionUnchecked(body.m_motionId);

            hkVector4f velocityAtPoint;
            velocityAtPoint.setSub(hitPoint, motion.centerOfMassAndMassFactor);
            hkVector4f rotatedAngularVelocity;
            rotatedAngularVelocity._setRotatedDir(motion.orientation, motion.angularVelocity);
            velocityAtPoint.setCross(rotatedAngularVelocity, velocityAtPoint);
            velocityAtPoint.add(motion.linearVelocity);

            float velocityAlongNormal;
            float speed = velocityAtPoint.length3().getReal();
            if (speed > 1.1920929e-07f)
            {
                velocityAtPoint.normalize3();
                velocityAlongNormal = velocityAtPoint.dot3(penetrationNormal).getReal();
            }
            else
            {
                velocityAlongNormal = 0.0f;
            }
            velocityAlongNormal *= speed;

            float correctionScale = arColObj.GetMass() * (bhkRagdollPenetrationUtil_fDesiredVel.Float() - velocityAlongNormal);
            float impulseLimit = bhkRagdollPenetrationUtil_fImpulseLimit.Float();
            if (correctionScale > impulseLimit)
                correctionScale = impulseLimit;
            if (!(correctionScale >= -impulseLimit))
                correctionScale = -impulseLimit;

            hkVector4f correctionImpulse;
            correctionImpulse.setMul(penetrationNormal, hkSimdFloat32(correctionScale));
            arColObj.ApplyPointImpulseAt(correctionImpulse, hitPoint);
        }
    }
    else
    {
        if (arColObj.GetBody()->m_flags & 0x100)
        {
            arColObj.AccessWorld()->disableBodyFlags(arColObj.GetBodyId(), hknpCollisionFlags(0x100), (hknpWorld::RebuildCachesMode)0);
        }
    }
    return BSContainer::Continue;
}
}   // namespace ns_bhkRagdollPenetrationUtil_lambda_058319d3_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
