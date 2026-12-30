// Functions of bshavok/bhkCharacterRigidBody in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <stdint.h>
#include "havok_base.h"
#include "BSTArray.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "NiObject.h"
#include <emmintrin.h>
#include <new>
#include "shared/HkReferencedObject.h"
#include "shared/hkObj.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "BSTAlignedHeapArrayAllocatorBase.h"
#include "types/hknpEventType.h"

// @f4 0x141e1d3f0  bshavok/bhkCharacterRigidBody.cpp:105
namespace ns_hknpBSCharacterRigidBody_setWorld {
class hknpBSWorld;
struct hknpBSCharacterRigidBody;

class hknpWorld;
struct hknpBSCharacterRigidBody
{
    uint8_t pad0[0x20];
    void* m_world; // +0x20
    uint8_t pad28[0x80];
    unsigned char m_subscribedToWorld; // +0xa8
    void setWorld(hknpBSWorld* apArg2);
};

void* hknpBSCharacterRigidBody_removeWorldSubscriptions(hknpBSCharacterRigidBody*, void*);

static inline void HkAddReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal + 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
    }
}

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void hknpBSCharacterRigidBody::setWorld(hknpBSWorld* apWorld)
{
    if (m_world != apWorld)
    {
        if (m_world != 0)
        {
            if (m_subscribedToWorld != 0)
            {
                hknpBSCharacterRigidBody_removeWorldSubscriptions(this, apWorld);
            }
            HkRemoveReference(m_world);
        }
        m_world = apWorld;
        if (apWorld != 0)
        {
            HkAddReference(apWorld);
        }
    }
}
}   // namespace ns_hknpBSCharacterRigidBody_setWorld

// @f4 0x141e1e1a0  bshavok/bhkCharacterRigidBody.cpp:123
namespace ns_hknpBSCharacterRigidBody_addWorldSubscriptions {
uint64_t hkSignal2_subscribe_hknpStepInput_hknpBSCharacterRigidBody(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t hkSignal1_subscribe_hknpBSCharacterRigidBody(uint64_t, uint64_t, uint64_t, uint64_t);
uint64_t hknpWorld_getEventSignal_hknpBodyId(uint64_t, uint32_t, uint32_t);
uint64_t hkSignal2_subscribe_hknpBSCharacterRigidBody_hknpCharacterRigidBody(uint64_t, uint64_t, uint64_t, uint64_t);

extern unsigned char str_hknpCharacterRigidBody[];
extern unsigned char hknpCharacterRigidBody_onPreCollideSignal[];
extern unsigned char hknpCharacterRigidBody_onPostSolveSignal[];
extern unsigned char str_hknpBSCharacterRigidBody_manifold_proces[];
extern unsigned char hknpCharacterRigidBody_vcall_32[];

void hknpBSCharacterRigidBody_addWorldSubscriptions(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0xa8);
    if (value2 != 0) {
        return;
    }
    hkSignal2_subscribe_hknpStepInput_hknpBSCharacterRigidBody((value1 + 0x578), self, reinterpret_cast<uintptr_t>(hknpCharacterRigidBody_onPreCollideSignal), reinterpret_cast<uintptr_t>(str_hknpCharacterRigidBody));
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    hkSignal1_subscribe_hknpBSCharacterRigidBody((value4 + 0x590), self, reinterpret_cast<uintptr_t>(hknpCharacterRigidBody_onPostSolveSignal), reinterpret_cast<uintptr_t>(str_hknpCharacterRigidBody));
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    const uint64_t callResult3 = hknpWorld_getEventSignal_hknpBodyId(value7, hknpEventType::MANIFOLD_PROCESSED, value6);
    hkSignal2_subscribe_hknpBSCharacterRigidBody_hknpCharacterRigidBody(callResult3, self, reinterpret_cast<uintptr_t>(hknpCharacterRigidBody_vcall_32), reinterpret_cast<uintptr_t>(str_hknpBSCharacterRigidBody_manifold_proces));
    *reinterpret_cast<uint8_t*>(self + 0xa8) = 1;
    return;
}
}   // namespace ns_hknpBSCharacterRigidBody_addWorldSubscriptions

// @f4 0x141e1e240  bshavok/bhkCharacterRigidBody.cpp:135
uint64_t hkSignal_unsubscribeAll(uint64_t, uint64_t);
uint64_t hknpWorld_getEventSignal_hknpBodyId(uint64_t, uint32_t, uint32_t);

void hknpBSCharacterRigidBody_removeWorldSubscriptions(uint64_t self)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    if (value1 == 0) {
        return;
    }
    const uint8_t value2 = *reinterpret_cast<const uint8_t*>(self + 0xa8);
    if (value2 == 0) {
        return;
    }
    hkSignal_unsubscribeAll((value1 + 0x578), self);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    hkSignal_unsubscribeAll((value4 + 0x590), self);
    const uint32_t value6 = *reinterpret_cast<const uint32_t*>(self + 0x10);
    const uint64_t value7 = *reinterpret_cast<const uint64_t*>(self + 0x20);
    const uint64_t callResult3 = hknpWorld_getEventSignal_hknpBodyId(value7, hknpEventType::MANIFOLD_PROCESSED, value6);
    hkSignal_unsubscribeAll(callResult3, self);
    *reinterpret_cast<uint8_t*>(self + 0xa8) = 0;
    return;
}

// @f4 0x141e1e560  bshavok/bhkCharacterRigidBody.cpp:231
namespace ns_hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish {
template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
};
template<class T, class Allocator> class BSTArray : public BSTAlignedHeapArrayAllocatorBase, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    const T *begin() const { return empty() ? 0 : static_cast<const T *>(pBuffer); }
    const T *end() const { return empty() ? 0 : static_cast<const T *>(pBuffer) + size; }
};
class hkContactPoint {
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};
class hknpCharacterRigidBody {
public:
    void setLinearVelocity(const hkVector4f &, const hkSimdFloat32 &, hkBool);
};
class bhkCharacterController {
public:
    void HandleBumpedCharacter(bhkCharacterController &, const hkContactPoint &);
};
class bhkCharacterCollisionHandler {
public:
    virtual ~bhkCharacterCollisionHandler();
    virtual void HandleCharacterCollision(bhkCharacterController &, bhkCharacterController &) = 0;
};
extern bhkCharacterCollisionHandler *BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler;
extern const hkVector4f g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_3_m128_f32_0;

class hknpMaterial;
struct hknpManifold {
    int m_numPoints;
    float m_minimumDistance;
    hkVector4f m_normal, m_weldNormal;
    __declspec(align(16)) float m_distances[4];
    hkVector4f m_positions[4];
    hkVector4f m_gskPosition;
    unsigned char m_manifoldType, m_useIncreasedIterations, m_isNewSurface, m_isNewManifold;
    int m_numVerticesOfQuad;
    const hknpMaterial* m_materialB;
    unsigned m_shapeKeyA, m_shapeKeyB;
    void *m_collisionCache, *m_collisionCacheInMainMemory;
    hkVector4f m_comAOffset, m_comBOffset, m_invInertiaAndMassFactorA, m_invInertiaAndMassFactorB;

    void init(const hkVector4f &normal, const hkVector4f &position, float distance) {
        hkVector4f *block = reinterpret_cast<hkVector4f *>(this);
        for (int i = sizeof(*this) / sizeof(*block) - 1; i >= 0; --i)
            *block++ = g_vectorfConstants_2_m128_f32_0;
        m_isNewSurface = m_isNewManifold = 1;
        m_shapeKeyA = m_shapeKeyB = ~0u;
        m_invInertiaAndMassFactorA = g_vectorfConstants_3_m128_f32_0;
        m_invInertiaAndMassFactorB = g_vectorfConstants_3_m128_f32_0;
        m_numPoints = 1;
        m_distances[0] = distance;
        m_distances[1] = distance;
        m_distances[2] = distance;
        m_distances[3] = distance;
        m_minimumDistance = distance;
        m_positions[0] = position;
        m_positions[1] = position;
        m_positions[2] = position;
        m_positions[3] = position;
        m_normal = normal;
    }
};
template <int N> struct hknpMxContactJacobianBase;
class hknpSolverData : public hkBaseObject {
public:
    struct SimpleMaterial {
        float m_friction, m_maxImpulse, m_fractionOfClippedImpulseToApply;
    };
    virtual void clear() = 0;
    virtual void addImmediateContactConstraint(hknpBodyId, hknpBodyId, const hknpManifold &,
        const hknpMaterial *, const hknpMaterial *, const SimpleMaterial &, hknpMxContactJacobianBase<1> **, int *) = 0;
};

class bhkCharRigidBodyManager {
public:
    typedef BSTAlignedHeapArrayAllocator<16>::Allocator Storage;
    struct SetCharRBLinVelCmd {
        hknpCharacterRigidBody *pCharRb;
        hkVector4f LinearVel;
        float TimeStep;
    };
    struct AddConstraintImmediateCmd {
        hkContactPoint ContactPoint;
        hknpSolverData *pSolverData;
        hknpBodyId BodyId, OtherBodyId;
        float MaterialFriction;
    };
    struct HandleBumpedCharacterCmd {
        hkContactPoint ContactPoint;
        bhkCharacterController *pMyController, *pOtherController;
    };
    struct ThreadLocalCharRBDeferredCmds {
        BSTArray<SetCharRBLinVelCmd, Storage> SetCharRBLinVelCmdA;
        BSTArray<AddConstraintImmediateCmd, Storage> AddConstraintImmCmdA;
        BSTArray<HandleBumpedCharacterCmd, Storage> HandleBumpedCharacterCmdA;
    };
};
class hknpBSCharacterRigidBody {
    typedef BSTArray<bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds,
        bhkCharRigidBodyManager::Storage> CommandArray;
public:
    static void BetweenPhysicsCollideAndSolve_Finish(const CommandArray *apDeferredCommandsA);
};

// src: PC_PDB_2019 0x141e1e560
void hknpBSCharacterRigidBody::BetweenPhysicsCollideAndSolve_Finish(const CommandArray *apDeferredCommandsA) {
    for (const auto &commands : *apDeferredCommandsA) {
        for (const auto &cmd : commands.SetCharRBLinVelCmdA)
            cmd.pCharRb->setLinearVelocity(cmd.LinearVel, hkSimdFloat32::fromFloat(cmd.TimeStep), false);
        for (const auto &cmd : commands.AddConstraintImmCmdA) {
            hknpSolverData::SimpleMaterial material = { cmd.MaterialFriction, 3.40282e38f, 1.0f };
            hknpManifold manifold;
            manifold.init(cmd.ContactPoint.m_separatingNormal, cmd.ContactPoint.m_position,
                cmd.ContactPoint.m_separatingNormal.getComponent<3>().getReal());
            cmd.pSolverData->addImmediateContactConstraint(cmd.BodyId, cmd.OtherBodyId, manifold,
                0, 0, material, 0, 0);
        }
        for (const auto &cmd : commands.HandleBumpedCharacterCmdA) {
            cmd.pMyController->HandleBumpedCharacter(*cmd.pOtherController, cmd.ContactPoint);
            if (BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler)
                BSTSingletonExplicit_pInstanceS_bhkCharacterCollisionHandler->HandleCharacterCollision(*cmd.pMyController, *cmd.pOtherController);
        }
    }
}
}   // namespace ns_hknpBSCharacterRigidBody_BetweenPhysicsCollideAndSolve_Finish

// @f4 0x141e1eae0  bshavok/bhkCharacterRigidBody.cpp:294
namespace ns_bhkCharacterRigidBody_AddContactConstraintImmediateMT {
extern const float real_3f800000;               // 1.0f, the "unclipped impulse" fraction
extern const unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];     // the allocator functor's vftable
extern const float real_7f7fffee;               // the largest usable impulse

// src: PDB 1.10.155
struct hknpBodyId
{
    unsigned int m_value;
};

// src: PDB 1.10.155
struct hkContactPoint
{
    hkVector4f m_position;
    hkVector4f m_separatingNormal;              // w holds the distance
};




// src: PDB 1.10.155
struct hknpCharacterRigidBody
{
    struct ContactPointInfo
    {
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        unsigned int m_characterShapeKey;
        unsigned int m_otherBodyShapeKey;
        unsigned char m_contactType;
        unsigned char m_debugWasOtherBodyRemoved;
    };
};

// src: PDB 1.10.155
class hknpSolverData
{
public:
    struct SimpleMaterial
    {
        float m_friction;
        float m_maxImpulse;
        float m_fractionOfClippedImpulseToApply;
    };

    virtual void dtr_hkBaseObject();
    virtual void firstVirtualTableFunction();
    virtual void clear();
    virtual void addImmediateContactConstraint(hknpBodyId aBodyId, hknpBodyId aOtherBodyId,
        const hknpManifold* apManifold, const void* apMaterialA, const void* apMaterialB,
        const SimpleMaterial* apSimpleMaterial, void** appJacobian, int* apiNumJacobians);
};

namespace bhkCharRigidBodyManager
{
    // One deferred character contact: the contact point, the solver to hand it to, both bodies and
    // the friction the character sees.  src: PDB 1.10.155
    struct __declspec(align(16)) AddConstraintImmediateCmd
    {
        hkContactPoint ContactPoint;
        hknpSolverData* pSolverData;
        hknpBodyId BodyId;
        hknpBodyId OtherBodyId;
        float MaterialFriction;
    };

    // The command queue of one thread; the allocator is the array's own heap block.
    // src: PDB 1.10.155
    struct AddConstraintImmediateCmdArray : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase
    {
    };

    struct SetCharRBLinVelCmdArray : BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator, BSTArrayBase
    {
    };

    struct ThreadLocalCharRBDeferredCmds
    {
        SetCharRBLinVelCmdArray SetCharRBLinVelCmdA;
        AddConstraintImmediateCmdArray AddConstraintImmCmdA;
    };
}

// Only the member this function reads is named; the rest of the character body is opaque here.
// src: PDB 1.10.155
struct hknpBSCharacterRigidBody
{
    unsigned char m_characterRigidBody[0xB0];
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands;
};

class bhkCharacterRigidBody : public NiObject
{
public:
    void AddContactConstraintImmediateMT(const hknpCharacterRigidBody::ContactPointInfo& arContactPoint,
        hknpSolverData* apSolverData, hknpBodyId aBodyId);

    hkRefPtr<hkReferencedObject> spCharRigidObject;
};

// The allocator functor BSTArrayBase::AddUninitialized grows a block through: its vftable and the
// array's own heap allocator.
struct AddConstraintImmediateCmdFunctor
{
    const unsigned char* vftable;
    bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* allocator;

    AddConstraintImmediateCmdFunctor(bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* apAllocator)
        : vftable(BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable), allocator(apAllocator) {}
};

// Deferred path: the character runs inside the physics step, so the command goes into this thread's
// queue and the main thread adds it later.  Otherwise the constraint is added right away.
// src: PC_PDB_2019 0x141e1eae0
void bhkCharacterRigidBody::AddContactConstraintImmediateMT(
    const hknpCharacterRigidBody::ContactPointInfo& arContactPoint, hknpSolverData* apSolverData,
    hknpBodyId aBodyId)
{
    bhkCharRigidBodyManager::ThreadLocalCharRBDeferredCmds* pDeferredCommands =
        reinterpret_cast<hknpBSCharacterRigidBody*>(spCharRigidObject.val())->pDeferredCommands;

    if (pDeferredCommands != nullptr)
    {
        bhkCharRigidBodyManager::AddConstraintImmediateCmdArray* pCommands =
            &pDeferredCommands->AddConstraintImmCmdA;

        AddConstraintImmediateCmdFunctor functor(pCommands);

        bhkCharRigidBodyManager::AddConstraintImmediateCmd cmd;
        cmd.ContactPoint = arContactPoint.m_contactPoint;
        cmd.pSolverData = apSolverData;
        cmd.BodyId = aBodyId;
        cmd.OtherBodyId.m_value = arContactPoint.m_otherBodyId.m_value;   // Q14: read out of the contact point up front
        cmd.MaterialFriction = 0.0f;

        uint32_t index = pCommands->AddUninitialized(
            *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), pCommands->iAllocSize,
            sizeof(bhkCharRigidBodyManager::AddConstraintImmediateCmd));

        if (index != 0xFFFFFFFF)
        {
            bhkCharRigidBodyManager::AddConstraintImmediateCmd* pCmd =
                reinterpret_cast<bhkCharRigidBodyManager::AddConstraintImmediateCmd*>(pCommands->pBuffer) + index;

            if (pCmd != nullptr)
                *pCmd = cmd;
        }
    }
    else
    {
        hknpSolverData::SimpleMaterial material;
        hknpManifold manifold;

        const hkSimdFloat32 distance = hkSimdFloat32::fromFloat(
            arContactPoint.m_contactPoint.m_separatingNormal.m_quad.m128_f32[3]);

        hkVector4f distances;
        distances.setAll(distance);

        hkString::memClear16(&manifold, sizeof(manifold) / sizeof(hkQuadFloat32));

        manifold.m_invInertiaAndMassFactorB = g_vectorfConstants[HK_QUADREAL_1];
        manifold.m_minimumDistance = distance;

        distances.store<4, HK_IO_SIMD_ALIGNED>(manifold.m_distances);
        manifold.m_positions[0] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[1] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[2] = arContactPoint.m_contactPoint.m_position;
        manifold.m_positions[3] = arContactPoint.m_contactPoint.m_position;
        manifold.m_normal = arContactPoint.m_contactPoint.m_separatingNormal;

        manifold.m_invInertiaAndMassFactorA.setZero();
        manifold.m_isNewSurface = 1;
        manifold.m_isNewManifold = 1;

        material.m_maxImpulse = real_7f7fffee;
        material.m_fractionOfClippedImpulseToApply = real_3f800000;

        manifold.m_shapeKeyA = 0xFFFFFFFF;
        manifold.m_shapeKeyB = 0xFFFFFFFF;
        manifold.m_numPoints = 1;
        material.m_friction = 0.0f;

        apSolverData->addImmediateContactConstraint(aBodyId, arContactPoint.m_otherBodyId, &manifold,
            nullptr, nullptr, &material, nullptr, nullptr);
    }
}
}   // namespace ns_bhkCharacterRigidBody_AddContactConstraintImmediateMT

// @f4 0x141e1eca0  bshavok/bhkCharacterRigidBody.cpp:29
namespace ns_CloneCritLock {
extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" unsigned long CloneCrit;
extern "C" volatile long CloneCrit_uiLockCount;

extern "C" void CloneCritLock()
{
    unsigned long tid = GetCurrentThreadId();
    if (CloneCrit == tid) {
        _InterlockedIncrement(&CloneCrit_uiLockCount);
        return;
    }
    unsigned int spin = 0;
    long one = 1;
    while (_InterlockedCompareExchange(&CloneCrit_uiLockCount, one, 0) != 0) {
        unsigned long ms;
        if (spin < 0x2710U) {
            ++spin;
            ms = 0;
        } else {
            ms = 1;
        }
        Sleep(ms);
    }
    CloneCrit = tid;
    _mm_mfence();
}
}   // namespace ns_CloneCritLock

// @f4 0x141e1efa0  bscore/BSTArray.inl:1352
namespace ns_BSTArray_ConstructItems_bhkCharRigidBodyManager {

class hknpCharacterRigidBody;

template <uint32_t ALIGN>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator
    {
    public:
        void* pBuffer;              // 0x00
        uint32_t uiBufferSize;      // 0x08
    };
};

class bhkCharRigidBodyManager
{
public:
    struct SetCharRBLinVelCmd
    {
        hknpCharacterRigidBody* pCharRb;    // 0x00
        hkVector4f LinearVel;               // 0x10
        float TimeStep;                     // 0x20
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
private:
    template <class U>
    void ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0);
};

// src: PC_PDB_2019 0x141e1efa0
template <class T, class Allocator>
template <class U>
void BSTArray<T, Allocator>::ConstructItems(uint32_t aiStartIndex, uint32_t aiCount, U aP0)
{
    T* ploc = (T*)this->pBuffer + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        new (ploc) T(aP0);
        ++ploc;
    }
}

template void BSTArray<bhkCharRigidBodyManager::SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::Allocator>::ConstructItems<const bhkCharRigidBodyManager::SetCharRBLinVelCmd&>(uint32_t, uint32_t, const bhkCharRigidBodyManager::SetCharRBLinVelCmd&);
}   // namespace ns_BSTArray_ConstructItems_bhkCharRigidBodyManager

// @f4 0x141e1f0f0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpBSCharacterRigidBody_hknpCharacterRigidBody {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char hkSlot_vftable[]; // hkSlot base-class vftable
extern unsigned char hkSignal2_MemberSlot_vftable_hknpBSCharacterRigidBody_hknpCharacterRigidBody[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal2_subscribe_hknpBSCharacterRigidBody_hknpCharacterRigidBody(void* owner, hkUptr object, hkUptr method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = method;
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable_hknpBSCharacterRigidBody_hknpCharacterRigidBody);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_hknpBSCharacterRigidBody_hknpCharacterRigidBody

// @f4 0x141e1f180  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal1_subscribe_hknpBSCharacterRigidBody {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char hkSlot_vftable[]; // hkSlot base-class vftable
extern unsigned char hkSignal1_MemberSlot_vftable_hknpBSCharacterRigidBody[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal1_subscribe_hknpBSCharacterRigidBody(void* owner, hkUptr object, hkUptr method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = method;
        p->m_vft = reinterpret_cast<void**>(hkSignal1_MemberSlot_vftable_hknpBSCharacterRigidBody);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal1_subscribe_hknpBSCharacterRigidBody

// @f4 0x141e1f210  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpStepInput_hknpBSCharacterRigidBody {
// G002 (havok): allocate-and-construct, 138 B. The thread-local memory-
// router heap allocates a 0x20-byte slot object; on success the object is
// built in place (base-class vft, fields from the owner slot and the two
// arguments, the owner keeps its low-bit tag) and gets its derived vft.
// Guard is written positive with per-branch returns (L350), the object
// pointer flows straight into every store (L320/L300), no integer re-copy.
// The member word is a volatile member so the two field stores keep their
// source order (a volatile member is a property of the type, R1510/L520).
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);
extern unsigned int hkMemoryRouter_s_memoryRouter;    // hkMemoryRouter::s_memoryRouter TLS index
extern unsigned char hkSlot_vftable[]; // hkSlot base-class vftable
extern unsigned char hkSignal2_MemberSlot_vftable_hknpStepInput_hknpBSCharacterRigidBody[]; // MemberSlot derived vftable (hknpWorldEx, signal 1)

typedef unsigned long long hkUptr;
typedef unsigned int hkUint32;


struct hkMemberSlotStub {
    void** m_vft;               // +0x00
    hkUptr m_objRef;            // +0x08
    hkUptr volatile m_member;   // +0x10
    hkUptr m_event;             // +0x18
};

void* hkSignal2_subscribe_hknpStepInput_hknpBSCharacterRigidBody(void* owner, hkUptr object, hkUptr method)
{
    hkMemoryAllocator* heap = *reinterpret_cast<hkMemoryAllocator**>(
        static_cast<char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter)) + 0x58);     // router.m_heap
    hkMemberSlotStub* p = static_cast<hkMemberSlotStub*>(heap->blockAlloc(0x20));
    hkUptr* tag = static_cast<hkUptr*>(owner);
    if (p != 0) {
        p->m_vft = reinterpret_cast<void**>(hkSlot_vftable);             // base ctor vft
        hkUptr objRef = *tag & ~static_cast<hkUptr>(3);                 // masked copy in own reg
        p->m_objRef = objRef;
        p->m_member = object;
        *tag = (static_cast<hkUint32>(*tag) & 3u) | reinterpret_cast<hkUptr>(p);
        p->m_event = method;
        p->m_vft = reinterpret_cast<void**>(hkSignal2_MemberSlot_vftable_hknpStepInput_hknpBSCharacterRigidBody);             // derived vft
        return p;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_hknpStepInput_hknpBSCharacterRigidBody

// @f4 0x141e1f410  bshavok/bhkCharacterRigidBody.h:49
// The rigid body, with the base fields and the initialised block.
struct Self
{
    void* volatile vtable;    // 0x00
    unsigned char pad08[0x28];
    __m128 axis;              // 0x30
    unsigned char pad40[0x40];
    void* field80;            // 0x80
    uint32_t field88;         // 0x88
    volatile uint32_t field8c; // 0x8c
    void* field90;            // 0x90
    uint32_t field98;         // 0x98
    volatile uint32_t field9c; // 0x9c
    void* volatile fielda0;   // 0xa0
    uint8_t fielda8;          // 0xa8
    unsigned char padA9[7];
    void* fieldb0;            // 0xb0
};

extern "C" void hknpCharacterRigidBody_ctor(void* self);
extern "C" void* hknpBSCharacterRigidBody_vftable;
extern "C" __m128 xmm_000000003f8000000000000000000000;

// Constructs the character rigid body.
extern "C" Self* hknpBSCharacterRigidBody_ctor(Self* self)
{
    hknpCharacterRigidBody_ctor(self);
    __m128 axis = xmm_000000003f8000000000000000000000;
    self->vtable = &hknpBSCharacterRigidBody_vftable;
    self->field8c = 0x80000000;
    self->field80 = 0;
    self->field88 = 0;
    self->field90 = 0;
    self->field98 = 0;
    self->field9c = 0x80000000;
    self->fielda0 = 0;
    __m128& dst = self->axis;
    dst = axis;
    self->fielda8 = 0;
    self->fieldb0 = 0;
    return self;
}

// @f4 0x141e1f500  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpBSCharacterRigidBody_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpBSCharacterRigidBody_hknpCharacterRigidBody()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpBSCharacterRigidBody_hknpCharacterRigidBody

// @f4 0x141e1f530  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_new_hknpBSCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal1_MemberSlot_operator_new_hknpBSCharacterRigidBody()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal1_MemberSlot_operator_new_hknpBSCharacterRigidBody

// @f4 0x141e1f560  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpStepInput_hknpBSCharacterRigidBody {
class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* Allocate(int32_t bytes);
};

struct ThreadMemoryRouter
{
    unsigned char scratchState[0x58];
    hkMemoryAllocator* heap;
};

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

void* hkSignal2_MemberSlot_operator_new_hknpStepInput_hknpBSCharacterRigidBody()
{
    ThreadMemoryRouter* router = static_cast<ThreadMemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    return router->heap->Allocate(32);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpStepInput_hknpBSCharacterRigidBody

// @f4 0x141e1f590  bshavok/bhkCharacterRigidBody.h:44
namespace ns_hknpBSCharacterRigidBody_operator_new {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)



class hkReferencedObject : public hkBaseObject
{
public:
    void operator delete(void* p, hk_size_t nbytes)
    {
        hkReferencedObject* b = static_cast<hkReferencedObject*>(p);
        hkMemoryRouter::getInstance().heap().blockFree(p, (b->getMemorySizeAndFlags() == 0xffff) ? static_cast<int>(nbytes) : b->getMemorySizeAndFlags());
    }
    virtual ~hkReferencedObject() {}
    int getMemorySizeAndFlags() const { return (m_memSizeAndRefCount >> 16) & 0xFFFF; }
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    hkUint32 m_memSizeAndRefCount;
};

// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSCharacterRigidBody_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSCharacterRigidBody_operator_new

// @f4 0x141e1f5c0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBSCharacterRigidBody_hknpCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpBSCharacterRigidBody_hknpCharacterRigidBody(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBSCharacterRigidBody_hknpCharacterRigidBody

// @f4 0x141e1f600  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal1_MemberSlot_operator_delete_hknpBSCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal1_MemberSlot_operator_delete_hknpBSCharacterRigidBody(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal1_MemberSlot_operator_delete_hknpBSCharacterRigidBody

// @f4 0x141e1f640  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpStepInput_hknpBSCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// operator delete of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void hkSignal2_MemberSlot_operator_delete_hknpStepInput_hknpBSCharacterRigidBody(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpStepInput_hknpBSCharacterRigidBody

// @f4 0x141e1f680  bshavok/bhkCharacterRigidBody.h:44
namespace ns_hknpBSCharacterRigidBody_operator_delete {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// hkReferencedObject::operator delete (HK_DECLARE_CLASS_ALLOCATOR, hkMemoryRouter.h), out of line
void hknpBSCharacterRigidBody_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hknpBSCharacterRigidBody_operator_delete

// @f4 0x141e1f788
namespace ns_hknpCharacterRigidBody_vcall_32 {
class hknpWorld;
struct hknpEventHandlerInput;
struct hknpEvent;

class hknpCharacterRigidBody
{
public:
    virtual ~hknpCharacterRigidBody();                                                     // 0x00
    virtual void Unk_08();                                                                 // 0x08
    virtual void getClassType();                                                                 // 0x10
    virtual void deleteThisReferencedObject();                                                                 // 0x18
    virtual void onCollisionDetected(const hknpEventHandlerInput& input, const hknpEvent& event);       // 0x20: handler of the event "manifold processed"
};

typedef void (hknpCharacterRigidBody::*EventHandler)(const hknpEventHandlerInput& input, const hknpEvent& event);

// hknpBSCharacterRigidBody::addWorldSubscriptions subscribes this handler to the event "manifold processed".
// A call through a pointer to a virtual member goes through a small function that the compiler makes for slot 4.
extern const EventHandler manifoldProcessedHandler = &hknpCharacterRigidBody::onCollisionDetected;
}   // namespace ns_hknpCharacterRigidBody_vcall_32

// @f4 0x141e1f790
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBSCharacterRigidBody_hknpCharacterRigidBody {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpBSCharacterRigidBody; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpBSCharacterRigidBody(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 32;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBSCharacterRigidBody_hknpCharacterRigidBody

// @f4 0x141e1f7d0
namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpBSCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal1_MemberSlot_scalar_deleting_dtor_hknpBSCharacterRigidBody(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal1_MemberSlot_scalar_deleting_dtor_hknpBSCharacterRigidBody

// @f4 0x141e1f810
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpStepInput_hknpBSCharacterRigidBody {
// Havok 2014.1 base types, written from the SDK headers (Common/Base: hkBaseTypes.h, hkBaseObject.h,
// hkReferencedObject.h/.inl, hkMemoryRouter.h, hkMemoryAllocator.h, hkThreadLocalData.h). Only what the game's
// code needs; offsets as in the x64 build.
typedef unsigned char hkUint8;
typedef unsigned short hkUint16;
typedef unsigned int hkUint32;
typedef unsigned long long hkUlong;
typedef unsigned long long hk_size_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);




extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter (TLS slot)




// a Havok base class with an inline virtual destructor (only its vtable matters here)
class hkSlot
{
public:
    virtual ~hkSlot() {}
};

// scalar deleting destructor of a class derived from hkSlot, with a fixed-size Havok class allocator
void* hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBSCharacterRigidBody(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpStepInput_hknpBSCharacterRigidBody

// @f4 0x141e1f850
namespace ns_hknpBSCharacterRigidBody_scalar_deleting_dtor {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpBSCharacterRigidBody_dtor(void* self);

struct hkMemoryAllocator {
    virtual void v0();
    virtual void blockAlloc();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    hkMemoryAllocator* alloc58;
};

hkObj* target(hkObj* self, uint32_t flags) {
    hknpBSCharacterRigidBody_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0xc0 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace ns_hknpBSCharacterRigidBody_scalar_deleting_dtor

// @f4 0x141e1f8b0  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_AddConstraintImmediateCmd {
struct Object;
struct AddConstraintImmediateCmd;
struct Object3;

struct Object
{
    void* m0;
    int m8;
    uint8_t padc[0x4];
    unsigned char m10;
};

struct AddConstraintImmediateCmd
{
    __m128 m0;
    __m128 m10;
    void* pSolverData;
    int BodyId_m_value;
    int OtherBodyId_m_value;
    int MaterialFriction;
};

struct Object3
{
    __m128 m0;
    __m128 m10;
    void* m20;
    int m28;
    int m2c;
    int m30;
};

struct StackObj20
{
    void* m0;
    void* m8;
};

extern unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_AddConstraintImmediateCmd(Object* apArg1, AddConstraintImmediateCmd* aValue)
{
    StackObj20 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m10, &tmp, value, 0x40);
    if (result != -1)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((uint64_t)result << 6));
        if (sub != 0)
        {
            sub->m0 = aValue->m0;
            sub->m10 = aValue->m10;
            sub->m20 = aValue->pSolverData;
            sub->m28 = aValue->BodyId_m_value;
            sub->m2c = aValue->OtherBodyId_m_value;
            sub->m30 = aValue->MaterialFriction;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_AddConstraintImmediateCmd

// @f4 0x141e1f940  bscore/BSTArray.inl:584
namespace ns_BSTArray_Add_SetCharRBLinVelCmd {
struct Object;
struct SetCharRBLinVelCmd;
struct Object3;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    uint32_t mpad; // +0xc
    unsigned char m10; // +0x10
};

struct SetCharRBLinVelCmd
{
    void* pCharRb; // +0x0
    __m128 m10; // +0x10
    int TimeStep; // +0x20
};

struct Object3
{
    void* m0; // +0x0
    __m128 m10; // +0x10
    int m20; // +0x20
};

struct StackObj20
{
    void* m0; // +0x0
    void* m8; // +0x8
};

extern unsigned char BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];
int BSTArrayBase_AddUninitialized(void*, void*, int, int);

int BSTArray_Add_SetCharRBLinVelCmd(Object* apArg1, SetCharRBLinVelCmd* aValue)
{
    StackObj20 tmp;
    int value = apArg1->m8;
    tmp.m8 = apArg1;
    tmp.m0 = BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    unsigned int result = BSTArrayBase_AddUninitialized(&apArg1->m10, &tmp, value, 0x30);
    if (result != -1)
    {
        Object3* sub = (Object3*)((uint8_t*)apArg1->m0 + ((uint64_t)result * 0x30));
        if (sub != 0)
        {
            sub->m0 = aValue->pCharRb;
            sub->m10 = aValue->m10;
            sub->m20 = aValue->TimeStep;
        }
    }
    return result;
}
}   // namespace ns_BSTArray_Add_SetCharRBLinVelCmd

// @f4 0x141e1f9b0  bscore/BSTArray.inl:731
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}

// @f4 0x141e1f9f0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_SetCharRBLinVelCmd {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize30(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x30);
}
}   // namespace ns_BSTArray_AddUninitialized_SetCharRBLinVelCmd

// @f4 0x141e1fa30  Havok/common/base/container/array/hkarray.inl:310
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_setSize {
// src: Havok (hkArrayBase<T>::_setSize for a 64-byte element with a constructor): reserves max(n, twice the
// capacity) through hkArrayUtil::_reserve when needed, constructs the new elements and sets the size to n. The
// element's constructor marks its two indices at +0x28 as unset (-1).



struct Element
{
    Element() : firstIndex(-1), secondIndex(-1) {}

    char unk00[0x28];
    int32_t firstIndex;    // 28
    int32_t secondIndex;   // 2c
    char unk30[0x40 - 0x30];
};

// src: Havok (hkArrayUtil::construct)
template <class T>
inline void Construct(T* p, int n)
{
    for (int i = 0; i < n; ++i)
        ::new ((void*)(p + i)) T();
}

// src: Havok (hkArrayBase<T>)
template <class T>
class LocalHkArrayBase
{
public:
    int getCapacity() const { return m_capacityAndFlags & 0x3fffffff; }
    void _setSize(hkMemoryAllocator& alloc, int n);

    T* m_data;                 // 00
    int m_size;                // 08
    int m_capacityAndFlags;    // 0c
};

// src: Havok (hkArrayUtil::_reserve)
hkResult hkArrayUtil_reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);

template <class T>
void LocalHkArrayBase<T>::_setSize(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n) {
        int capacity2 = 2 * getCapacity();
        int newCapacity = (n < capacity2) ? capacity2 : n;
        hkArrayUtil_reserve(alloc, this, newCapacity, sizeof(T));
    }
    Construct(m_data + m_size, n - m_size);
    m_size = n;
}

template class LocalHkArrayBase<Element>;
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_setSize

// @f4 0x141e1fb50  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpBSCharacterRigidBody_hknpCharacterRigidBody {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpBSCharacterRigidBody_hknpCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpBSCharacterRigidBody_hknpCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpBSCharacterRigidBody_hknpCharacterRigidBody

// @f4 0x141e1fb60  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal1_MemberSlot_call_hknpBSCharacterRigidBody {
struct Object
{
    void hkSignal1_MemberSlot_call_hknpBSCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal1_MemberSlot_call_hknpBSCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal1_MemberSlot_call_hknpBSCharacterRigidBody

// @f4 0x141e1fb70  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpStepInput_hknpBSCharacterRigidBody {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpStepInput_hknpBSCharacterRigidBody();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpStepInput_hknpBSCharacterRigidBody()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpStepInput_hknpBSCharacterRigidBody

// @f4 0x141e1fb80  Havok/common/base/container/array/hkarray.inl:99
namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_copy {
typedef uint8_t hkUint8;
typedef int8_t hkInt8;
typedef uint32_t hkUint32;





template<typename T>
class hkArrayBase
{
public:
    // Element-wise assignment of n objects.
    // src: PC_PDB_2019 0x141e1fb80
    static void copy(T* dst, const T* src, int n)
    {
        for (int i = 0; i < n; ++i)
        {
            dst[i] = src[i];
        }
    }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};




class hkContactPoint
{
public:
    hkVector4f m_position;
    hkVector4f m_separatingNormal;
};


class hknpCharacterRigidBody
{
public:
    enum ContactType
    {
    };

    struct ContactPointInfo
    {
        hkContactPoint m_contactPoint;
        hknpBodyId m_otherBodyId;
        float m_stickyFactor;
        hkUint32 m_characterShapeKey;
        hkUint32 m_otherBodyShapeKey;
        hkEnum<ContactType, hkUint8> m_contactType;
        hkDebugOnlyMember<hkBool> m_debugWasOtherBodyRemoved;
    };
};

template void hkArrayBase<hknpCharacterRigidBody::ContactPointInfo>::copy(hknpCharacterRigidBody::ContactPointInfo* dst, const hknpCharacterRigidBody::ContactPointInfo* src, int n);
}   // namespace ns_hkArrayBase_hknpCharacterRigidBody_ContactPointInfo_copy

// @f4 0x141e1fec0  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpBSCharacterRigidBody_hknpCharacterRigidBody(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x141e1fee0  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal1_MemberSlot_matchMethod_hknpBSCharacterRigidBody(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x141e1ff00  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpStepInput_hknpBSCharacterRigidBody(void* a, void* b, int c)
{
    if (c == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)b == value)
        {
            return 1;
        }
    }
    return 0;
}

// @f4 0x141e1ff20  Havok/common/base/container/array/hkarray.h:348
namespace ns_hkArray_setSize_hknpCharacterRigidBody {
class hkMemoryAllocator;


// Grows an array's storage to hold at least the given number of elements of the given size.
hkResult hkArrayUtil_reserve(hkMemoryAllocator& allocator, void* array, int numElements, int elementSize);

// The allocator the array takes its storage from.
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

// A 64-byte element whose two indices start out as "none".
struct ContactPointInfo {
    ContactPointInfo() : m_firstIndex(-1), m_secondIndex(-1) {}

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    int m_firstIndex;
    int m_secondIndex;
    uint64_t unk30;
    uint64_t unk38;
};

// Havok's array storage: the elements, their count, and the capacity with its flags.  src: Havok SDK naming
struct ElementArray {
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & static_cast<int>(CAPACITY_MASK); }

    // Constructs a run of elements in place.
    static void Construct(ContactPointInfo* elements, int count)
    {
        for (int i = 0; i < count; ++i) {
            new (&elements[i]) ContactPointInfo;
        }
    }

    void hkArray_setSize_hknpCharacterRigidBody(int newSize);

    ContactPointInfo* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// Sets the number of elements, growing the storage when needed (to at least double the capacity) and constructing
// every new element.
void ElementArray::hkArray_setSize_hknpCharacterRigidBody(int size)
{
    int capacity = getCapacity();
    if (capacity < size) {
        int doubled = 2 * capacity;
        int newCapacity = (size < doubled) ? doubled : size;
        hkArrayUtil_reserve(hkContainerHeapAllocator_s_alloc, this, newCapacity, sizeof(ContactPointInfo));
    }

    Construct(m_data + m_size, size - m_size);
    m_size = size;
}
}   // namespace ns_hkArray_setSize_hknpCharacterRigidBody

// @f4 0x142b14d50  bshavok/bhkCharacterRigidBody.cpp:22
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration bhkCharacterRigidBody_ms_RTTI;
extern TypeInfo NiObject_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the bhkCharacterRigidBody type by name.  src: STRING "bhkCharacterRigidBody"
void init_bhkCharacterRigidBody_ms_RTTI()
{
    NiRTTI_ctor(&bhkCharacterRigidBody_ms_RTTI, "bhkCharacterRigidBody", &NiObject_ms_RTTI);
}

// @f4 0x142b14d70  bshavok/bhkCharacterRigidBody.cpp:26
extern int CloneCrit_uiLockCount;

void init_CloneCrit()
{
    CloneCrit_uiLockCount = 0;
}

// @f4 0x142b14d80  bshavok/bhkconvert.h:58
namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterRigidBody {
extern float fHk2BSScaleSC_bhkCharacterRigidBody;
extern float fBS2HkScaleSC_bhkCharacterRigidBody;

// Derives one global setting from another at startup.
void init_bhkConvert_fBS2HkScaleSC_bhkCharacterRigidBody()
{
    fBS2HkScaleSC_bhkCharacterRigidBody = 1.0f / fHk2BSScaleSC_bhkCharacterRigidBody;
}
}   // namespace ns_init_bhkConvert_fBS2HkScaleSC_bhkCharacterRigidBody

// @f4 0x142b14da0  bshavok/bhkconvert.h:61
extern float fBS2HkScaleSC_bhkCharacterRigidBody;
extern float vBS2HkScaleSC_bhkCharacterRigidBody;
extern float vBS2HkScaleSC_m128_f32_1_bhkCharacterRigidBody;
extern float vBS2HkScaleSC_m128_f32_2_bhkCharacterRigidBody;

void init_bhkConvert_vBS2HkScaleSC_bhkCharacterRigidBody()
{
	vBS2HkScaleSC_bhkCharacterRigidBody = fBS2HkScaleSC_bhkCharacterRigidBody;
	vBS2HkScaleSC_m128_f32_1_bhkCharacterRigidBody = fBS2HkScaleSC_bhkCharacterRigidBody;
	vBS2HkScaleSC_m128_f32_2_bhkCharacterRigidBody = fBS2HkScaleSC_bhkCharacterRigidBody;
}
