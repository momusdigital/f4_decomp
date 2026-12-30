// Functions of bshavok/bhkWorld in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <intrin.h>
#include <new>
#include <string.h>
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>
#include <atomic>
#include "BSFixedString.h"
#include "BSReadWriteLock.h"
#include "BSTAlignedHeapArrayAllocator_16.h"
#include "BSTArray_inst.h"
#include "NiAVObject.h"
#include "NiExtraData.h"
#include "NiObject.h"
#include "NiPoint3A.h"
#include "NiRefObject.h"
#include "NiTransform.h"
#include "hkMultiMap.h"
#include "BSTArray.h"
#include <type_traits>
#include "MemoryManager.h"
#include <Windows.h>
#include <windows.h>
#include "shared/Batch.h"
#include "shared/Bucket.h"
#include "shared/Counts.h"
#include "shared/HkReferencedObject.h"
#include "shared/Less.h"
#include "shared/OwnedObject.h"
#include "shared/PoolEntry.h"
#include "shared/PoolOwner.h"
#include "shared/SavedContext.h"
#include "shared/SharedObject.h"
#include "shared/hknpThreadSafetyCheck.h"
#include "NiObjectNET.h"
#include "hknpCollisionTypes.h"
#include "shared/hknpApiCommand.h"
#include "shared/ScatterEntry.h"
#include "shared/hkPtrAndInt.h"
#include "shared/hkSlot.h"
#include "shared/hkSignal.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "fields/bhkNPCollisionObject.h"
#include "types/hkCommand.h"
#include "types/hkTask.h"
#include "types/hknpMotionIdBaseDiscriminant.h"
#include "types/NiNode.h"
#include "types/NiCollisionObject.h"
#include "types/NiIntegerExtraData.h"
#include "types/NiRTTI.h"
#include "types/bhkNPCollisionObject.h"
#include "types/hknpPhysicsSystem.h"
#include "types/hkbnpPhysicsInterface.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "shared/hknpMaterialIdDiscriminant.h"
#include "types/bhkTrapListener.h"
#include "types/hkRefCountedProperties.h"
#include "enums/BSContainer.h"
#include "enums/BSVisit.h"
#include "types/hknpEventType.h"

// @f4 0x141d6c650  bshavok/bhkWorld.cpp:3419
namespace ns_hclBSWorld_RemoveClothInstances {
struct PhysicsObject;

void BSReadWriteLock_LockForWrite(BSSpinLock* lock);
void BSReadWriteLock_UnlockWrite(BSSpinLock* lock);
void hclWorld_removeClothInstance(void* registry, PhysicsObject* object);

struct ObjectList
{
    PhysicsObject** objects;
    uint32_t capacity;
    uint32_t allocatorFlags;
    uint32_t count;

    PhysicsObject* const* Begin() const
    {
        return count == 0 ? 0 : objects;
    }

    PhysicsObject* const* End() const
    {
        return count == 0 ? 0 : objects + count;
    }
};

struct RegisteredObjects
{
    PhysicsObject** objects;
    int32_t count;
    uint32_t capacityAndFlags;
};

struct hclBSWorld
{
    const void* vtable;
    uint32_t m_memSizeAndRefCount;
    uint32_t unk0C;
    RegisteredObjects m_clothInstances;
    unsigned char pad20[0x80];
    BSSpinLock lock;
    void RemoveClothInstances(const ObjectList& objects);
};

struct LockContext
{
    BSSpinLock* lock;
};

struct CursorContext
{
    PhysicsObject* const* current;
};

void hclBSWorld::RemoveClothInstances(const ObjectList& arClothInstanceA)
{
    LockContext lockContext;
    CursorContext cursor;

    lockContext.lock = &lock;
    BSReadWriteLock_LockForWrite(lockContext.lock);

    cursor.current = arClothInstanceA.Begin();
    PhysicsObject* const* end = arClothInstanceA.End();
    for (; cursor.current != end; ++cursor.current)
    {
        PhysicsObject* object = *cursor.current;
        int32_t index = -1;
        for (int32_t scan = 0; scan < m_clothInstances.count; ++scan)
        {
            if (m_clothInstances.objects[scan] == object)
            {
                index = scan;
                break;
            }
        }
        if (index != -1)
        {
            hclWorld_removeClothInstance(this, object);
        }
    }

    if (lockContext.lock)
    {
        BSReadWriteLock_UnlockWrite(lockContext.lock);
    }
}
}   // namespace ns_hclBSWorld_RemoveClothInstances

// @f4 0x141d6c710  bshavok/bhkWorld.cpp:3433
namespace ns_hclBSWorld_GetReadLock {
class hclBSWorld;
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

extern "C" void hclBSWorld_GetReadLock(hclBSWorld* self, void** arReadLock)
{
    void* p = reinterpret_cast<uint8_t*>(self) + 0xA0;
    if (p != *arReadLock) {
        BSReadWriteLock_LockForRead(p);
        void* old = *arReadLock;
        if (old != nullptr) {
            BSReadWriteLock_UnlockRead(old);
        }
        *arReadLock = p;
    }
}
}   // namespace ns_hclBSWorld_GetReadLock

// @f4 0x141d6c760  bshavok/bhkWorld.cpp:3080
namespace ns_hknpBSWorld_DeferPhysicsCommands {
// Two per-thread flags that are switched together.
extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

// Sets both of the calling thread's flags to the given value.
void hknpBSWorld_DeferPhysicsCommands(bool aDefer)
{
    hknpBSWorld_ShouldDeferCmds = aDefer;
    bhkAutoWorldMark_UseEmptyMarks = aDefer;
}
}   // namespace ns_hknpBSWorld_DeferPhysicsCommands

// @f4 0x141d6c790  bshavok/bhkWorld.cpp:3067
namespace ns_hknpBSWorld_RegisterDeferredCommandThread {
// The per-thread busy flag.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;
// The per-thread registry index.  src: reasoned name
extern "C" __declspec(thread) int32_t DeferredPhysicsWorld_ThreadIdx;

// The global registry count.  src: reasoned name
extern "C" int32_t DeferredPhysicsWorld_CommandA_iSize;
// The registry's spin lock.  src: reasoned name
extern "C" BSSpinLock DeferredPhysicsWorld_ThreadRegisterationLock;
// The registry object.  src: reasoned name
extern "C" char DeferredPhysicsWorld_CommandA;

// Recursive spin lock acquire.  src: reasoned name
extern "C" void BSSpinLock_Lock(BSSpinLock* lock, uint32_t unused);
// Resizes the registry.  src: reasoned name
extern "C" void BSTArray_SetSize_DeferredPhysicsWorld(void* container, uint32_t count);

// The saved thread flag.  src: reasoned name
struct TlsState
{
    uint32_t m_saved;   // +0x00
};

// Releases one level of the recursive lock.  src: reasoned name
static __forceinline void Unlock(BSSpinLock* lock)
{
    uint32_t oldCount = lock->lockCount;
    uint32_t newCount = oldCount - 1;
    if (newCount == 0) {
        lock->owningThread = 0;
        _mm_mfence();
        _InterlockedCompareExchange((long*)&lock->lockCount, newCount, oldCount);
    } else {
        _InterlockedDecrement((long*)&lock->lockCount);
    }
}

// Registers the current thread's index in the global registry.  src: reasoned name
void hknpBSWorld_RegisterDeferredCommandThread()
{
    TlsState state;
    state.m_saved = etMemContextS;
    etMemContextS = 0x33;

    BSSpinLock* lock = &DeferredPhysicsWorld_ThreadRegisterationLock;
    BSSpinLock_Lock(lock, 0);

    int32_t index = DeferredPhysicsWorld_CommandA_iSize;
    DeferredPhysicsWorld_ThreadIdx = index;
    BSTArray_SetSize_DeferredPhysicsWorld(&DeferredPhysicsWorld_CommandA, index + 1);

    if (lock != NULL)
        Unlock(lock);

    etMemContextS = state.m_saved;
}
}   // namespace ns_hknpBSWorld_RegisterDeferredCommandThread

// @f4 0x141d6ced0  bshavok/bhkWorld.cpp:3166
namespace ns_hknpBSWorld_setBodyTransform {
extern __declspec(thread) char hknpBSWorld_ShouldDeferCmds;


class hknpActivationBehavior
{
public:
    enum Enum
    {
        ACTIVATE = 0,
        DEACTIVATE = 1
    };
};




class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};

class hknpWorld
{
public:
    void setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior);
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(hknpApiCommand const& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior);
};

// src: PC_PDB_2019 0x141d6ced0
void hknpBSWorld::setBodyTransform(hknpBodyId bodyId, hkTransformf const& transform, hknpActivationBehavior::Enum activationBehavior)
{
    if (!hknpBSWorld_ShouldDeferCmds)
    {
        hknpWorld::setBodyTransform(bodyId, transform, activationBehavior);
        return;
    }

    hknpApiCommand command;
    command.m_type = 0x0100;
    command.m_flags = 0x0006;
    command.m_size = 0x50;
    command.m_bodyId = bodyId;
    command.m_activationBehavior = activationBehavior;
    command.m_transform = transform;
    DeferredPhysicsWorld::AddCommand(command, this);
}
}   // namespace ns_hknpBSWorld_setBodyTransform

// @f4 0x141d6cf60  bshavok/bhkWorld.cpp:3174
namespace ns_hknpBSWorld_setBodyPosition {
// src: PC_PDB_2019 0x141d6cf60
// hknpBSWorld::setBodyPosition (BSHavok/bhkWorld.cpp): while the thread defers physics changes the move is queued
// as a set-body-position command, otherwise it goes straight to the world.



// src: PC_PDB_2019 (hknpActivationBehavior)
struct hknpActivationBehavior
{
    enum Enum
    {
        KEEP_DEACTIVATED,
        ACTIVATE,
        ACTIVATE_NEIGHBORS
    };
};

// src: PC_PDB_2019 (hknpWorld, reduced)
class hknpWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);
};

// src: PC_PDB_2019 (hknpBSWorld, reduced)
class hknpBSWorld : public hknpWorld
{
public:
    void setBodyPosition(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior);
};

// src: Havok (hkCommand header: padded size, filter bits, primary and secondary type)
class hkCommand
{
public:
    hkCommand(uint8_t primaryType, uint16_t secondaryType, uint16_t sizeInBytes)
    {
        m_filterBits = 0;
        m_primaryType = primaryType;
        m_secondaryType = secondaryType;
        m_sizePaddedTo16 = sizeInBytes;
    }

    uint16_t m_sizePaddedTo16;
    uint8_t m_filterBits;
    uint8_t m_primaryType;
    uint16_t m_secondaryType;
};

// src: Havok (hknpApiCommand: primary type 1)
class hknpApiCommand : public hkCommand
{
public:
    hknpApiCommand(uint16_t secondaryType, uint16_t sizeInBytes) : hkCommand(1, secondaryType, sizeInBytes) {}
};

// src: PC_PDB_2019 (hknpSetBodyPositionCommand)
struct hknpSetBodyPositionCommand : public hknpApiCommand
{
    hknpSetBodyPositionCommand(hknpBodyId bodyId, const hkVector4f& position, hknpActivationBehavior::Enum activationBehavior)
        : hknpApiCommand(7, sizeof(hknpSetBodyPositionCommand))
    {
        m_bodyId = bodyId;
        m_activation = activationBehavior;
        m_position.m_quad = position.m_quad;
    }

    hknpBodyId m_bodyId;
    hknpActivationBehavior::Enum m_activation;
    hkVector4f m_position;
};

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

// the thread queues physics changes instead of applying them
extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;

void hknpBSWorld::setBodyPosition(hknpBodyId bodyId, const hkVector4f& position,
                                  hknpActivationBehavior::Enum activationBehavior)
{
    if (!hknpBSWorld_ShouldDeferCmds)
        hknpWorld::setBodyPosition(bodyId, position, activationBehavior);
    else
        DeferredPhysicsWorld::AddCommand(hknpSetBodyPositionCommand(bodyId, position, activationBehavior), this);
}
}   // namespace ns_hknpBSWorld_setBodyPosition

// @f4 0x141d6cfd0  bshavok/bhkWorld.cpp:3182
namespace ns_hknpBSWorld_setBodyVelocity {

class hknpWorld
{
public:
    void setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity);
};

class hknpBSWorld;

class hknpApiCommand
{
public:
    unsigned short m_sizePaddedTo16;
    unsigned char m_filterBits;
    unsigned char m_primaryType;
    unsigned short m_secondaryType;
    hknpBodyId m_bodyId;
    __m128 m_linearVelocity;
    __m128 m_angularVelocity;
};

namespace DeferredPhysicsWorld
{
    void AddCommand(hknpApiCommand const& command, hknpBSWorld* world);
}

extern "C" __declspec(thread) unsigned char hknpBSWorld_ShouldDeferCmds;
extern "C" hkVector4f g_vectorfConstants_2_m128_f32_0;
extern "C" hkSimdFloat32 g_vectorfConstants_35_m128_f32_0;

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity);

protected:
    void deferActivationForPendingBody(hknpBodyId bodyId);
};

// src: PC_PDB_2019 0x141d6cfd0
void hknpBSWorld::setBodyVelocity(hknpBodyId bodyId, hkVector4f const& linearVelocity, hkVector4f const& angularVelocity)
{
    if (hknpBSWorld_ShouldDeferCmds == 0)
    {
        hknpWorld::setBodyVelocity(bodyId, linearVelocity, angularVelocity);
    }
    else
    {
        hknpApiCommand command;
        command.m_sizePaddedTo16 = 48;
        command.m_filterBits = 0;
        command.m_primaryType = 1;
        command.m_secondaryType = 9;
        command.m_bodyId = bodyId;
        command.m_linearVelocity = linearVelocity.m_quad;
        command.m_angularVelocity = angularVelocity.m_quad;
        DeferredPhysicsWorld::AddCommand(command, this);
    }

    if (!linearVelocity.allEqual<3>(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_35_m128_f32_0) ||
        !angularVelocity.allEqual<3>(g_vectorfConstants_2_m128_f32_0, g_vectorfConstants_35_m128_f32_0))
    {
        deferActivationForPendingBody(bodyId);
    }
}
}   // namespace ns_hknpBSWorld_setBodyVelocity

// @f4 0x141d6d0c0  bshavok/bhkWorld.cpp:3202
namespace ns_hknpBSWorld_setBodyLinearVelocity {
// Sets a physics body's linear velocity through the Havok world, then, unless the new velocity is zero within
// epsilon, defers the body's activation until it is no longer pending.
// Written after the Havok 2014.1.0 SDK headers (src: Havok 2014.1.0 SDK, hkVector4f.h/.inl, hkSseVector4.inl,
// hkSseVector4Comparison.inl, hkSseMathFuncs.inl, hkMathHeaderConstantDefinitions.h), SSE2 code paths; the constant
// table keeps its placeholder (g_vectorfConstants, src: PDB 1.10.155). From the PDB (src: PDB 1.10.155):
// hknpBSWorld with setBodyLinearVelocity and deferActivationForPendingBody (in a comment), hknpWorld's
// setBodyLinearVelocity (in a comment), hknpBodyId. The world types are private stand-ins.

typedef uint32_t hkUint32;           // src: Havok 2014.1.0 SDK, hkBaseTypes.h
typedef hkUint32 hkBool32;           // src: Havok 2014.1.0 SDK, hkBaseTypes.h
typedef __m128 hkQuadFloat32;        // src: Havok 2014.1.0 SDK (SSE)


extern const hkQuadFloat32 g_vectorfConstants_2[];   // g_vectorfConstants (src: PDB 1.10.155)




// src: Havok 2014.1.0 SDK, hkVector4f.h/.inl, hkSseVector4.inl, hkSseMathFuncs.inl
class hkVector4f
{
public:
    template <int vectorConstant>
    static const hkVector4f& getConstant() { return *(const hkVector4f*)(g_vectorfConstants_2 + vectorConstant); }

    static const hkVector4f& getZero() { return getConstant<HK_QUADREAL_0>(); }

    void setSub(const hkVector4f& v0, const hkVector4f& v1) { m_quad = _mm_sub_ps(v0.m_quad, v1.m_quad); }

    void setAbs(const hkVector4f& v)
    {
        m_quad = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(v.m_quad), 1), 1));
    }

    void setAll(const hkSimdFloat32& a) { m_quad = a.m_real; }

    const hkVector4fComparison lessEqual(const hkVector4f& a) const
    {
        hkVector4fComparison c;
        c.m_mask = _mm_cmple_ps(m_quad, a.m_quad);
        return c;
    }

    template <int N>
    hkBool32 allEqual(const hkVector4f& v, const hkSimdFloat32& epsilon) const;

    hkQuadFloat32 m_quad;
};

template <>
inline hkBool32 hkVector4f::allEqual<3>(const hkVector4f& v, const hkSimdFloat32& epsilon) const
{
    // non-euclidean, manhattan based
    hkVector4f t;
    t.setSub(*this, v);
    t.setAbs(t);
    hkVector4f epsilon_v;
    epsilon_v.setAll(epsilon);
    return t.lessEqual(epsilon_v).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
}


// src: PDB 1.10.155
class hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);   // hknpWorld::setBodyLinearVelocity
};

// src: PDB 1.10.155
class hknpBSWorld : public hknpWorld
{
public:
    void setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity);
    void hknpBSWorld_deferActivationForPendingBody(hknpBodyId bodyId);   // deferActivationForPendingBody
};

void hknpBSWorld::setBodyLinearVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity)
{
    hknpWorld::setBodyLinearVelocity(bodyId, linearVelocity);
    if (!linearVelocity.allEqual<3>(hkVector4f::getZero(), hkSimdFloat32::getConstant<HK_QUADREAL_EPS>()))
        hknpBSWorld_deferActivationForPendingBody(bodyId);
}
}   // namespace ns_hknpBSWorld_setBodyLinearVelocity

// @f4 0x141d6d120  bshavok/bhkWorld.cpp:3218
namespace ns_hknpBSWorld_setBodyAngularVelocity {
struct hknpBSWorld;
extern const __m128 g_vectorfConstants_2_m128_f32_0;
extern const __m128 g_vectorfConstants_35_m128_f32_0;

void hknpWorld_setBodyAngularVelocity(hknpBSWorld* controller, hknpBodyId body, const __m128& scale);
void hknpBSWorld_deferActivationForPendingBody(hknpBSWorld* controller, hknpBodyId body);

struct hknpBSWorld
{
    void hknpBSWorld_setBodyAngularVelocity(hknpBodyId body, const __m128& scale);
};

void hknpBSWorld::hknpBSWorld_setBodyAngularVelocity(hknpBodyId bodyId, const __m128& angularVelocity)
{
    hknpWorld_setBodyAngularVelocity(this, bodyId, angularVelocity);
    const __m128 difference = _mm_sub_ps(angularVelocity, g_vectorfConstants_2_m128_f32_0);
    const __m128i bits = _mm_castps_si128(difference);
    const __m128 absolute = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(bits, 1), 1));
    const int matchingAxes = _mm_movemask_ps(_mm_cmple_ps(absolute, g_vectorfConstants_35_m128_f32_0)) & 7;
    if (matchingAxes != 7)
        hknpBSWorld_deferActivationForPendingBody(this, bodyId);
}
}   // namespace ns_hknpBSWorld_setBodyAngularVelocity

// @f4 0x141d6d180  bshavok/bhkWorld.cpp:3234
namespace ns_hknpBSWorld_applyBodyLinearImpulse {
void hknpWorld_applyBodyLinearImpulse(void* object);
void hknpBSWorld_deferActivationForPendingBody(void* object, hknpBodyId value);

void hknpBSWorld_applyBodyLinearImpulse(void* object, hknpBodyId bodyId)
{
    hknpWorld_applyBodyLinearImpulse(object);
    hknpBSWorld_deferActivationForPendingBody(object, bodyId);
}
}   // namespace ns_hknpBSWorld_applyBodyLinearImpulse

// @f4 0x141d6d1b0  bshavok/bhkWorld.cpp:3241
namespace ns_hknpBSWorld_applyBodyAngularImpulse {
void hknpWorld_applyBodyAngularImpulse(void* object);
void hknpBSWorld_deferActivationForPendingBody(void* object, hknpBodyId value);

void hknpBSWorld_applyBodyAngularImpulse(void* object, hknpBodyId bodyId)
{
    hknpWorld_applyBodyAngularImpulse(object);
    hknpBSWorld_deferActivationForPendingBody(object, bodyId);
}
}   // namespace ns_hknpBSWorld_applyBodyAngularImpulse

// @f4 0x141d6d1e0  bshavok/bhkWorld.cpp:3248
namespace ns_hknpBSWorld_applyBodyImpulseAt {
void hknpWorld_applyBodyImpulseAt(void* object);
void hknpBSWorld_deferActivationForPendingBody(void* object, hknpBodyId value);

void hknpBSWorld_applyBodyImpulseAt(void* object, hknpBodyId bodyId)
{
    hknpWorld_applyBodyImpulseAt(object);
    hknpBSWorld_deferActivationForPendingBody(object, bodyId);
}
}   // namespace ns_hknpBSWorld_applyBodyImpulseAt

// @f4 0x141d6d210  bshavok/bhkWorld.cpp:3255
namespace ns_hknpBSWorld_applyHardKeyFrame {
extern __declspec(thread) char hknpBSWorld_ShouldDeferCmds;
extern const __m128 g_vectorfConstants_2_m128_f32_0;
extern const __m128 g_vectorfConstants_35_m128_f32_0;




class hknpWorld
{
public:
    void computeHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime, hkVector4f& angularVelocity, hkVector4f& linearVelocity) const;
    void setBodyVelocity(hknpBodyId bodyId, const hkVector4f& linearVelocity, const hkVector4f& angularVelocity);
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    hkVector4f m_angularVelocity;
    hkVector4f m_linearVelocity;
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime);

protected:
    void deferActivationForPendingBody(hknpBodyId bodyId);
};

static __forceinline bool isNearlyZero(const hkVector4f& v)
{
    __m128 diff = _mm_sub_ps(v.m_quad, g_vectorfConstants_2_m128_f32_0);
    diff = _mm_castsi128_ps(_mm_srli_epi32(_mm_slli_epi32(_mm_castps_si128(diff), 1), 1));
    __m128 cmp = _mm_cmple_ps(diff, g_vectorfConstants_35_m128_f32_0);
    return (_mm_movemask_ps(cmp) & 7) == 7;
}

// src: PC_PDB_2019 0x141d6d210
void hknpBSWorld::applyHardKeyFrame(hknpBodyId bodyId, const hkVector4f& targetPosition, const hkQuaternionf& targetOrientation, float deltaTime)
{
    hkVector4f linearVelocity;
    hkVector4f angularVelocity;
    computeHardKeyFrame(bodyId, targetPosition, targetOrientation, deltaTime, linearVelocity, angularVelocity);

    if (!hknpBSWorld_ShouldDeferCmds)
    {
        setBodyVelocity(bodyId, linearVelocity, angularVelocity);
    }
    else
    {
        hknpApiCommand command;
        __m128 av = linearVelocity.m_quad;
        __m128 lv = angularVelocity.m_quad;
        command.m_type = 0x0100;
        command.m_flags = 0x0009;
        command.m_size = 0x30;
        command.m_bodyId = bodyId;
        _mm_store_ps((float*)&command.m_angularVelocity, av);
        _mm_store_ps((float*)&command.m_linearVelocity, lv);
        DeferredPhysicsWorld::AddCommand(command, this);
    }

    if (!isNearlyZero(linearVelocity) || !isNearlyZero(angularVelocity))
    {
        deferActivationForPendingBody(bodyId);
    }
}
}   // namespace ns_hknpBSWorld_applyHardKeyFrame

// @f4 0x141d6d460  bshavok/bhkWorld.cpp:3289
namespace ns_hknpBSWorld_setBodyCollisionFilterInfo {
// hknpBSWorld_setBodyCollisionFilterInfo: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_setBodyCollisionFilterInfo. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void hknpWorld_setBodyCollisionFilterInfo(void* a_first, void* a_last, Less a_pred);

void hknpBSWorld_setBodyCollisionFilterInfo(void* a_first, void* bodyId, Less collisionFilterInfo)
{
    hknpWorld_setBodyCollisionFilterInfo(a_first, bodyId, collisionFilterInfo);
}
}   // namespace ns_hknpBSWorld_setBodyCollisionFilterInfo

// @f4 0x141d6d480  bshavok/bhkWorld.cpp:3294
namespace ns_hknpBSWorld_accessMotion {
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();
    void acquireWriteAccess();
    void releaseWriteAccess();
};

struct ReadAccessGuard
{
    ReadAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireReadAccess(); }
    ~ReadAccessGuard() throw() { m_check.releaseReadAccess(); }
    hknpThreadSafetyCheck& m_check;
};

struct WriteAccessGuard
{
    WriteAccessGuard(hknpThreadSafetyCheck& c) throw() : m_check(c) { m_check.acquireWriteAccess(); }
    ~WriteAccessGuard() throw() { m_check.releaseWriteAccess(); }
    hknpThreadSafetyCheck& m_check;
};




class hknpWorld
{
public:
    char pad00[0xe0];
    hkArray<hknpMotion> m_motions;          // 0xe0
    char pad0f0[0x690 - 0xf0];
    hknpThreadSafetyCheck m_threadSafetyCheck;  // 0x690

};

class hknpBSWorld : public hknpWorld
{
public:
    hknpMotion& accessMotion(hknpMotionId motionId);
};

// src: PC_PDB_2019 0x141d6d480
hknpMotion& hknpBSWorld::accessMotion(hknpMotionId motionId)
{
    hknpMotionId id = motionId;
    WriteAccessGuard writeCheck(m_threadSafetyCheck);
    {
        ReadAccessGuard readCheck(m_threadSafetyCheck);
    }
    return m_motions[id.value()];
}
}   // namespace ns_hknpBSWorld_accessMotion

// @f4 0x141d6d4f0  bshavok/bhkWorld.cpp:3299
namespace ns_hknpBSWorld_createMotion {
void hknpWorld_createMotion(void*, void*);

void* hknpBSWorld_createMotion(void* apArg1, void* apArg2)
{
    hknpWorld_createMotion(apArg1, apArg2);
    return apArg2;
}
}   // namespace ns_hknpBSWorld_createMotion

// @f4 0x141d6d510  bshavok/bhkWorld.cpp:3304
namespace ns_hknpBSWorld_setBodyMotion {
// hknpBSWorld_setBodyMotion: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_setBodyMotion. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void hknpWorld_setBodyMotion(void* a_first, void* a_last, Less a_pred);

void hknpBSWorld_setBodyMotion(void* a_first, void* bodyId, Less motionId)
{
    hknpWorld_setBodyMotion(a_first, bodyId, motionId);
}
}   // namespace ns_hknpBSWorld_setBodyMotion

// @f4 0x141d6d590  bshavok/bhkWorld.cpp:3314
namespace ns_hknpBSWorld_setBodyKeyframed {
extern __declspec(thread) char hknpBSWorld_ShouldDeferCmds;


class hknpThreadSafetyCheck
{
public:
    void acquireWriteAccess();
    void releaseWriteAccess();

    unsigned char m_padding00_40[0x40];
};

struct hknpWriteAccessGuard
{
    hknpThreadSafetyCheck& m_check;

    hknpWriteAccessGuard(hknpThreadSafetyCheck& check)
        : m_check(check)
    {
        m_check.acquireWriteAccess();
    }

    ~hknpWriteAccessGuard()
    {
        m_check.releaseWriteAccess();
    }
};

class hknpWorld
{
public:
    enum RebuildCachesMode
    {
        REBUILD_CACHES = 0,
        DONT_REBUILD_CACHES = 1
    };

    unsigned char m_padding00_690[0x690];
    hknpThreadSafetyCheck m_threadSafetyCheck;

    void setBodyMass(hknpBodyId bodyId, float mass);
};

class hknpApiCommand
{
public:
    unsigned short m_size;
    unsigned short m_type;
    unsigned short m_flags;
    unsigned short m_reserved;
    hknpBodyId m_bodyId;
    float m_mass;
};

class hknpBSWorld;

namespace DeferredPhysicsWorld
{
    void AddCommand(const hknpApiCommand& command, hknpBSWorld* world);
}

class hknpBSWorld : public hknpWorld
{
public:
    void setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior);
};

// src: PC_PDB_2019 0x141d6d590
void hknpBSWorld::setBodyKeyframed(hknpBodyId bodyId, hknpWorld::RebuildCachesMode cacheBehavior)
{
    if (!hknpBSWorld_ShouldDeferCmds)
    {
        m_threadSafetyCheck.acquireWriteAccess();
        setBodyMass(bodyId, 0.0f);
        m_threadSafetyCheck.releaseWriteAccess();
        return;
    }

    hknpApiCommand command;
    command.m_type = 0x0100;
    command.m_flags = 0x0012;
    command.m_size = 0x10;
    command.m_bodyId = bodyId;
    command.m_mass = 0.0f;
    DeferredPhysicsWorld::AddCommand(command, this);
}
}   // namespace ns_hknpBSWorld_setBodyKeyframed

// @f4 0x141d6d630  bshavok/bhkWorld.cpp:3326
namespace ns_hknpBSWorld_setBodyMass {
class hknpBSWorld;
// hknpBSWorld_setBodyMass: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_setBodyMass. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void hknpWorld_setBodyMass(void* a_first, void* a_last, Less a_pred);

void hknpBSWorld_setBodyMass(hknpBSWorld* a_first, void* bodyId, Less massOrNegativeDensity)
{
    hknpWorld_setBodyMass(a_first, bodyId, massOrNegativeDensity);
}
}   // namespace ns_hknpBSWorld_setBodyMass

// @f4 0x141d6d650  bshavok/bhkWorld.cpp:3372
namespace ns_hknpBSWorld_setScaledConvexShapeScale {
extern __declspec(thread) bool hknpBSWorld_ShouldDeferCmds;
struct hknpShapeType {
    enum Enum : int;
};
template <class T> class hkSignal1 {
public:
    void fire(T);
};
class hknpShapeSignals {
public:
    hkSignal1<unsigned char> uiUnknown00; // meaning unknown
};
class hknpShape : public hkReferencedObject {
public:
    virtual void deleteThisReferencedObject() const;
    enum ScaleMode : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(hkTransformf const&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();
    enum FlagsEnum : int;
    hkFlags<FlagsEnum, unsigned short> m_flags;
    unsigned char m_numShapeKeyBits;
    hkEnum<hknpCollisionDispatchType::Enum, unsigned char> m_dispatchType;
    float m_convexRadius;
    hkUint64 m_userData;
    hkRefCountedProperties* m_properties;
};
template <class T> class hkRelArray {
public:
    unsigned short uiUnknown00; // meaning unknown
    unsigned short uiUnknown02; // meaning unknown
};
class hknpConvexShape : public hknpShape {
public:
    __declspec(align(16)) hkRelArray<hkcdVertex> m_vertices;
};
class hknpDecoratorShape : public hknpShape {
public:
    __declspec(align(16)) const hknpConvexShape* uiUnknown30; // meaning unknown
};
class hknpScaledConvexShapeBase : public hknpDecoratorShape {
public:
    hkVector4f m_scale;
    hkVector4f m_translation;
};
class hknpScaledConvexShape : public hknpScaledConvexShapeBase {};
class hknpShapeUtil {
public:
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex* __restrict, int,
        hknpShape::ScaleMode, hkVector4f* __restrict, float* __restrict, hkVector4f* __restrict);
};
class hknpBSWorld {
public:
    void setScaledConvexShapeScale(hknpBodyId, hknpScaledConvexShape*, hkVector4f const&, hknpShape::ScaleMode);
};
class hknpApiCommand {
public:
    unsigned short uiUnknown00; // meaning unknown
    unsigned char uiUnknown02; // meaning unknown
    unsigned char uiUnknown03; // meaning unknown
    unsigned short uiUnknown04; // meaning unknown
    hknpBodyId uiUnknown08; // meaning unknown
};
namespace DeferredPhysicsWorld {
    void AddCommand(hknpApiCommand const&, hknpBSWorld*);
    struct hknpBSScaleConvexShapeCommand : hknpApiCommand {
        hkVector4f uiUnknown10; // meaning unknown
        hknpScaledConvexShape* uiUnknown20; // meaning unknown
        hknpShape::ScaleMode uiUnknown28; // meaning unknown
    };
}

// src: PC_PDB_2019 0x141d6d650
void hknpBSWorld::setScaledConvexShapeScale(hknpBodyId aBodyId, hknpScaledConvexShape* apScaledConvexShape,
    hkVector4f const& arScale, hknpShape::ScaleMode aMode)
{
    if (!hknpBSWorld_ShouldDeferCmds) {
        const hknpConvexShape* child = apScaledConvexShape->uiUnknown30;
        apScaledConvexShape->m_scale = arScale;
        apScaledConvexShape->m_convexRadius = child->m_convexRadius;
        const hkRelArray<hkcdVertex>& vertices = child->m_vertices;
        int count = vertices.uiUnknown00;
        const hkcdVertex* data = reinterpret_cast<const hkcdVertex*>(
            reinterpret_cast<const char*>(&vertices) + vertices.uiUnknown02);
        hknpShapeUtil::calcScalingParameters(child->getType(), data, count, aMode,
            &apScaledConvexShape->m_scale, &apScaledConvexShape->m_convexRadius, &apScaledConvexShape->m_translation);
        hkVector4f first;
        first.setBroadcast<0>(apScaledConvexShape->m_scale);
        const bool uniformScale = first.equal(apScaledConvexShape->m_scale).allAreSet<hkVector4ComparisonMask::MASK_XYZ>();
        apScaledConvexShape->m_scale.setInt24W(uniformScale);
        if (apScaledConvexShape->getMutationSignals())
            apScaledConvexShape->getMutationSignals()->uiUnknown00.fire(3);
    } else {
        DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand command;
        command.uiUnknown00 = sizeof(command);
        command.uiUnknown02 = 0;
        command.uiUnknown03 = 1;
        command.uiUnknown04 = 44;
        command.uiUnknown08 = aBodyId;
        command.uiUnknown10 = arScale;
        if (apScaledConvexShape)
            apScaledConvexShape->addReference();
        command.uiUnknown20 = apScaledConvexShape;
        command.uiUnknown28 = aMode;
        DeferredPhysicsWorld::AddCommand(command, this);
        if (command.uiUnknown20 && command.uiUnknown20->getMemorySizeAndFlags() != 0) {
            long* word = reinterpret_cast<long*>(reinterpret_cast<uint8_t*>(command.uiUnknown20) + 8);
            long oldVal;
            long newVal;
            do {
                oldVal = *word;
                newVal = (oldVal & 0xffff0000) | (((oldVal & 0xffff) - 1) & 0xffff);
            } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
            if ((newVal & 0xffff) == 0)
                command.uiUnknown20->deleteThisReferencedObject();
        }
    }
}
}   // namespace ns_hknpBSWorld_setScaledConvexShapeScale

// @f4 0x141d6d830  bshavok/bhkWorld.cpp:3331
namespace ns_hknpBSWorld_attachBodies {
class hknpBSWorld;
struct hknpBodyId;
struct Arg5
{
    uint32_t value;
};

uint32_t hknpWorld_attachBodies(void* a, void* b, void* c, void* d, Arg5 e);

uint32_t hknpBSWorld_attachBodies(void* a, void* targetBodyId, void* bodyIds, void* numIds, Arg5 updateMassProperties)
{
    return hknpWorld_attachBodies(a, targetBodyId, bodyIds, numIds, updateMassProperties);
}
}   // namespace ns_hknpBSWorld_attachBodies

// @f4 0x141d6d850  bshavok/bhkWorld.cpp:3336
void hknpWorld_detachBodies();

void hknpBSWorld_detachBodies(void)
{
    hknpWorld_detachBodies();
    return;
}

// @f4 0x141d6d860  bshavok/bhkWorld.cpp:3341
namespace ns_hknpBSWorld_rebuildBodyCollisionCaches {
// hknpBSWorld_rebuildBodyCollisionCaches: a sort entry point: passes the range and the (empty) comparison object on to hknpWorld_rebuildBodyCollisionCaches. The
// comparison object travels by value, which is why the call is not a tail jump.
// src: reasoned (the shape of a std::sort-style wrapper; name unknown)

void hknpWorld_rebuildBodyCollisionCaches(void* a_first, void* a_last, Less a_pred);

void hknpBSWorld_rebuildBodyCollisionCaches(void* a_first, void* bodyId, Less a_pred)
{
    hknpWorld_rebuildBodyCollisionCaches(a_first, bodyId, a_pred);
}
}   // namespace ns_hknpBSWorld_rebuildBodyCollisionCaches

// @f4 0x141d6d880  bshavok/bhkWorld.cpp:3346
void hknpWorld_getActionManager();

void hknpBSWorld_getActionManager(void)
{
    hknpWorld_getActionManager();
    return;
}

// @f4 0x141d6d890  bshavok/bhkWorld.cpp:3381
namespace ns_hknpBSWorld_markForWrite {
struct hknpBSWorld;

struct hknpBSWorld
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
    void markForWrite();
};

void BSReadWriteLock_LockForWrite(void*);

void hknpBSWorld::markForWrite()
{
    BSReadWriteLock_LockForWrite(&m6d8);
}
}   // namespace ns_hknpBSWorld_markForWrite

// @f4 0x141d6d8b0  bshavok/bhkWorld.cpp:3386
namespace ns_hknpBSWorld_unmarkForWrite {
struct hknpBSWorld;

struct hknpBSWorld
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
    void unmarkForWrite();
};

void BSReadWriteLock_UnlockWrite(void*);

void hknpBSWorld::unmarkForWrite()
{
    BSReadWriteLock_UnlockWrite(&m6d8);
}
}   // namespace ns_hknpBSWorld_unmarkForWrite

// @f4 0x141d6d8d0  bshavok/bhkWorld.cpp:3391
namespace ns_hknpBSWorld_markForRead {
struct hknpBSWorld;

struct hknpBSWorld
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
    void markForRead();
};

void BSReadWriteLock_LockForRead(void*);

void hknpBSWorld::markForRead()
{
    BSReadWriteLock_LockForRead(&m6d8);
}
}   // namespace ns_hknpBSWorld_markForRead

// @f4 0x141d6d8f0  bshavok/bhkWorld.cpp:3396
namespace ns_hknpBSWorld_unmarkForRead {
struct hknpBSWorld;

struct hknpBSWorld
{
    uint8_t pad0[0x6d8];
    unsigned char m6d8; // +0x6d8
    void unmarkForRead();
};

void BSReadWriteLock_UnlockRead(void*);

void hknpBSWorld::unmarkForRead()
{
    BSReadWriteLock_UnlockRead(&m6d8);
}
}   // namespace ns_hknpBSWorld_unmarkForRead

// @f4 0x141d6d910  bshavok/bhkWorld.cpp:2951
namespace ns_hknpBSWorld_registerForSignals {
class hknpWorld;
class hknpSolverData;
class hknpConstraintCinfo;


struct hknpConstraintId
{
    uint32_t value;
};

template <class EventArgument>
struct WorldSignal2
{
    uintptr_t taggedSlots;
};

struct ConstraintAddedSignal
{
    uintptr_t taggedSlots;
};

class hknpBSWorld
{
public:
    void registerForSignals();
    void activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData);
    void addBodyManageConstrainedActivation(hknpWorld* world, hknpBodyId body);
    void hknpBSWorld_addConstraintBodyMapEntry(hknpWorld* world, const hknpConstraintCinfo* info, hknpConstraintId constraint);
    void removeConstraintBodyMapEntry(hknpWorld* world, hknpConstraintId constraint);

private:
    enum SignalOffset
    {
        BodyAdded = 0x4d8,
        ConstraintAdded = 0x550,
        ConstraintRemoved = 0x558,
        PostCollide = 0x580
    };

    template <class SignalType>
    SignalType* SignalAt(SignalOffset offset)
    {
        return reinterpret_cast<SignalType*>(reinterpret_cast<char*>(this) + offset);
    }
};

typedef void (hknpBSWorld::*PostCollideHandler)(hknpWorld*, hknpSolverData*);
typedef void (hknpBSWorld::*BodyAddedHandler)(hknpWorld*, hknpBodyId);
typedef void (hknpBSWorld::*ConstraintAddedHandler)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);
typedef void (hknpBSWorld::*ConstraintRemovedHandler)(hknpWorld*, hknpConstraintId);

void hkSignal2_subscribe_hknpSolverData_hknpBSWorld(WorldSignal2<hknpSolverData*>* signal, hknpBSWorld* receiver, PostCollideHandler handler, const char* name);
void hkSignal2_subscribe_hknpBodyId_hknpBSWorld(WorldSignal2<hknpBodyId>* signal, hknpBSWorld* receiver, BodyAddedHandler handler, const char* name);
void hkSignal3_subscribe_hknpConstraintCinfo(ConstraintAddedSignal* signal, hknpBSWorld* receiver, ConstraintAddedHandler handler, const char* name);
void hkSignal2_subscribe_hkHandle_hknpBSWorld(WorldSignal2<hknpConstraintId>* signal, hknpBSWorld* receiver, ConstraintRemovedHandler handler, const char* name);

void hknpBSWorld::registerForSignals()
{
    hkSignal2_subscribe_hknpSolverData_hknpBSWorld(SignalAt<WorldSignal2<hknpSolverData*> >(PostCollide), this, &hknpBSWorld::activatePendingBodiesPostCollide,
                  "hknpBSWorld::activatePendingBodiesPostCollide");
    hkSignal2_subscribe_hknpBodyId_hknpBSWorld(SignalAt<WorldSignal2<hknpBodyId> >(BodyAdded), this, &hknpBSWorld::addBodyManageConstrainedActivation,
                  "hknpBSWorld::addBodyManageConstrainedActivation");
    hkSignal3_subscribe_hknpConstraintCinfo(SignalAt<ConstraintAddedSignal>(ConstraintAdded), this, &hknpBSWorld::hknpBSWorld_addConstraintBodyMapEntry,
                  "hknpBSWorld::addConstraintBodyMapEntry");
    hkSignal2_subscribe_hkHandle_hknpBSWorld(SignalAt<WorldSignal2<hknpConstraintId> >(ConstraintRemoved), this, &hknpBSWorld::removeConstraintBodyMapEntry,
                  "hknpBSWorld::removeConstraintBodyMapEntry");
}
}   // namespace ns_hknpBSWorld_registerForSignals

// @f4 0x141d6d9a0  bshavok/bhkWorld.cpp:2836
namespace ns_hknpBSWorld_deferActivationForPendingBody {
// Private stand-ins for Havok types the shared headers do not define yet.
struct hknpBodyId {
    int value;
};

struct hknpBody {
    char pad0[0x40];
    uint32_t flags;             // 0x40
    char pad1[0x28];
    int motionId;               // 0x6c
    char pad2[0x20];
};

struct BodyIdSet {
    char pad0[0x20];
    void* entries;              // 0x20
};

class hknpBSWorld {
protected:
    void deferActivationForPendingBody(hknpBodyId aBodyId);   // src: PC_PDB_2019 0x141d6d9a0

    int isBodyValid(int index);

    char pad0[0x20];
    hknpBody* bodies;           // 0x20
    char pad1[0x4];
    uint32_t bodyCapacityAndFlags;   // 0x2c
    char pad2[0x660];
    hknpThreadSafetyCheck threadSafetyCheck;   // 0x690
    char pad3[0x57];
    BodyIdSet activateBodyPostCollideSet;      // 0x6e8
    BSSpinLock activateBodyPostCollideLock;    // 0x710
};

struct BSCRC32Dummy;
void BSCRC32_GenerateCRC_2(uint32_t& crc, uint32_t data, uint32_t seed) throw();   // Q14
bool BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(BodyIdSet* set, void* entries, uint32_t hash, const hknpBodyId& key, const hknpBodyId& value, void* functor) throw();   // Q14: nothrow so no unwind frame
void BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy(BodyIdSet* set) throw();   // Q14

__forceinline int hknpBSWorld::isBodyValid(int index)
{
    threadSafetyCheck.acquireReadAccess();
    int valid = (index != 0x7fffffff && (uint32_t)index < (bodyCapacityAndFlags & 0x3fffffff) && (bodies[index].flags & 3)) ? 1 : 0;
    threadSafetyCheck.releaseReadAccess();
    return valid;
}

void hknpBSWorld::deferActivationForPendingBody(hknpBodyId aBodyId)
{
    const int index = aBodyId.value;
    threadSafetyCheck.acquireReadAccess();
    int hasMotion = (isBodyValid(index) && bodies[index].motionId + 1 != 0) ? 1 : 0;
    threadSafetyCheck.releaseReadAccess();
    if (hasMotion)
        return;

    const int64_t bodyIndex = aBodyId.value;
    threadSafetyCheck.acquireReadAccess();
    const hknpBody& body = bodies[bodyIndex];
    threadSafetyCheck.releaseReadAccess();
    const uint8_t bodyFlag = (uint8_t)(body.flags >> 18) & 1;
    if (!bodyFlag)
        return;

    BSAutoLock<BSSpinLock> lock(activateBodyPostCollideLock);
    BodyIdSet* set = &activateBodyPostCollideSet;
    uint32_t crc;
    BSCRC32_GenerateCRC_2(crc, aBodyId.value, 0);
    uint32_t hash = crc;
    char functor[1];
    while (!BSTScatterTableKernel_SetAt_hknpBodyId_BSTSetKeyValuePolicy_NoOpPreviousValueFunctor(set, set->entries, hash, aBodyId, aBodyId, functor))
        BSTScatterTableBase_Rehash_hknpBodyId_BSTSetKeyValuePolicy(set);
}
}   // namespace ns_hknpBSWorld_deferActivationForPendingBody

// @f4 0x141d6db40  bshavok/bhkWorld.cpp:2851
namespace ns_hknpBSWorld_activatePendingBodiesPostCollide {
// src: PC_PDB_2019 0x141d6db40
// hknpBSWorld::activatePendingBodiesPostCollide
//
// Activates the bodies the collide step left pending: the set of pending body ids is
// walked while the post-collide lock is held (the guard takes it and releases it), and
// the set is emptied afterwards.

class hknpWorld;
class hknpSolverData;


// The set walker and the scatter table's trivial element destructor, both compiled out of
// line in this build.
extern "C" void BSTScatterTableBase_ForEachImpl_lambda_6efd7864(const void* table, const void* shim);
extern "C" void BSTScatterTableKernel_NoOpFunctor_hknpBodyId_BSTSetKeyValuePolicy(const hknpBodyId& key, const hknpBodyId& value);

// One slot of the pending-body set: the id is both the key and the value of the set, and
// the chain link is null while the slot is unused.
struct BodyIdSetEntry {
    hknpBodyId m_id;      // 0x00
    void* m_next;         // 0x08
};

// The storage of BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy>.
class BodyIdSetTable {
public:
    template <class Functor>
    void ForEach(const Functor& functor) const {
        const Functor* pFunctor = &functor;
        BSTScatterTableBase_ForEachImpl_lambda_6efd7864(this, &pFunctor);
    }

    unsigned int m_size;          // 0x00
    unsigned int m_capacity;      // 0x04  slot count, a power of two
    unsigned int m_freeCount;     // 0x08  filled back up by a clear
    unsigned int m_probeLimit;    // 0x0c  restored to the capacity by a clear
    void* m_chainEnd;             // 0x10
    unsigned char m_pad18[8];     // 0x18
    BodyIdSetEntry* m_entries;    // 0x20  slot array
};

// A BSTSet<hknpBodyId, ...>: the hash policy object, then the scatter table.
class BodyIdSet {
public:
    template <class Functor>
    void ForEach(const Functor& functor) const {
        m_table.ForEach(functor);
    }

    unsigned __int64 m_hashSeed;  // 0x00
    BodyIdSetTable m_table;       // 0x08
};

// The part of the world the block world is built on. Only its size matters here; the
// per-body work happens in the out-of-line walker.
class hknpWorld {
public:
    unsigned char m_fields[0x6D0];
};

// The functor the walker hands every pending body id to; it carries the world whose
// bodies are activated.
struct ActivatePendingBody {
    hknpWorld* m_world;
};

class hknpBSWorld : public hknpWorld {
public:
    void activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData);

private:
    void* m_userData;                        // 0x6D0
    unsigned char m_worldLock[8];            // 0x6D8  BSReadWriteLock
    BodyIdSet ActivateBodyPostCollideSet;    // 0x6E0
    BSSpinLock ActivateBodyPostCollideLock;  // 0x710
};

void hknpBSWorld::activatePendingBodiesPostCollide(hknpWorld* world, hknpSolverData* solverData)
{
    BSAutoLock<BSSpinLock> lock(ActivateBodyPostCollideLock);
    ActivatePendingBody visitor = { this };
    ActivateBodyPostCollideSet.ForEach(visitor);

    BodyIdSetTable& table = ActivateBodyPostCollideSet.m_table;
    if (table.m_entries) {
        unsigned int remaining = table.m_capacity;
        BodyIdSetEntry* slot = table.m_entries;
        while (remaining != 0) {
            --remaining;
            if (slot->m_next) {
                BSTScatterTableKernel_NoOpFunctor_hknpBodyId_BSTSetKeyValuePolicy(slot->m_id, slot->m_id);
                slot->m_next = 0;
            }
            ++slot;
        }
    } else {
        table.m_capacity = 0;
    }
    table.m_freeCount = table.m_capacity;
    table.m_probeLimit = table.m_capacity;
}
}   // namespace ns_hknpBSWorld_activatePendingBodiesPostCollide

// @f4 0x141d6dfb0  bshavok/bhkWorld.cpp:2933
namespace ns_hknpBSWorld_addConstraintBodyMapEntry {
struct hknpConstraintCinfo
{
    uint8_t  unk00[8];
    uint32_t m_bodyA; // 0x08
    uint32_t m_bodyB; // 0x0c
};

void hkMultiMap_insert_uint(void* links, uint32_t from, uint32_t to);

// An 8-byte value passed by value (unused here).
struct Arg
{
    void* value;
};

struct hknpBSWorld
{
    void hknpBSWorld_addConstraintBodyMapEntry(Arg unused, const hknpConstraintCinfo* pair);

    uint8_t unk000[0x718];
    uint8_t links[8]; // 0x718
};

// Links the pair both ways.
void hknpBSWorld::hknpBSWorld_addConstraintBodyMapEntry(Arg unused, const hknpConstraintCinfo* apConstraintCinfo)
{
    hkMultiMap_insert_uint(links, apConstraintCinfo->m_bodyA, apConstraintCinfo->m_bodyB);
    hkMultiMap_insert_uint(links, apConstraintCinfo->m_bodyB, apConstraintCinfo->m_bodyA);
}
}   // namespace ns_hknpBSWorld_addConstraintBodyMapEntry

// @f4 0x141d6e000  bshavok/bhkWorld.cpp:2942
namespace ns_hknpBSWorld_removeConstraintBodyMapEntry {

typedef hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> hknpConstraintId;

struct hknpConstraint {
    unsigned int m_bodyIdA;
    unsigned int m_bodyIdB;
    uint64_t m_data[6];
};


class Dummy;

template <typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap {
public:
    typedef Dummy* Iterator;

    struct KeyValuePair {
        KEY key;
        VAL val;
    };

    void remove(Iterator it);

    __forceinline Iterator findKeyValue(KEY key, VAL val) const
    {
        for (unsigned int i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod) {
            const KeyValuePair& pair = m_elem[i];
            if (OPS::equal(pair.key, key) && pair.val == val) {
                return (Iterator)(uint64_t)i;
            }
        }
        return (Iterator)(int64_t)(m_hashMod + 1);
    }

    __forceinline bool isValid(Iterator it) const { return (int)(int64_t)it <= m_hashMod; }

    __forceinline void removeKeyValue(KEY key, VAL val)
    {
        Iterator it = findKeyValue(key, val);
        if (isValid(it)) {
            remove(it);
        }
    }

    KeyValuePair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class hknpWorld;

class hknpBSWorld {
public:
    void removeConstraintBodyMapEntry(hknpWorld* world, hknpConstraintId aConstraintId);

    const hknpConstraint& getConstraint(const hknpConstraintId& id)
    {
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.acquireReadAccess();
        m_threadSafetyCheck.releaseReadAccess();
        const hknpConstraint& constraint = m_constraints[id.value()];
        m_threadSafetyCheck.releaseReadAccess();
        return constraint;
    }

    uint64_t m_header[37];
    hknpConstraint* m_constraints;
    uint64_t m_managers[172];
    hknpThreadSafetyCheck m_threadSafetyCheck;
    uint64_t m_world[16];
    hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator> ConstrainedBodyFromBody;
};

// src: PC_PDB_2019 0x141d6e000
void hknpBSWorld::removeConstraintBodyMapEntry(hknpWorld*, hknpConstraintId aConstraintId)
{
    const hknpConstraint& constraint = getConstraint(aConstraintId);
    ConstrainedBodyFromBody.removeKeyValue(constraint.m_bodyIdA, constraint.m_bodyIdB);
    ConstrainedBodyFromBody.removeKeyValue(constraint.m_bodyIdB, constraint.m_bodyIdA);
}
}   // namespace ns_hknpBSWorld_removeConstraintBodyMapEntry

// @f4 0x141d6e130  bshavok/bhkWorld.cpp:531
namespace ns_BSClothJobs_Clear {

// A counted Havok pointer.  src: modding community (hkRefPtr)
struct hkRefPtr {
    ~hkRefPtr() { object->removeReference(); }

    hkReferencedObject* object;
};

struct ShapeEntry {
    uint8_t unk00[0x20];
    hkRefPtr shape;
    uint8_t unk28[0x18];
};

// A Havok array.  src: modding community (hkArray)
struct ShapeEntryArray {
    ShapeEntry* data;
    int32_t size;
    int32_t capacityAndFlags;
};

extern ShapeEntryArray BSClothJobs_ClothJobA;

// Releases every cached shape and empties the cache.
void BSClothJobs_Clear() {
    ShapeEntry* entry = BSClothJobs_ClothJobA.data;
    ShapeEntry* last = BSClothJobs_ClothJobA.data + BSClothJobs_ClothJobA.size;
    for (; entry != last; ++entry) {
        entry->~ShapeEntry();
    }
    BSClothJobs_ClothJobA.size = 0;
}
}   // namespace ns_BSClothJobs_Clear

// @f4 0x141d6e6a0  bshavok/bhkWorld.cpp:1631
namespace ns_bhkWorld_SetOrigin {
class bhkWorld;
extern "C" float fBS2HkScaleSC_bhkWorld;

struct Vector4
{
    float x;
    float y;
    float z;
    float w;
};

extern "C" void bhkWorld_SethkOrigin(void* object, Vector4* value);

void bhkWorld_SetOrigin(bhkWorld* object, Vector4* arOrigin)
{
    float scale = fBS2HkScaleSC_bhkWorld;
#ifdef __clang__
    // shiftBroadPhase reads this as an aligned hkVector4f.
    alignas(16)
#endif
    Vector4 hkno;
    hkno.x = scale * arOrigin->x;
    hkno.y = scale * arOrigin->y;
    hkno.z = scale * arOrigin->z;
    hkno.w = 0.0f;
    bhkWorld_SethkOrigin(object, &hkno);
}
}   // namespace ns_bhkWorld_SetOrigin

// @f4 0x141d6e6f0  bshavok/bhkWorld.cpp:1643
namespace ns_bhkWorld_GetOrigin {
extern __declspec(align(16)) unsigned char hkVector4fComparison_maskToComparison_4_bhkWorld[];
extern __declspec(align(16)) unsigned char hkVector4fComparison_maskToComparison_8_bhkWorld[];
extern __declspec(align(16)) unsigned char hkVector4fComparison_maskToComparison_16_bhkWorld[];
extern unsigned char fHk2BSScaleSC_bhkWorld[];

void bhkWorld_GetOrigin(__int64 self, __int64 arOrigin)
{
    __m128 v1001;
    float v1002;
    __m128 v1003;
    __m128 v1004;
    __m128 v1005;
    __m128 v1006;
    __m128 v1007;
    __m128 v1008;
    __m128 v1009;
    __m128 t5001;
    __m128 v1010;
    __m128 v1011;
    __m128 v1012;
    __m128 v1013;
    __m128 v1014;
    __m128 v1015;
    __m128 v1016;
    __m128 v1017;
    __m128 v1018;
    __m128 t5002;
    __m128 v1019;
    __m128 v1020;
    __m128 v1021;
    __m128 v1022;
    __m128 v1023;
    __m128 v1024;
    __m128 v1025;
    __m128 v1026;
    __m128 v1027;
    __m128 t5003;
    __m128 v1028;
    v1001 = (__m128)((__m128)(*(__m128*)hkVector4fComparison_maskToComparison_4_bhkWorld));
    v1002 = (float)((float)(*(float*)fHk2BSScaleSC_bhkWorld));
    v1003 = _mm_and_ps(v1001, *(__m128*)((char*)((__int64)(self)) + 80));
    v1004 = (__m128)(v1003);
    v1005 = _mm_shuffle_ps(v1004, v1003, (int)78);
    v1006 = _mm_or_ps(v1005, v1003);
    v1007 = (__m128)(v1006);
    v1008 = _mm_shuffle_ps(v1007, v1006, (int)177);
    v1009 = _mm_or_ps(v1008, v1006);
    t5001 = _mm_set_ss(v1002);
    v1010 = _mm_mul_ss(v1009, t5001);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(arOrigin)))), v1010);
    v1011 = (__m128)((__m128)(*(__m128*)hkVector4fComparison_maskToComparison_8_bhkWorld));
    v1012 = _mm_and_ps(v1011, *(__m128*)((char*)((__int64)(self)) + 80));
    v1013 = (__m128)(v1012);
    v1014 = _mm_shuffle_ps(v1013, v1012, (int)78);
    v1015 = _mm_or_ps(v1014, v1012);
    v1016 = (__m128)(v1015);
    v1017 = _mm_shuffle_ps(v1016, v1015, (int)177);
    v1018 = _mm_or_ps(v1017, v1015);
    t5002 = _mm_set_ss(v1002);
    v1019 = _mm_mul_ss(v1018, t5002);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(arOrigin)) + 4)), v1019);
    v1020 = (__m128)((__m128)(*(__m128*)hkVector4fComparison_maskToComparison_16_bhkWorld));
    std::atomic_signal_fence(std::memory_order_seq_cst); v1021 = _mm_and_ps(v1020, *(__m128*)((char*)((__int64)(self)) + 80));
    v1022 = (__m128)(v1021);
    v1023 = _mm_shuffle_ps(v1022, v1021, (int)78);
    v1024 = _mm_or_ps(v1023, v1021);
    v1025 = (__m128)(v1024);
    v1026 = _mm_shuffle_ps(v1025, v1024, (int)177);
    v1027 = _mm_or_ps(v1026, v1024);
    t5003 = _mm_set_ss(v1002);
    v1028 = _mm_mul_ss(v1027, t5003);
    _mm_store_ss((float*)((__int64)&*(float*)((char*)((__int64)(arOrigin)) + 8)), v1028);
    return;
}
}   // namespace ns_bhkWorld_GetOrigin

// @f4 0x141d6e780  bshavok/bhkWorld.cpp:1652
namespace ns_bhkWorld_SethkOrigin {
extern __declspec(thread) unsigned char bhkAutoWorldMark_UseEmptyMarks;
void hknpWorld_shiftBroadPhase(__int64, __int64, __int64, int);
void BSReadWriteLock_LockForWrite(__int64);
void BSReadWriteLock_UnlockRead(__int64);
void BSReadWriteLock_UnlockWrite(__int64);

__declspec(align(16)) struct Frame
{
    __int64 q[2];
};

float bhkWorld_SethkOrigin(__int64 self, __int64 arOrigin)
{
    Frame effectiveOrigin;
    __int64 v1007;
    unsigned int v1009;
    __int64 v1010;
    unsigned int v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1027;
    __int64 v1028;
    unsigned int v1029;
    __int64 v1030;
    __int64 v1044;
    __m128 v1071;
    float t5001;
    v1007 = (__int64)((__int64)(self));
    v1009 = (unsigned int)((int)5433);
    v1010 = (__int64)((__int64)(arOrigin));
    v1011 = (unsigned int)((int)1);
    if (bhkAutoWorldMark_UseEmptyMarks == 0) {
        if (v1007 == (__int64)0) goto LocalL;
        v1012 = (__int64)(*(__int64*)((char*)(v1007) + 96));
        if (v1012 == (__int64)0) goto LCopy;
        v1013 = (__int64)(v1012 + (__int64)1752);
        BSReadWriteLock_LockForWrite((__int64)(v1013));
        goto LCopy;
    }
    v1011 = (unsigned int)((int)2);
    LocalL:;
    v1012 = (unsigned int)((unsigned int)0);
    LCopy:;
    v1027 = (__int64)(*(__int64*)((char*)(v1007) + 96));
    v1028 = (__int64)((__int64)&effectiveOrigin);
    v1029 = (unsigned int)((unsigned int)0);
    v1030 = (__int64)(v1010);
    hknpWorld_shiftBroadPhase((__int64)(v1027), (__int64)(v1030), (__int64)(v1028), (int)((int)(v1029)));
    if (v1012 != (__int64)0) {
        v1044 = (__int64)(v1012 + (__int64)1752);
        if (v1011 == (unsigned int)0) {
            BSReadWriteLock_UnlockRead((__int64)(v1044));
            goto LType;
        }
        BSReadWriteLock_UnlockWrite((__int64)(v1044));
    }
    LType:;
    v1071 = (__m128)(*(__m128*)((char*)((__int64)&effectiveOrigin)));
    *(__m128*)((char*)(v1007) + 80) = (__m128)(v1071);
    t5001 = _mm_cvtss_f32(v1071);
    return (float)(t5001);
}
}   // namespace ns_bhkWorld_SethkOrigin

// @f4 0x141d6fe20  bshavok/bhkWorld.cpp:1359
namespace ns_bhkWorld_FinishClothStep {
void hclWorld_firePostSimulateCallback(void* target, float value);

class hclBSWorld;
struct bhkWorld {
    char unk000[0x148];
    hclBSWorld* spClothWorld;  // 148
    void FinishClothStep() const;
};

// src: reasoned; hclWorld_firePostSimulateCallback on the target with 0.016 (one 60 Hz frame), when there is one. Name unknown.
void bhkWorld::FinishClothStep() const
{
    void* target = spClothWorld;
    if (target) {
        hclWorld_firePostSimulateCallback(target, 0.016f);
    }
}
}   // namespace ns_bhkWorld_FinishClothStep

// @f4 0x141d705c0  bshavok/bhkWorld.cpp:1096
namespace ns_bhkWorld_GarbageCollectHavokThreadMemory {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" void* pmemSysS;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void bhkWorld_GarbageCollectHavokThreadMemory()
{
    if (pmemSysS == nullptr)
        return;
    void* value = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    if (value == nullptr)
        return;
    void* obj = pmemSysS;
    void** vtable = *reinterpret_cast<void***>(obj);
    reinterpret_cast<void (*)(void*, void*)>(vtable[0xC])(obj, value);
}
}   // namespace ns_bhkWorld_GarbageCollectHavokThreadMemory

// @f4 0x141d70600  bshavok/bhkWorld.cpp:1105
namespace ns_bhkWorld_GarbageCollectHavokMemory {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);

extern "C" void* pmemSysS;
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;

extern "C" void bhkWorld_GarbageCollectHavokMemory()
{
    if (pmemSysS == nullptr)
        return;
    void* value = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    if (value == nullptr)
        return;
    void** obj = reinterpret_cast<void**>(pmemSysS);
    void** vtable = reinterpret_cast<void**>(*obj);
    typedef void (*Func)(void*);
    Func func = reinterpret_cast<Func>(vtable[0x70 / 8]);
    func(obj);
}
}   // namespace ns_bhkWorld_GarbageCollectHavokMemory

// @f4 0x141d70a50  bshavok/bhkWorld.cpp:1866
namespace ns_bhkWorld_AddObjects {
class NiTimeController;
class bhkNPCollisionObject;
class bhkWorld;
struct bhkIAddToWorld;


class BSXFlags : public NiIntegerExtraData // src: PC_PDB_2019 0x141cadef0
{
public:
    static BSXFlags* Find(NiObjectNET* apObject); // src: PC_PDB_2019 0x141cadef0

    enum { Havok = 2 }; // src: modding community, BSX Havok flag
};

class hkTaskQueue;
class hkbnpPhysicsInterface;
class hknpBSWorld;
class hclBSWorld;
class bhkIWorldStepListener;
class bhkTrapListener;
class bhkCharProxyController;
class bhkCharRigidBodyController;

class hknpWorld // src: PC_PDB_2019 bhkWorld member type
{
public:
    enum AdditionMode : int;
};

// src: PC_PDB_2019 bhkWorld::CharProxyManager layout
class bhkCharProxyManager
{
    struct ThreadLocalCharRBDeferredCmds;
    struct DeferredHkObjectInteractionsCmd;
    struct HandleBumpedCharacterCmd;

public:
    virtual ~bhkCharProxyManager();
private:
    bhkWorld* pWorld;
    BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator> Controllers;
    BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> ThreadCommands;
    BSTArray<DeferredHkObjectInteractionsCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> InteractionCommands;
    BSTArray<HandleBumpedCharacterCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> BumpedCharacterCommands;
};

// src: PC_PDB_2019 bhkWorld::CharRigidBodyManager layout
class bhkCharRigidBodyManager
{
    struct ThreadLocalCharRBDeferredCmds;
    struct AddConstraintImmediateCmd;
    struct SetCharRBLinVelCmd;

public:
    virtual ~bhkCharRigidBodyManager();
private:
    bhkWorld* pWorld;
    BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator> Controllers;
    BSTArray<ThreadLocalCharRBDeferredCmds, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> ThreadCommands;
    BSTArray<AddConstraintImmediateCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> ConstraintCommands;
    BSTArray<SetCharRBLinVelCmd, BSTAlignedHeapArrayAllocator<16>::BSTAlignedHeapArrayAllocator_Allocator> VelocityCommands;
};

namespace bhkWorldNS
{
    enum OBJECTACTION // src: PDB 1.10.155
    {
        OA_ADD = 0,
    };

    union UDATA // src: PDB 1.10.155
    {
        unsigned int i;
        void* p;
    };

    struct ObjectRecData // src: PDB 1.10.155
    {
        bhkWorld* pWorld;
        OBJECTACTION eAction;
        UDATA uDataA[5];
        bool bRecurse;
    };

    typedef void (*POBJECTRECFUNC)(bhkNPCollisionObject*, ObjectRecData&);
}

extern bhkWorldNS::POBJECTRECFUNC bhkWorld_pRecFunctionA;

class bhkWorld : public NiObject // src: PC_PDB_2019 0x141d70a50
{
public:
    bool AddObjects(NiAVObject* apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce,
        const bhkIAddToWorld* apAddToWorld);
    static void DoObjectRec(NiAVObject* apObject, bhkWorldNS::ObjectRecData& arData,
        bhkWorldNS::POBJECTRECFUNC apFunc); // src: PC_PDB_2019 0x141d71b90

private:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
    bhkCharProxyManager CharProxyManager;
    bhkCharRigidBodyManager CharRigidBodyManager;
    hkRefPtr<hclBSWorld> spClothWorld;
    char* pClothStepBuffer;
    int iClothStepBufferSize;
    hknpWorld::AdditionMode eAdditionMode;
    bhkTrapListener* pTrapListener;
    float fOriginalTau;
    float fOriginalDamping;
    bool bGlobalWindActivated;
    bool bAdded;
    bool bEnabled;
};

// src: PC_PDB_2019 0x141d70a50
bool bhkWorld::AddObjects(NiAVObject* apObject, bool abRecurse, bool abNotify, unsigned int aiGroup, bool abForce,
    const bhkIAddToWorld* apAddToWorld)
{
    bool bRet = false;
    if (apObject) {
        // Q14: Keep the masked flag as an integer until the branch.
        int iFlags = BSXFlags::Havok;
        if (!abForce) {
            const BSXFlags* pFlags = BSXFlags::Find(apObject);
            iFlags = pFlags ? pFlags->m_iValue & BSXFlags::Havok : 0;
        }
        if (iFlags != 0) {
            bRet = true;
            bAdded = true;

            bhkWorldNS::ObjectRecData recData;
            recData.pWorld = this;
            recData.bRecurse = abRecurse;
            recData.eAction = bhkWorldNS::OA_ADD;
            recData.uDataA[0].i = abNotify ? 1u : 0u;
            if (!apObject->m_spCollisionObject) {
                recData.uDataA[0].i = 0;
            }
            recData.uDataA[1].i = aiGroup;
            recData.uDataA[2].i = 0;
            recData.uDataA[3].i = 1;
            recData.uDataA[4].p = const_cast<bhkIAddToWorld*>(apAddToWorld);

            bhkWorldNS::POBJECTRECFUNC pFunc = bhkWorld_pRecFunctionA;
            if (pFunc) {
                DoObjectRec(apObject, recData, pFunc);
            }
        }
    }
    return bRet;
}
}   // namespace ns_bhkWorld_AddObjects

// @f4 0x141d70d60  bshavok/bhkWorld.cpp:1918
namespace ns_bhkWorld_RemoveObjects {
class bhkNPCollisionObject;

class BSXFlags
{
public:
    static BSXFlags* Find(NiObjectNET* apObject);

    char m_pad0[0x18];
    int iFlags;
};

namespace bhkWorldNS
{
    struct ObjectRecData
    {
        void* pWorld;
        int iCount;
        char m_pad0c[0x38 - 0x0c];
        bool bRecurse;
    };
}

extern void (*bhkWorld_pRecFunctionA_1)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&);

class bhkWorld
{
public:
    static bool RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abForce);
    static void DoObjectRec(NiAVObject* apObject, bhkWorldNS::ObjectRecData& arData,
        void (*apFunc)(bhkNPCollisionObject*, bhkWorldNS::ObjectRecData&));
};

// src: PC_PDB_2019 0x141d70d60
bool bhkWorld::RemoveObjects(NiAVObject* apObject, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject)
    {
        int iRemove = 1;
        if (!abForce)
        {
            BSXFlags* pFlags = BSXFlags::Find(apObject);
            iRemove = pFlags ? pFlags->iFlags & 2 : 0;
        }
        if (iRemove)
        {
            bhkWorldNS::ObjectRecData recData;
            recData.pWorld = 0;
            recData.bRecurse = abRecurse;
            recData.iCount = 1;
            if (bhkWorld_pRecFunctionA_1)
                DoObjectRec(apObject, recData, bhkWorld_pRecFunctionA_1);
            bResult = abForce;
        }
    }
    return bResult;
}
}   // namespace ns_bhkWorld_RemoveObjects

// @f4 0x141d70df0  bshavok/bhkWorld.cpp:2116
namespace ns_bhkWorld_SetCollisionGroup {
class NiAVObject;
extern unsigned char bhkWorld_pRecFunctionA_6[];
uint64_t BSXFlags_Find();
void* bhkWorld_DoObjectRec(uint64_t, uint64_t, uint64_t);

struct Flags
{
    uint64_t m0;
    uint64_t m8;
    uint64_t m10;
    volatile uint32_t m18;
};

template<class T> inline T QLoad(const T& v) { return v; }

bool bhkWorld_SetCollisionGroup(NiAVObject* apObject, unsigned int aiGroup, bool abRecurse, bool abForce)
{
    struct { __int64 q[8]; } recData;
    bool result = false;
    if (apObject != nullptr)
    {
        if (abForce == 0)
        {
            Flags* pFlags = (Flags*)BSXFlags_Find();
            unsigned int af1 = (pFlags) ? (unsigned int)((QLoad(pFlags->m18)) & 2) : 0;
            if ((af1) == 0) goto done;
        }
        {
          __int64 zero;
          zero = (unsigned int)((unsigned int)0);
          *(__int64*)((char*)((__int64)&recData)) = (__int64)(zero);
          *(unsigned char*)((char*)((__int64)&recData) + 0x38) = (unsigned char)((unsigned char)(abRecurse));
          *(int*)((char*)((__int64)&recData) + 0x8) = (int)((int)6);
          *(int*)((char*)((__int64)&recData) + 0x10) = (int)((unsigned int)(aiGroup));
        }
        if (*(void**)bhkWorld_pRecFunctionA_6 != nullptr)
        {
            auto t1 = *(uint64_t*)bhkWorld_pRecFunctionA_6;
            bhkWorld_DoObjectRec((uint64_t)apObject, (uint64_t)&recData, t1);
        }
        result = true;
    }
done:
    return result;
}
}   // namespace ns_bhkWorld_SetCollisionGroup

// @f4 0x141d70e90  bshavok/bhkWorld.cpp:2081
namespace ns_bhkWorld_SetMotion {
// Reference: saved FNV creature_o2_variant.cpp conditional traversal-context callback; target gate tests state bit2 and uses a 64-byte context prefix.
struct Object;struct State {void* field0;void* field8;void* field10;unsigned flags;};extern State* BSXFlags_Find(Object*);
struct Context {Object* current;unsigned traversalFlags,fieldc;int value;unsigned field14;int option;unsigned field1c;void* field20;void* field28;void* field30;bool recurse;};
struct Callback;extern Callback* bhkWorld_pRecFunctionA_5;extern void bhkWorld_DoObjectRec(Object*,Context*,Callback*);
inline unsigned IsEnabled(Object* object){State* state=BSXFlags_Find(object);return state?(state->flags&2):0;}
bool bhkWorld_SetMotion(Object* apObject,int aeType,bool abRecurse,bool abForce,bool abAllowActivate){bool result=false;if(apObject && (abForce || IsEnabled(apObject))){Context recData;result=true;recData.current=0;recData.recurse=abRecurse;recData.traversalFlags=5;recData.value=aeType;recData.option=abAllowActivate;if(bhkWorld_pRecFunctionA_5)bhkWorld_DoObjectRec(apObject,&recData,bhkWorld_pRecFunctionA_5);}return result;}
}   // namespace ns_bhkWorld_SetMotion

// @f4 0x141d70f30  bshavok/bhkWorld.cpp:1949
namespace ns_bhkWorld_UpdatePosition {
class NiIntegerExtraData : public NiExtraData {
public:
    int value;
};
class BSXFlags : public NiIntegerExtraData {
public:
    enum { kHavok = 1 << 1 };
    static BSXFlags* Find(NiObjectNET* object);
    static int GetFlags(NiObjectNET* object, int mask)
    {
        const BSXFlags* extra = Find(object);
        return extra ? (extra->value & mask) : 0;
    }
};

class bhkWorld;
struct bhkIAddToWorld;
namespace bhkWorldNS {
    struct ObjectRecData {
        enum Operation { kUpdatePosition = 2 };
        bhkWorld* world;
        Operation operation;
        uintptr_t operationArguments[4];
        const bhkIAddToWorld* addFilter;
        bool recurse;
    };
    typedef void (*ObjectCallback)(bhkNPCollisionObject*, ObjectRecData&);
}

// Indexed by ObjectRecData::Operation.
extern "C" bhkWorldNS::ObjectCallback bhkWorld_pRecFunctionA[];

class bhkWorld {
public:
    static bool UpdatePosition(NiAVObject* object, bool recurse, bool skipFlagsCheck);
    static void DoObjectRec(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                            bhkWorldNS::ObjectCallback callback);
};

// src: PC_PDB_2019 0x141d70f30
bool bhkWorld::UpdatePosition(NiAVObject* apObject, bool abRecurse, bool abForce)
{
    bool updated = false;
    if (apObject && (abForce || BSXFlags::GetFlags(apObject, BSXFlags::kHavok))) {
        bhkWorldNS::ObjectRecData recData;
        recData.world = 0;
        recData.recurse = abRecurse;
        recData.operation = bhkWorldNS::ObjectRecData::kUpdatePosition;
        bhkWorldNS::ObjectCallback callback = bhkWorld_pRecFunctionA[recData.operation];
        if (callback)
            DoObjectRec(apObject, recData, callback);
        updated = true;
    }
    return updated;
}
}   // namespace ns_bhkWorld_UpdatePosition

// @f4 0x141d70fb0  bshavok/bhkWorld.cpp:1982
namespace ns_bhkWorld_Enable {
class BSXFlags {
public:
    uint8_t pad0[0x18];
    int m_iValue;

    static BSXFlags* Find(NiObjectNET* apObject);
    static int GetFlags(NiObjectNET* apObject) { BSXFlags* pFlags = Find(apObject); return pFlags ? pFlags->m_iValue : 0; }
    static bool HasHavok(NiObjectNET* apObject) { BSXFlags* pFlags = Find(apObject); return pFlags && (pFlags->m_iValue & 2); }
    static int GetHavok(NiObjectNET* apObject) { BSXFlags* pFlags = Find(apObject); return pFlags ? (pFlags->m_iValue & 2) : 0; }
};

struct Node;
struct WalkArg {
    void* pCallback;
    uint32_t uiType;
    uint32_t pad0c;
    uint32_t uiValue;
    uint8_t pad14[0x24];
    bool bRecurse;
    uint8_t pad39[7];
};

extern void* bhkWorld_pRecFunctionA_3;

void WalkTree(Node* apNode, WalkArg* apArg, void (*apCallback)(void*, WalkArg*));

class bhkWorld {
public:
    static bool Enable(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce);
};

// src: PC_PDB_2019 0x141d70fb0
bool bhkWorld::Enable(NiAVObject* apObject, bool abEnable, bool abRecurse, bool abForce)
{
    bool bResult = false;
    if (apObject && (abForce || BSXFlags::GetHavok(apObject)))
    {
        bResult = true;
        void (*pCallback)(void*, WalkArg*) = (void (*)(void*, WalkArg*))bhkWorld_pRecFunctionA_3;
        WalkArg recData;
        recData.pCallback = 0;
        recData.bRecurse = abRecurse;
        recData.uiType = 3;
        recData.uiValue = abEnable;
        if (pCallback)
            WalkTree((Node*)apObject, &recData, pCallback);
    }
    return bResult;
}
}   // namespace ns_bhkWorld_Enable

// @f4 0x141d71050  bshavok/bhkWorld.cpp:2015
namespace ns_bhkWorld_SetDismemberedLimb {
struct Localm48;

struct Localm48
{
	unsigned __int64 u0;
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	char pad14[0x24];
	unsigned char u38;
};

extern unsigned __int64 bhkWorld_pRecFunctionA_10;
void bhkWorld_DoObjectRec(unsigned __int64, void*, unsigned __int64);

unsigned char bhkWorld_SetDismemberedLimb(unsigned __int64 apObject, bool abTF, bool abRecurse)
{
	Localm48 recData;
	if (apObject)
	{
	recData.u38 = (unsigned char)abRecurse;
	unsigned __int64 v0 = bhkWorld_pRecFunctionA_10;
	recData.u0 = 0;
	recData.u8 = 0xa;
	recData.u10 = (unsigned char)abTF;
	if (v0)
	{
	bhkWorld_DoObjectRec(apObject, &recData, v0);
	}
	return 1;
	}
	return 0;
}
}   // namespace ns_bhkWorld_SetDismemberedLimb

// @f4 0x141d710a0  bshavok/bhkWorld.cpp:2042
namespace ns_bhkWorld_KillHavok {

class NiIntegerExtraData : public NiExtraData {
public:
    int value;
};
class BSXFlags : public NiIntegerExtraData {
public:
    enum { kHavok = 1 << 1 };
    static BSXFlags* Find(NiObjectNET* object);
    static int GetFlags(NiObjectNET* object, int mask)
    {
        const BSXFlags* extra = Find(object);
        return extra ? (extra->value & mask) : 0;
    }
};

namespace BSVisit { enum BSVisitControl { kContinue, kStop }; }
struct RemoveCollisionVisitor {
    BSVisit::BSVisitControl operator()(NiAVObject* object) const
    {
        object->SetCollisionObject(0);
        return BSVisit::kContinue;
    }
};
// Scene traversal specialized for removing each object's collision attachment.
extern "C" BSVisit::BSVisitControl BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9(NiAVObject* root, const RemoveCollisionVisitor& visitor);

class bhkWorld {
public:
    static bool KillHavok(NiAVObject* object, bool skipFlagsCheck);
};

// src: PC_PDB_2019 0x141d710a0
bool bhkWorld::KillHavok(NiAVObject* apObject, bool abForce)
{
    bool removed = false;
    if (apObject && (abForce || BSXFlags::GetFlags(apObject, BSXFlags::kHavok))) {
        removed = true;
        BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9(apObject, RemoveCollisionVisitor());
    }
    return removed;
}
}   // namespace ns_bhkWorld_KillHavok

// @f4 0x141d710f0  bshavok/bhkWorld.cpp:2539
namespace ns_bhkWorld_Activate {
// Reference: saved FNV missileprojectile_o2_variant.cpp conditional traversal callback; own task0916 context/gate helper. Target flag8 and separate callback independently checked.
struct Object;struct State {void* field0;void* field8;void* field10;unsigned flags;};extern State* BSXFlags_Find(Object*);
struct Context {Object* current;unsigned traversalFlags,fieldc;int value;unsigned field14;int option;unsigned field1c;void* field20;void* field28;void* field30;bool recurse;};
struct Callback;extern Callback* bhkWorld_pRecFunctionA_8;extern void bhkWorld_DoObjectRec(Object*,Context*,Callback*);
inline unsigned IsEnabled(Object* object){State* state=BSXFlags_Find(object);return state?(state->flags&2):0;}
bool bhkWorld_Activate(Object* apObject,bool abActivate,bool abRecurse,bool abForce){bool result=false;if(apObject && (abForce || IsEnabled(apObject))){Context recData;result=true;recData.current=0;recData.recurse=abRecurse;recData.traversalFlags=8;recData.value=abActivate;if(bhkWorld_pRecFunctionA_8)bhkWorld_DoObjectRec(apObject,&recData,bhkWorld_pRecFunctionA_8);}return result;}
}   // namespace ns_bhkWorld_Activate

// @f4 0x141d71190  bshavok/bhkWorld.cpp:2646
namespace ns_bhkWorld_IsActive {
class NiAVObject;
extern unsigned char bhkWorld_pRecFunctionA_7[];
uint64_t BSXFlags_Find();
void* bhkWorld_DoObjectRec(uint64_t, uint64_t, uint64_t);

struct Flags
{
    uint64_t m0; // +0x0
    uint64_t m8; // +0x8
    uint64_t m10; // +0x10
    volatile uint32_t m18; // +0x18
};

template<class T> inline T QLoad(const T& v) { return v; }

bool bhkWorld_IsActive(NiAVObject* apObject, bool abRecurse, bool abForce)
{
    struct { __int64 q[8]; } recData;
    bool result = false;
    if (apObject != nullptr)
    {
        if (abForce == 0)
        {
            Flags* pFlags = (Flags*)BSXFlags_Find();
            unsigned int af1 = (pFlags) ? (unsigned int)((QLoad(pFlags->m18)) & 2) : 0;
            if ((af1) == 0) goto done;
        }
        {
          __int64 zero;
          zero = (unsigned int)((unsigned int)0);
          *(unsigned char*)((char*)((__int64)&recData) + 0x38) = (unsigned char)((unsigned char)(abRecurse));
          *(__int64*)((char*)((__int64)&recData)) = (__int64)(zero);
          *(int*)((char*)((__int64)&recData) + 0x8) = (int)((int)7);
          *(int*)((char*)((__int64)&recData) + 0x10) = (int)((unsigned int)(zero));
        }
        if (*(void**)bhkWorld_pRecFunctionA_7 != nullptr)
        {
            auto t1 = *(uint64_t*)bhkWorld_pRecFunctionA_7;
            bhkWorld_DoObjectRec((uint64_t)apObject, (uint64_t)&recData, t1);
        }
        result = *(int*)((char*)((__int64)&recData) + 0x10) != 0;
    }
done:
    return result;
}
}   // namespace ns_bhkWorld_IsActive

// @f4 0x141d71220  bshavok/bhkWorld.cpp:2584
namespace ns_bhkWorld_EnableCollision {
// Reference: saved FNV missileprojectile_o2_variant.cpp conditional traversal callback; own tasks0916/0937 context/gate helpers. Target flag9 and separate callback independently checked.
struct Object;struct State {void* field0;void* field8;void* field10;unsigned flags;};extern State* BSXFlags_Find(Object*);
struct Context {Object* current;unsigned traversalFlags,fieldc;int value;unsigned field14;int option;unsigned field1c;void* field20;void* field28;void* field30;bool recurse;};
struct Callback;extern Callback* bhkWorld_pRecFunctionA_9;extern void bhkWorld_DoObjectRec(Object*,Context*,Callback*);
inline unsigned IsEnabled(Object* object){State* state=BSXFlags_Find(object);return state?(state->flags&2):0;}
bool bhkWorld_EnableCollision(Object* apObject,bool abEnable,bool abRecurse,bool abForce){bool result=false;if(apObject && (abForce || IsEnabled(apObject))){Context recData;result=true;recData.current=0;recData.recurse=abRecurse;recData.traversalFlags=9;recData.value=abEnable;if(bhkWorld_pRecFunctionA_9)bhkWorld_DoObjectRec(apObject,&recData,bhkWorld_pRecFunctionA_9);}return result;}
}   // namespace ns_bhkWorld_EnableCollision

// @f4 0x141d712c0  bshavok/bhkWorld.cpp:2142
namespace ns_bhkWorld_Init {
// Construction and teardown have no exception cleanup paths in this routine.
class hkTaskQueue : public hkReferencedObject {
  char queueState[0xe0 - sizeof(hkReferencedObject)];

public:
  hkTaskQueue(int) throw();
};
class hkThreadPool;
class hkBlockStreamAllocator;
class hknpWorld;
class hkbnpPhysicsInterface : public hkReferencedObject {
  char state[0xa0 - sizeof(hkReferencedObject)];

public:
  hkbnpPhysicsInterface(hknpWorld *, hkTaskQueue *, hkThreadPool *,
                        hkBlockStreamAllocator *) throw();
};
class hknpBSBroadPhaseConfig : public hkReferencedObject {
  char config[0x48 - sizeof(hkReferencedObject)];

public:
  hknpBSBroadPhaseConfig() throw();
};
struct hknpBodyQualityId
    : hkHandle<hkUint8, 0xff, struct hknpBodyQualityIdBaseDiscriminant> {
  hknpBodyQualityId(int id)
      : hkHandle<hkUint8, 0xff, hknpBodyQualityIdBaseDiscriminant>(id) {}
};

extern int hkString_memCmp(void const *buf1, void const *buf2, int n) throw();
class hknpBodyQuality {
public:
  enum FlagsEnum : unsigned;
  int m_priority;
  hkFlags<FlagsEnum, unsigned> m_supportedFlags, m_requestedFlags;
  float m_contactCachingRelativeMovementThreshold;
};
template <class T, class I, unsigned Mask> class hkPtrAndInt {
  hkUlong m_ptrAndInt;

public:
  T *getPtr() const { return reinterpret_cast<T *>(m_ptrAndInt & ~hkUlong(Mask)); }
  I getInt() const { return I(m_ptrAndInt & Mask); }
  void setPtr(T *p) { m_ptrAndInt = hkUlong(p) | getInt(); }
  void setInt(I value) { m_ptrAndInt = hkUlong(getPtr()) | value; }
};
struct hkSlot {
  virtual ~hkSlot();
  virtual void unsubscribe();
  hkPtrAndInt<hkSlot, unsigned, 3> m_next;
  void *m_object;
};
struct hkSignal {
  hkPtrAndInt<hkSlot, unsigned, 3> m_slots;
};
template <class T> struct hkSignal1 : hkSignal {
  struct Slot : hkSlot {
    virtual void fire(T);
  };
  __forceinline void fire(T id) {
    m_slots.setInt(1);
    hkPtrAndInt<hkSlot, unsigned, 3> *previous = &m_slots;
    hkSlot *slot = m_slots.getPtr();
    while (slot) {
      hkSlot *next = slot->m_next.getPtr();
      if (slot->m_next.getInt()) {
        delete slot;
        previous->setPtr(next);
      } else {
        static_cast<Slot *>(slot)->fire(id);
        if (slot->m_next.getInt()) {
          delete slot;
          previous->setPtr(next);
        } else
          previous = &slot->m_next;
      }
      slot = next;
    }
    m_slots.setInt(0);
  }
};

class hknpBodyQualityLibrary : public hkReferencedObject {
public:
  struct QualityModifiedSignal : hkSignal1<hknpBodyQualityId> {
  } m_qualityModifiedSignal;
  __declspec(align(16)) hknpBodyQuality m_qualities[32];
  hknpBodyQualityLibrary() throw();
  const hknpBodyQuality &getQuality(hknpBodyQualityId id) const {
    return m_qualities[id.value()];
  }
  __forceinline void updateQuality(hknpBodyQualityId id, const hknpBodyQuality &quality) {
    if (hkString_memCmp(&m_qualities[id.value()], &quality, sizeof(quality)) != 0) {
      m_qualities[id.value()] = quality;
      m_qualityModifiedSignal.fire(id);
    }
  }
};

struct hknpBodyQualityLibraryCinfo {
  float m_unitScale;
  hkBool m_enableWeldingForDefaultObjects, m_enableWeldingForCriticalObjects,
      m_enableContactCaching;
  hknpBodyQualityLibraryCinfo() throw();
};

struct hknpWorldCinfo {
  int m_bodyBufferCapacity;
  char buffers[0x2c];
  hkBlockStreamAllocator *m_persistentStreamAllocator;
  void *m_materialLibrary, *m_motionPropertiesLibrary;
  hkRefPtr<hknpBodyQualityLibrary> m_qualityLibrary;
  unsigned char m_simulationType;
  int m_numSplitterCells;
  hkVector4f m_gravity;
  hkBool m_enableContactCaching, m_mergeEventsBeforeDispatch;
  unsigned char m_leavingBroadPhaseBehavior;
  hkAabb m_broadPhaseAabb;
  hkRefPtr<hknpBSBroadPhaseConfig> m_broadPhaseConfig;
  hkRefPtr<hkReferencedObject> m_collisionFilter;
  hknpShapeTagCodec* m_shapeTagCodec;
  float m_collisionTolerance, m_relativeCollisionAccuracy;
  hkBool m_enableWeldingForDefaultObjects, m_enableWeldingForCriticalObjects;
  char solverSettings[42];
  float m_unitScale;
  char scaleSettings[16];
  hknpWorldCinfo() throw();
  ~hknpWorldCinfo() throw();
};

struct hknpMotionPropertiesId
    : hkHandle<hkUint16, 0xffff, struct hknpMotionPropertiesIdBaseDiscriminant> {
  explicit hknpMotionPropertiesId(int id)
      : hkHandle<hkUint16, 0xffff, hknpMotionPropertiesIdBaseDiscriminant>(id) {}
};
class __declspec(align(16)) hknpMotionProperties {
public:
  enum FlagsEnum : unsigned;
  unsigned m_isExclusive;
  hkFlags<FlagsEnum, unsigned> m_flags;
  char deactivationAndSolverSettings[56];
};
class hknpMotionPropertiesLibrary : public hkReferencedObject {
public:
  hkUlong m_entryAddedSignal, m_entryModifiedSignal, m_entryRemovedSignal;
  struct MotionEntries {
    hkArray<hknpMotionProperties> m_slots;
    const hknpMotionProperties &operator[](hknpMotionPropertiesId id) const {
      return m_slots[id.value()];
    }
  } m_entries;
};
class hknpThreadSafetyCheck {
public:
  char state[64];
};
class bhkMultithreadedSystem {
public:
  char state[48];
  hkThreadPool *pJobThreadPool;
};

class hknpBSWorld;
class hknpShapeTagCodec;
struct hknpEventSignal;
class bhkWorld;
extern void hknpBodyQualityLibrary_initialize(hknpBodyQualityLibrary *self,
                          struct hknpBodyQualityLibraryCinfo const &cinfo) throw();
extern void hknpWorld_setThreadSafetyAccessChecksEnabled(hknpWorld *self, bool enabled) throw();
extern void hknpWorld_setShapeTagCodec(hknpWorld *self, class hknpShapeTagCodec *shapeTagCodec) throw();
extern void *hkSignal2_subscribe_hknpBodyManager(void *self, void *method, char const *name) throw();
extern void *hkSignal2_subscribe_hknpMotionManager(void *self, void *method, char const *name) throw();
extern void *hkSignal2_subscribe_hknpConstraintManager(void *self, void *method, char const *name) throw();
extern struct hknpEventSignal &hknpWorld_getEventSignal(hknpWorld *self, int eventType) throw();
extern void *hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(void *self, void *method, char const *name) throw();
extern void hknpBSWorld_registerForSignals(hknpBSWorld *self) throw();
// The caller passes the Boolean result to AcquireMTResources without setting up arguments.
extern bool bhkVisualDebugger_QIsActive() throw();
extern void bhkMultithreadedSystem_AcquireMTResources(bhkMultithreadedSystem *self, bool abLargerSPUBufferSize) throw();
extern void hknpThreadSafetyCheck_acquireReadAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpThreadSafetyCheck_releaseReadAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpThreadSafetyCheck_acquireWriteAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpThreadSafetyCheck_releaseWriteAccess(hknpThreadSafetyCheck *self) throw();
extern void hknpMotionPropertiesLibrary_updateEntry(hknpMotionPropertiesLibrary *self,
                          struct hknpMotionPropertiesId id,
                          class hknpMotionProperties const &motionProperties) throw();
extern void bhkVisualDebugger_AddWorld(class bhkWorld &arWorld) throw();

class __declspec(align(16)) hknpWorld : public hkReferencedObject {
public:
  char managers[0x4c0 - sizeof(hkReferencedObject)];
  char bodyBufferFull[0x30], motionBufferFull[0x50], constraintBufferFull[0x90];
  hkRefPtr<hknpMotionPropertiesLibrary> m_motionPropertiesLibrary;
  char dispatchState[0xb8];
  hknpThreadSafetyCheck m_threadSafetyCheck;
  hknpWorld(const hknpWorldCinfo &) throw();
  struct ReadAccess {
    hknpThreadSafetyCheck &check;
    ReadAccess(hknpThreadSafetyCheck &c) : check(c) { hknpThreadSafetyCheck_acquireReadAccess(&check); }
    ~ReadAccess() { hknpThreadSafetyCheck_releaseReadAccess(&check); }
  };
  hknpMotionPropertiesLibrary *getMotionPropertiesLibrary() {
    ReadAccess read(m_threadSafetyCheck);
    hknpMotionPropertiesLibrary *lib = m_motionPropertiesLibrary;
    return lib;
  }
  hknpMotionPropertiesLibrary *accessMotionPropertiesLibrary() {
    hknpThreadSafetyCheck_acquireWriteAccess(&m_threadSafetyCheck);
    hknpThreadSafetyCheck_acquireReadAccess(&m_threadSafetyCheck);
    hknpThreadSafetyCheck_releaseReadAccess(&m_threadSafetyCheck);
    hknpMotionPropertiesLibrary *lib = m_motionPropertiesLibrary;
    hknpThreadSafetyCheck_releaseWriteAccess(&m_threadSafetyCheck);
    return lib;
  }
};

// The constructor returns the lock address. The caller reads the full state
// through that address because the lock word is volatile.
extern volatile BSReadWriteLock &BSReadWriteLock_ctor(BSReadWriteLock *self) throw();
// The map constructor takes the address of the embedded map.
extern void hkMultiMap_ctor_uint(hkMultiMap<unsigned, unsigned> *self) throw();
extern char BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy;
struct BSTScatterTableDefaultHashPolicy;
template <class Key, class HashPolicy> class BSTSet {
public:
  void *allocator;
  unsigned state, capacity, freeCount, freeIndex;
  const void *sentinel;
  void *heapState, *entries;
  void initialize() {
    capacity = 0;
    freeCount = 0;
    freeIndex = 0;
    sentinel = &BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy;
    entries = 0;
  }
};
class hknpBSWorld : public hknpWorld {
public:
  void *m_userData;
  BSReadWriteLock WorldLock;
  BSTSet<hknpBodyId, BSTScatterTableDefaultHashPolicy> ActivateBodyPostCollideSet;
  BSSpinLock ActivateBodyPostCollideLock;
  hkMultiMap<unsigned, unsigned> ConstrainedBodyFromBody;
  virtual ~hknpBSWorld();
  hknpBSWorld(const hknpWorldCinfo &info) throw() : hknpWorld(info) {
    BSReadWriteLock_ctor(&WorldLock);
    ActivateBodyPostCollideSet.initialize();
    ActivateBodyPostCollideLock.owningThread = 0;
    ActivateBodyPostCollideLock.lockCount = 0;
    // The volatile count requires a read of the initialized lock.
    ActivateBodyPostCollideLock;
    hkMultiMap_ctor_uint(&ConstrainedBodyFromBody);
    m_userData = 0;
  }
};

class bhkWorld {
public:
  virtual ~bhkWorld();
  unsigned refCount;
  hkRefPtr<hkTaskQueue> spTaskQueue;
  char StepListenerA[24];
  hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
  char managerLocks[24];
  // Init never accesses Origin. Its vector alignment makes Clang insert
  // extra padding after the vptr in this reduced class.
  char Origin[16];
  hkRefPtr<hknpBSWorld> spWorldNP;
  // No exception cleanup runs during world construction.
  virtual void Init(const hknpWorldCinfo &) throw();
};
static_assert(offsetof(bhkWorld, spTaskQueue) == 0x10, "task queue offset");
static_assert(offsetof(bhkWorld, spBehaviorInterface) == 0x30, "behavior offset");
static_assert(offsetof(bhkWorld, spWorldNP) == 0x60, "physics world offset");

extern __declspec(thread) unsigned etMemContextS;
extern hkBlockStreamAllocator *pPersistentStreamAlloc, *pStepLocalAlloc;
extern hkReferencedObject *BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
extern hkRefPtr<hknpBodyQualityLibrary> spBodyQualityLibrary;
extern float fGravitySC;
extern hkBool bEnableContactCaching_uValue_str;
extern hknpBodyQualityId CharacterRigidBodyQualityId;
extern bool bEnableThreadSafetyChecks_uValue_str;
extern hknpShapeTagCodec *BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec;
extern bhkMultithreadedSystem *BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern void onBodyBufferFullSignal(), onMotionBufferFullSignal(), onConstarintBufferFullSignal(), onBreakableConstraintForceExceeded();
struct hkError {
  virtual ~hkError();
  virtual void begin();
  virtual void end();
  virtual void enter();
  virtual void leave();
  virtual void enable(unsigned, bool);
};
extern hkError *hkSingleton_hkError_s_instance;
struct MemoryContext {
  unsigned previous;
  MemoryContext() : previous(etMemContextS) { etMemContextS = 0x33; }
  ~MemoryContext() { etMemContextS = previous; }
};

// src: PC_PDB_2019 0x141d712c0
void bhkWorld::Init(const hknpWorldCinfo &arhknpWInfo) throw() {
  MemoryContext context;
  hknpWorldCinfo npCinfo;
  npCinfo.m_broadPhaseAabb = arhknpWInfo.m_broadPhaseAabb;
  npCinfo.m_simulationType = 1;
  npCinfo.m_persistentStreamAllocator = pPersistentStreamAlloc;
  npCinfo.m_bodyBufferCapacity = 0x5000;
  npCinfo.m_gravity.set(0.f, 0.f, fGravitySC, 0.f);
  npCinfo.m_collisionFilter = BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
  npCinfo.m_enableContactCaching = bEnableContactCaching_uValue_str;
  npCinfo.m_leavingBroadPhaseBehavior = arhknpWInfo.m_leavingBroadPhaseBehavior;
  npCinfo.m_broadPhaseConfig.setAndDontIncrementRefCount(new hknpBSBroadPhaseConfig);

  if (!spBodyQualityLibrary.val()) {
    spBodyQualityLibrary.setAndDontIncrementRefCount(new hknpBodyQualityLibrary);
    hknpBodyQualityLibraryCinfo bqtCinfo;
    bqtCinfo.m_unitScale = npCinfo.m_unitScale;
    bqtCinfo.m_enableContactCaching = npCinfo.m_enableContactCaching;
    bqtCinfo.m_enableWeldingForDefaultObjects = npCinfo.m_enableWeldingForDefaultObjects;
    bqtCinfo.m_enableWeldingForCriticalObjects = npCinfo.m_enableWeldingForCriticalObjects;
    hknpBodyQualityLibrary_initialize(spBodyQualityLibrary, bqtCinfo);
    hknpBodyQualityLibrary *library = spBodyQualityLibrary;
    hknpBodyQuality quality = library->getQuality(9);
    quality.m_requestedFlags.orWith(0x180);
    library->updateQuality(CharacterRigidBodyQualityId, quality);
  }

  npCinfo.m_qualityLibrary = spBodyQualityLibrary;
  hknpBSWorld *world = new hknpBSWorld(npCinfo);
  world->m_userData = this;
  hknpWorld_setThreadSafetyAccessChecksEnabled(world, bEnableThreadSafetyChecks_uValue_str);
  spWorldNP.setAndDontIncrementRefCount(world);
  hknpWorld_setShapeTagCodec(world, BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec);
  hkSignal2_subscribe_hknpBodyManager(world->bodyBufferFull, &onBodyBufferFullSignal,
                "bhkWorld::AnonNS::onBodyBufferFullSignal");
  hkSignal2_subscribe_hknpMotionManager(world->motionBufferFull, &onMotionBufferFullSignal,
                "bhkWorld::AnonNS::onMotionBufferFullSignal");
  hkSignal2_subscribe_hknpConstraintManager(world->constraintBufferFull, &onConstarintBufferFullSignal,
                "bhkWorld::AnonNS::onConstarintBufferFullSignal");
  hkSignal2_subscribe_hknpEventHandlerInput_hknpEvent(&hknpWorld_getEventSignal(world, hknpEventType::CONSTRAINT_FORCE_EXCEEDED), &onBreakableConstraintForceExceeded,
                "bhkWorld::AnonNS::onBreakableConstraintForceExceeded");
  hknpBSWorld_registerForSignals(world);

  spTaskQueue.setAndDontIncrementRefCount(new hkTaskQueue(0));
  bhkMultithreadedSystem *system = BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
  bhkMultithreadedSystem_AcquireMTResources(system, bhkVisualDebugger_QIsActive());
  hkThreadPool *pool = BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem->pJobThreadPool;
  spBehaviorInterface.setAndDontIncrementRefCount(
      new hkbnpPhysicsInterface(world, spTaskQueue, pool, pStepLocalAlloc));

  hkSingleton_hkError_s_instance->enable(0x49d11cab, false);
  hknpMotionProperties newKeyframe =
      world->getMotionPropertiesLibrary()->m_entries[hknpMotionPropertiesId(2)];
  newKeyframe.m_flags.orWith(2);
  hknpMotionPropertiesLibrary_updateEntry(world->accessMotionPropertiesLibrary(), hknpMotionPropertiesId(2),
                newKeyframe);
  hknpMotionProperties newStatic =
      world->getMotionPropertiesLibrary()->m_entries[hknpMotionPropertiesId(0)];
  newStatic.m_flags.orWith(2);
  hknpMotionPropertiesLibrary_updateEntry(world->accessMotionPropertiesLibrary(), hknpMotionPropertiesId(0),
                newStatic);
  hkSingleton_hkError_s_instance->enable(0x49d11cab, true);
  bhkVisualDebugger_AddWorld(*this);
}
}   // namespace ns_bhkWorld_Init

// @f4 0x141d71b20  bshavok/bhkWorld.cpp:2344
namespace ns_bhkWorld_DoObjects {

class NiIntegerExtraData : public NiExtraData {
public:
    int value;
};
class BSXFlags : public NiIntegerExtraData {
public:
    enum { kHavok = 1 << 1 };
    static BSXFlags* Find(NiObjectNET* object);
    static int GetFlags(NiObjectNET* object, int mask)
    {
        const BSXFlags* extra = Find(object);
        return extra ? (extra->value & mask) : 0;
    }
};

namespace bhkWorldNS {
    struct ObjectRecData;
    typedef void (*ObjectCallback)(bhkNPCollisionObject*, ObjectRecData&);
}

class bhkWorld {
public:
    static bool DoObjects(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                          bhkWorldNS::ObjectCallback callback);
    static void DoObjectRec(NiAVObject* object, bhkWorldNS::ObjectRecData& data,
                            bhkWorldNS::ObjectCallback callback);
};

// src: PC_PDB_2019 0x141d71b20
bool bhkWorld::DoObjects(NiAVObject* apObject, bhkWorldNS::ObjectRecData& arData,
                         bhkWorldNS::ObjectCallback apFunc)
{
    if (apObject && BSXFlags::GetFlags(apObject, BSXFlags::kHavok)) {
        DoObjectRec(apObject, arData, apFunc);
        return true;
    }
    return false;
}
}   // namespace ns_bhkWorld_DoObjects

// @f4 0x141d71b90  bshavok/bhkWorld.cpp:2366
namespace ns_bhkWorld_DoObjectRec {
extern "C" void* bhkNPCollisionObject_GetbhkNPCollisionObject(void* node);

// The child array a node exposes.
// src: reasoned name
struct KidsArray {
    char pad0[0x128];
    void** items;  // +0x128
    char pad130[2];
    uint16_t count;  // +0x132
};

// One node of the tree.
// src: reasoned name
struct Node {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void V3();
    virtual KidsArray* Children();  // vtable slot 4 (+0x20)
    char pad8[0x100];
    volatile uint64_t flags;  // +0x108
};

// The argument passed down the walk.
// src: reasoned name
struct WalkArg {
    char pad0[8];
    uint32_t mode;  // +0x08
    char padc[0x38 - 0xc];
    uint8_t deep;  // +0x38
};

typedef void (*WalkCallback)(void* value, WalkArg* arg);

// Walks the node, its payload and its children recursively.
// src: reasoned name
void WalkTree(Node* apObject, WalkArg* arData, WalkCallback apFunc)
{
    if (apObject == NULL)
        return;
    void* value = bhkNPCollisionObject_GetbhkNPCollisionObject(apObject);
    if (arData->mode == 0) {
        uint64_t flags = apObject->flags;
        flags &= ~0x10ULL;
        flags |= 6;
        apObject->flags = flags;
    }
    if (value != NULL)
        apFunc(value, arData);
    if (arData->deep != 0) {
        KidsArray* kids = apObject->Children();
        if (kids != NULL) {
            for (uint32_t i = 0; i < kids->count; ++i)
                WalkTree(static_cast<Node*>(kids->items[i]), arData, apFunc);
        }
    }
}
}   // namespace ns_bhkWorld_DoObjectRec

// @f4 0x141d71de0  bshavok/bhkWorld.cpp:2451
namespace ns_bhkWorld_RemoveObject {
class bhkNPCollisionObject {
public:
    virtual void Slot00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Slot03();
    virtual void Slot04();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject();
    virtual void UpdateWorldData();
    virtual void Initialize();
    virtual void Convert();
    virtual void LockMotionImpl();
    virtual void CreateInstance();
    virtual void AddToWorld();
    virtual void RemoveFromWorld();
    void* unk08;
    NiAVObject* m_pkSceneObject;
    unsigned short m_uFlags;  // 18
};

// src: reasoned; sets flag 0x80 and runs vtable slot 47, when there is a node. Name unknown.
void bhkWorld_RemoveObject(bhkNPCollisionObject* apCollision)
{
    if (apCollision) {
        apCollision->m_uFlags |= 0x80;
        apCollision->RemoveFromWorld();
    }
}
}   // namespace ns_bhkWorld_RemoveObject

// @f4 0x141d71e00  bshavok/bhkWorld.cpp:2465
namespace ns_bhkWorld_NI2HKObject {
// Sets bit 0x40 of the 16-bit flag word at +0x18 of the object.
void bhkWorld_NI2HKObject(void *apCollision)
{
    *(unsigned short *)&((fields::bhkNPCollisionObject *)apCollision)->m_uFlags_Flags |= 0x40;
}
}   // namespace ns_bhkWorld_NI2HKObject

// @f4 0x141d71e10  bshavok/bhkWorld.cpp:2475
namespace ns_bhkWorld_EnableObject {
// Does nothing (an empty override or callback).
void bhkWorld_EnableObject()
{
}
}   // namespace ns_bhkWorld_EnableObject

// @f4 0x141d71e20  bshavok/bhkWorld.cpp:2485
namespace ns_bhkWorld_DismemberedLimbObject {
struct bhkNPCollisionObject {
    char unk00[0x18];
    unsigned short m_uFlags;  // 18
};

struct ObjectRecData {
    char unk00[0x10];
    int enabled;  // 10
};

// src: reasoned; copies the source enabled state into flag 0x800. Name unknown.
void bhkWorld_DismemberedLimbObject(bhkNPCollisionObject* apCollision, const ObjectRecData* arData)
{
    if (arData->enabled) {
        apCollision->m_uFlags |= 0x800;
        return;
    }
    apCollision->m_uFlags &= 0xf7ff;
}
}   // namespace ns_bhkWorld_DismemberedLimbObject

// @f4 0x141d71e40  bshavok/bhkWorld.cpp:2495

struct Ref {
    void* vtable;
    volatile long refCount;
    uint8_t unk0c[4];
    void* owner;
};

extern "C" void bhkWorld_KillHavokOnObject(bhkNPCollisionObject* self)
{
    void* p = self->m_pkSceneObject;
    if (p == nullptr) {
        return;
    }
    Ref* r = *reinterpret_cast<Ref**>(reinterpret_cast<uint8_t*>(p) + 0x100);
    if (r != nullptr) {
        *reinterpret_cast<Ref**>(reinterpret_cast<uint8_t*>(p) + 0x100) = nullptr;
        if (_InterlockedDecrement(&r->refCount) == 0) {
            void** vt = *reinterpret_cast<void***>(r);
            reinterpret_cast<void(__fastcall*)(Ref*)>(vt[1])(r);
        }
    }
    Ref* r2 = *reinterpret_cast<Ref**>(reinterpret_cast<uint8_t*>(p) + 0x100);
    if (r2 == nullptr) {
        return;
    }
    if (r2->owner == p) {
        return;
    }
    void** vt2 = *reinterpret_cast<void***>(r2);
    reinterpret_cast<void(__fastcall*)(Ref*, void*)>(vt2[0x28])(r2, p);
}

// @f4 0x141d71eb0  bshavok/bhkWorld.cpp:2509
namespace ns_bhkWorld_SetMotionOnObject {
class bhkNPCollisionObject;
// Argument block read by the forwarder; only the field at 0x10 is used here.
struct ObjectRecData {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t eAction;
    uint32_t unk0C;
    uint32_t unk10;
};

void bhkNPCollisionObject_SetMotionType(void* target, uint32_t value);

// Forwards the field at 0x10 of the second argument to the handler.
void bhkWorld_SetMotionOnObject(bhkNPCollisionObject* apCollision, ObjectRecData* arData) {
    bhkNPCollisionObject_SetMotionType(apCollision, arData->unk10);
}
}   // namespace ns_bhkWorld_SetMotionOnObject

// @f4 0x141d71ec0  bshavok/bhkWorld.cpp:2520
namespace ns_bhkWorld_GroupObject {
class bhkNPCollisionObject;
extern "C" void bhkNPCollisionObject_GetCollisionFilterInfo(void* self, void* out);

extern "C" void bhkWorld_GroupObject(bhkNPCollisionObject* self, void* arData)
{
    if (self == nullptr) {
        return;
    }
    uint32_t local;
    bhkNPCollisionObject_GetCollisionFilterInfo(self, &local);
    uint16_t lo = static_cast<uint16_t>(local);
    uint32_t hi = *reinterpret_cast<uint32_t*>(static_cast<uint8_t*>(arData) + 0x10);
    uint32_t value = (hi << 16) | lo;
    local = value;
    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(void*, uint32_t);
    Fn fn = reinterpret_cast<Fn>(vtable[0x30]);
    fn(self, value);
}
}   // namespace ns_bhkWorld_GroupObject

// @f4 0x141d71f10  bshavok/bhkWorld.cpp:2674
namespace ns_bhkWorld_QActiveObject {
class bhkNPCollisionObject;
bool bhkNPCollisionObject_IsActive(void* a, void* b);

struct ObjectRecData {
    char unk00[0x10];
    int count;      // 10
    char unk14[0x24];
    bool bRecurse;   // 38
};

// src: reasoned; on bhkNPCollisionObject_IsActive success, counts the state and clears its pending flag. Name unknown.
void bhkWorld_QActiveObject(bhkNPCollisionObject* apCollision, ObjectRecData* arData)
{
    if (bhkNPCollisionObject_IsActive(apCollision, arData)) {
        ++arData->count;
        arData->bRecurse = false;
    }
}
}   // namespace ns_bhkWorld_QActiveObject

// @f4 0x141d71f40  bshavok/bhkWorld.cpp:2567
namespace ns_bhkWorld_ActivateObject {
extern "C" void* bhkNPCollisionObject_AccessWorld(void* self);
extern "C" void* bhkNPCollisionObject_GetBodyId(void* self, void* out);
extern "C" void hknpBSWorld_activateBody(void* self, uint32_t value);

extern "C" void bhkWorld_ActivateObject(void* self)
{
    if (self == nullptr) {
        return;
    }
    void* p = bhkNPCollisionObject_AccessWorld(self);
    if (p == nullptr) {
        return;
    }
    void* out;
    void* r = bhkNPCollisionObject_GetBodyId(self, &out);
    void* q = bhkNPCollisionObject_AccessWorld(self);
    hknpBSWorld_activateBody(q, *reinterpret_cast<uint32_t*>(r));
}
}   // namespace ns_bhkWorld_ActivateObject

// @f4 0x141d71f90  bshavok/bhkWorld.cpp:2612
namespace ns_bhkWorld_DoEnableCollision {
struct bhkNPCollisionObject;

struct PhysicsDispatch
{
    void* inheritedMethods[48];
    void (*setFlags)(bhkNPCollisionObject* object, uint32_t flags);
};

struct bhkNPCollisionObject
{
    PhysicsDispatch* dispatch;
};

struct ObjectRecData
{
    void* pWorld;
    void* shape;
    uint32_t activeCount;
};

uint32_t* bhkNPCollisionObject_GetCollisionFilterInfo(bhkNPCollisionObject* object, uint32_t* flags);

void bhkWorld_DoEnableCollision(bhkNPCollisionObject* object, const ObjectRecData* arData)
{
    if (object)
    {
        uint32_t flags;
        bhkNPCollisionObject_GetCollisionFilterInfo(object, &flags);
        const uint32_t inactiveFlag = 1u << 14;
        if (!arData->activeCount)
            flags |= inactiveFlag;
        else
            flags &= ~inactiveFlag;
        object->dispatch->setFlags(object, flags);
    }
}
}   // namespace ns_bhkWorld_DoEnableCollision

// @f4 0x141d71ff0  bshavok/bhkWorld.cpp:2627
namespace ns_bhkWorld_SaveSnapshot {
struct bhkWorld;
struct Localm158;
struct Local8;
struct Result1;

struct bhkWorld
{
	char pad00[0x60];
	unsigned __int64 spWorldNP;
    unsigned char SaveSnapshot(unsigned __int64 auiArg1);
};

struct Localm158
{
	char pad00[0x150];
};

struct Local8
{
	char pad00[0x8];
};

struct Result1
{
	unsigned int u0;
};

void hknpWorldSnapshot_ctor_hknpWorld(void*, unsigned __int64);
Result1* hknpWorldSnapshot_save_char(void*, void*, unsigned __int64);
void hknpWorldSnapshot_dtor(void*);

unsigned char bhkWorld::SaveSnapshot(unsigned __int64 apFileName)
{
	Localm158 snapShot;
	Local8 kLocal8;
	unsigned __int64 u602 = spWorldNP;
	if (u602)
	{
	hknpWorldSnapshot_ctor_hknpWorld(&snapShot, u602);
	Result1* r1 = hknpWorldSnapshot_save_char(&snapShot, &kLocal8, apFileName);
	unsigned char v1 = !r1->u0;
	hknpWorldSnapshot_dtor(&snapShot);
	return (unsigned char)v1;
	}
	return 0;
}
}   // namespace ns_bhkWorld_SaveSnapshot

// @f4 0x141d72080  bshavok/bhkWorld.cpp:1187
// mov byte ptr [rip -> bhkWorld_bPickCountOverride], cl. // src: reasoned name

extern "C" { extern unsigned char bhkWorld_bPickCountOverride; }

void bhkWorld_SetPickCountOverride(char v)
{
    bhkWorld_bPickCountOverride = v;
}

// @f4 0x141d722a0  bshavok/bhkWorld.cpp:2712
namespace ns_bhkWorld_RegisterCharacterForNextUpdate {
// src: PC_PDB_2019 0x141d722a0
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool RegisterCharProxyController(bhkCharProxyController* apController) throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool RegisterCharRigidBodyController(bhkCharRigidBodyController* apController) throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool RegisterCharacterForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::RegisterCharacterForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.RegisterCharRigidBodyController(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.RegisterCharProxyController(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace ns_bhkWorld_RegisterCharacterForNextUpdate

// @f4 0x141d72370  bshavok/bhkWorld.cpp:2734
namespace ns_bhkWorld_UnregisterCharacterForNextUpdate {
// src: PC_PDB_2019 0x141d72370
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForWrite() throw();
    void UnlockWrite() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSWriteLockPolicy
{
    static void Lock(T& lock) { lock.LockForWrite(); }
    static void Unlock(T& lock) { lock.UnlockWrite(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool UnregisterCharProxyController(bhkCharProxyController* apController) throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool UnregisterCharRigidBodyController(bhkCharRigidBodyController* apController) throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool UnregisterCharacterForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::UnregisterCharacterForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.UnregisterCharRigidBodyController(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSWriteLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.UnregisterCharProxyController(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace ns_bhkWorld_UnregisterCharacterForNextUpdate

// @f4 0x141d72440  bshavok/bhkWorld.cpp:2756
namespace ns_bhkWorld_IsCharacterRegisteredForNextUpdate {
// src: PC_PDB_2019 0x141d72440
extern __declspec(thread) uint32_t etMemContextS; // the calling thread's current memory context

struct MemoryContextScope
{
    MemoryContextScope(uint32_t context) : previous(etMemContextS) { etMemContextS = context; }
    ~MemoryContextScope() { etMemContextS = previous; }
    uint32_t previous;
};

class BSReadWriteLock
{
public:
    void LockForRead() throw();
    void UnlockRead() throw();
    unsigned int uiWriterThread;
    volatile long iLock;
};

template <class T> struct BSReadLockPolicy
{
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

class bhkCharacterController
{
public:
    bool IsRBController() const throw();
    char data[0x450];
};

class bhkCharRigidBodyController : public bhkCharacterController {};

struct bhkCharProxyControllerBase { char pad[0x10]; };
class bhkCharProxyController : public bhkCharProxyControllerBase, public bhkCharacterController {};

class bhkCharProxyManager
{
public:
    bool IsCharProxyControllerRegistered(bhkCharProxyController* apController) const throw();
    char data[0x70];
};

class bhkCharRigidBodyManager
{
public:
    bool IsCharRigidBodyControllerRegistered(bhkCharRigidBodyController* apController) const throw();
    char data[0x70];
};

class bhkWorld
{
public:
    bool IsCharacterRegisteredForNextUpdate(bhkCharacterController& arCon);
    char pad00[0x38];
    BSReadWriteLock CharProxyManagerLock;      // +0x38
    BSReadWriteLock CharRigidBodyManagerLock;  // +0x40
    BSReadWriteLock StepListenerALock;         // +0x48
    char pad50[0x18];
    bhkCharProxyManager CharProxyManager;      // +0x68
    bhkCharRigidBodyManager CharRigidBodyManager; // +0xd8
};

bool bhkWorld::IsCharacterRegisteredForNextUpdate(bhkCharacterController& arCon)
{
    MemoryContextScope kContext(0x33);
    if (arCon.IsRBController())
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> kLock(CharRigidBodyManagerLock);
        return CharRigidBodyManager.IsCharRigidBodyControllerRegistered(static_cast<bhkCharRigidBodyController*>(&arCon));
    }
    else
    {
        BSAutoLock<BSReadWriteLock, BSReadLockPolicy> kLock(CharProxyManagerLock);
        return CharProxyManager.IsCharProxyControllerRegistered(static_cast<bhkCharProxyController*>(&arCon));
    }
}
}   // namespace ns_bhkWorld_IsCharacterRegisteredForNextUpdate

// @f4 0x141d725e0  bshavok/bhkWorld.cpp:2810
namespace ns_bhkWorld_RemovePhysicsSystem {
// bhkWorld_RemovePhysicsSystem - bhkWorld::RemovePhysicsSystem (context only)



struct hknpWorld {
    unsigned char reserved[0x6d8];
    BSReadWriteLock m_lock;
};

struct bhkWorld {
    unsigned char reserved[0x60];
    hknpWorld* m_world;
    void RemovePhysicsSystem(hknpPhysicsSystem* system);
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

void bhkWorld::RemovePhysicsSystem(hknpPhysicsSystem* arPhysicsSystem) {
    hknpWorld* world = m_world;
    int mode = 1;
    if (!bhkAutoWorldMark_UseEmptyMarks) {
        if (world) {
            world->m_lock.LockForWrite();
        }
    } else {
        world = 0;
        mode = 2;
    }
    hknpPhysicsSystem* sys = arPhysicsSystem;
    sys->removeFromWorld();
    if (world) {
        if (!mode) {
            world->m_lock.UnlockRead();
            return;
        }
        world->m_lock.UnlockWrite();
    }
}
}   // namespace ns_bhkWorld_RemovePhysicsSystem

// @f4 0x141d72680  bshavok/bhkWorld.cpp:2815
namespace ns_bhkWorld_CreatePhysicsSystemInstance {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
extern unsigned long hkMemoryRouter_s_memoryRouter;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

struct hkMemoryAllocator
{
    virtual void Release();
    virtual void* Allocate(size_t bytes);
};

struct ThreadData
{
    void* allocatorSlots[11];
    hkMemoryAllocator* allocator;
};

struct WorldLock
{
    uint32_t ownerThread;
    uint32_t state;
};
struct PhysicsWorld
{
    uint8_t worldState[0x6d8];
    WorldLock lock;
};

void BSReadWriteLock_LockForWrite(WorldLock*);
void BSReadWriteLock_UnlockRead(WorldLock*);
void BSReadWriteLock_UnlockWrite(WorldLock*);

struct WorldLockScope
{
    PhysicsWorld* world;
    enum Mode { kRead, kWrite, kBypass } mode;

    void Enter(PhysicsWorld* target)
    {
        world = target;
        mode = kWrite;
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
                BSReadWriteLock_LockForWrite(&world->lock);
        }
        else
        {
            world = 0;
            mode = kBypass;
        }
    }

    void Leave()
    {
        if (world)
        {
            if (mode == kRead)
                BSReadWriteLock_UnlockRead(&world->lock);
            else
                BSReadWriteLock_UnlockWrite(&world->lock);
        }
    }
};

struct PhysicsSystemData;
struct PhysicsTransform;
struct hknpPhysicsSystem
{
    const void* dispatch;
    uint32_t m_memSizeAndRefCount;
    PhysicsSystemData* data;
    PhysicsWorld* world;
    struct IndexArray
    {
        uint32_t* entries;
        int32_t count;
        int32_t capacityAndFlags;
    };
    IndexArray bodies;
    IndexArray constraints;
};

hknpPhysicsSystem* hknpPhysicsSystem_ctor(void* storage, PhysicsSystemData* data, PhysicsWorld* world,
    const PhysicsTransform* transform, uint32_t collisionFilter, bool activate, uint32_t options);

struct bhkWorld
{
    uint8_t contextState[0x60];
    PhysicsWorld* world;

    hknpPhysicsSystem* bhkWorld_CreatePhysicsSystemInstance(PhysicsSystemData* data, const PhysicsTransform* transform);
};

hknpPhysicsSystem* bhkWorld::bhkWorld_CreatePhysicsSystemInstance(PhysicsSystemData* arPhysicsSystem, const PhysicsTransform* arInitialTransf)
{
    WorldLockScope scope;
    scope.Enter(world);
    ThreadData* thread = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    void* storage = thread->allocator->Allocate(sizeof(hknpPhysicsSystem));
    hknpPhysicsSystem* system = storage ? hknpPhysicsSystem_ctor(storage, arPhysicsSystem, world, arInitialTransf, 0, false, ::hknpPhysicsSystem::DEFAULT_FLAGS) : 0;
    scope.Leave();
    return system;
}
}   // namespace ns_bhkWorld_CreatePhysicsSystemInstance

// @f4 0x141d72860  bshavok/bhkWorld.cpp:898
namespace ns_bhkWorld_GetRandomWindActionFromPool {
uint64_t BSRandom_UnsignedInt_uint(uint32_t, uint64_t, uint64_t, uint64_t);

extern uint32_t bhkWorld_uiactionPoolSize;
extern uint64_t bhkWorld_WindActionPoolA;

uint64_t bhkWorld_GetRandomWindActionFromPool(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = bhkWorld_uiactionPoolSize;
    const uint64_t uint = BSRandom_UnsignedInt_uint(value1, arg2, arg3, arg4);
    const uint64_t value3 = bhkWorld_WindActionPoolA;
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value3 + (static_cast<uint64_t>(static_cast<uint32_t>(uint)) * 8));
    return value4;
}
}   // namespace ns_bhkWorld_GetRandomWindActionFromPool

// @f4 0x141d729e0  bshavok/bhkWorld.cpp:1399
namespace ns_bhkWorld_SetGlobalWindActivated {
class bhkWorld;
extern "C" uint32_t bhkWorld_uiactionPoolSize;
extern "C" void** bhkWorld_WindActionPoolA;

extern "C" void bhkWorld_SetGlobalWindActivated(bhkWorld* self, bool bActivated)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (bActivated == p[0x170]) {
        return;
    }
    p[0x170] = bActivated;
    uint32_t count = bhkWorld_uiactionPoolSize;
    uint32_t i = 0;
    if (count == 0) {
        return;
    }
    do {
        void* entry = bhkWorld_WindActionPoolA[i];
        if (entry != nullptr) {
            *(reinterpret_cast<uint8_t*>(entry) + 0x58) = bActivated;
            count = bhkWorld_uiactionPoolSize;
        }
        ++i;
    } while (i < count);
}
}   // namespace ns_bhkWorld_SetGlobalWindActivated

// @f4 0x141d72a30  bshavok/bhkWorld.cpp:1193
namespace ns_bhkWorld_ScaleSolverInfo {

// src: PC_PDB_2019, solver type and method; reasoned name for the step count
struct hknpSolverInfo
{
    void setTauAndDamping(float tau, float damping) throw();

    std::aligned_storage<0xb4, 4>::type solverParameters;
    uint32_t m_numSteps;
};

// src: PC_PDB_2019, class; reasoned names for the partially reconstructed layouts
class hknpWorld : public hkReferencedObject
{
public:
    std::aligned_storage<0x320, 8>::type simulationState;
    hknpSolverInfo m_solverInfo;
    std::aligned_storage<0x2f0, 8>::type worldState;
};

class hknpBSWorld : public hknpWorld
{
public:
    BSReadWriteLock worldLock;
};

class hkTaskQueue;
class bhkIWorldStepListener;


class bhkWorld : public NiObject
{
protected:
    void ScaleSolverInfo();

private:
    hkRefPtr<hkTaskQueue> spTaskQueue;
    BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator> StepListenerA;
    hkRefPtr<hkbnpPhysicsInterface> spBehaviorInterface;
    BSReadWriteLock CharProxyManagerLock;
    BSReadWriteLock CharRigidBodyManagerLock;
    BSReadWriteLock StepListenerALock;
    hkVector4f Origin;
    hkRefPtr<hknpBSWorld> spWorldNP;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

extern const float real_3c888889;
extern const float real_40800000;
extern const float real_3f800000;
extern float bhkWorld_fStepTimeS;
extern const float real_3f7fbe77;
extern const float real_3f19999a;
extern const float real_3e800000;

// src: reasoned name for the scoped physics world lock
class ScopedPhysicsWorldLock
{
public:
    enum Mode
    {
        Read,
        Write,
        Unlocked
    };

    ScopedPhysicsWorldLock(hknpBSWorld* world, Mode mode) throw() :
        world(world), mode(mode)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (world)
            {
                if (mode == Read)
                    world->worldLock.LockForRead();
                else
                    world->worldLock.LockForWrite();
            }
        }
        else
        {
            this->world = nullptr;
            this->mode = Unlocked;
        }
    }

    ~ScopedPhysicsWorldLock() throw()
    {
        if (world)
        {
            if (mode == Read)
                world->worldLock.UnlockRead();
            else
                world->worldLock.UnlockWrite();
        }
    }

private:
    hknpBSWorld* world;
    Mode mode;
};

// src: PC_PDB_2019 0x141d72a30
void bhkWorld::ScaleSolverInfo()
{
    hknpBSWorld* world = spWorldNP.val();
    ScopedPhysicsWorldLock lock(world, ScopedPhysicsWorldLock::Write);

    const float baseStep = real_3c888889;
    const float targetTime = real_40800000;
    const float damping = real_3f800000;
    const uint32_t minSteps = 4;
    const float stepTime = baseStep / bhkWorld_fStepTimeS;
    const float targetSteps = targetTime / stepTime + real_3f7fbe77;
    uint32_t numSteps = static_cast<uint32_t>(targetSteps);
    if (numSteps < minSteps)
        numSteps = minSteps;

    hknpSolverInfo& solverInfo = world->m_solverInfo;
    const float simulatedTime = static_cast<float>(numSteps) * stepTime;
    const float tau = real_3f19999a / (simulatedTime * real_3e800000);
    solverInfo.setTauAndDamping(tau, damping);
    solverInfo.m_numSteps = numSteps;
}
}   // namespace ns_bhkWorld_ScaleSolverInfo

// @f4 0x141d72b30  bshavok/bhkWorld.cpp:1218
namespace ns_bhkWorld_ResizeClothBuffer {
struct bhkWorld;
struct Result1;
struct Result3;

struct bhkWorld
{
	char pad00[0x148];
	unsigned __int64 spClothWorld;
	unsigned __int64 pClothStepBuffer;
	unsigned int iClothStepBufferSize;
    void ResizeClothBuffer();
};

struct Result1
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result3
{
	char pad00[0x58];
	unsigned __int64 u58;
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
unsigned int hclWorld_calcStepBufferSize(unsigned __int64);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void hkMemoryRouter_alignedFree(unsigned __int64, unsigned __int64);
unsigned __int64 hkMemoryRouter_alignedAlloc(unsigned __int64, unsigned int, unsigned int);

void bhkWorld::ResizeClothBuffer()
{
	unsigned int u1482 = hclWorld_calcStepBufferSize(spClothWorld);
	unsigned int v0 = (unsigned int)u1482;
	if ((int)((unsigned int)u1482) > (int)iClothStepBufferSize)
	{
	unsigned __int64 u1502 = pClothStepBuffer;
	if (u1502)
	{
	Result1* r1 = (Result1*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_alignedFree(r1->u58, u1502);
	}
	Result3* r3 = (Result3*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	unsigned __int64 alignedAlloc = hkMemoryRouter_alignedAlloc(r3->u58, v0, 0x10);
	iClothStepBufferSize = v0;
	pClothStepBuffer = alignedAlloc;
	}
}
}   // namespace ns_bhkWorld_ResizeClothBuffer

// @f4 0x141d72be0  bshavok/bhkWorld.cpp:2313
namespace ns_bhkPickData_Reset {
struct bhkPickData;
struct hknpCollisionQueryCollector;

struct bhkPickData
{
    uint8_t pad0[0x60];
    __m128 m60; // +0x60
    __m128 m70; // +0x70
    int npResult_m_fraction; // +0x80
    uint8_t pad84[0x4];
    int npResult_m_queryBodyInfo_m_bodyId; // +0x88
    unsigned short npResult_m_queryBodyInfo_m_shapeMaterialId; // +0x8c
    uint8_t pad8e[0x2];
    unsigned int npResult_m_queryBodyInfo_m_shapeKey; // +0x90
    int npResult_m_queryBodyInfo_m_shapeCollisionFilterInfo; // +0x94
    void* npResult_m_queryBodyInfo_m_shapeUserData; // +0x98
    int npResult_m_hitBodyInfo_m_bodyId; // +0xa0
    unsigned short npResult_m_hitBodyInfo_m_shapeMaterialId; // +0xa4
    uint8_t pada6[0x2];
    unsigned int npResult_m_hitBodyInfo_m_shapeKey; // +0xa8
    int npResult_m_hitBodyInfo_m_shapeCollisionFilterInfo; // +0xac
    void* npResult_m_hitBodyInfo_m_shapeUserData; // +0xb0
    void* mb8; // +0xb8
    uint8_t padc0[0x10];
    hknpCollisionQueryCollector* pnpCollector; // +0xd0
    void Reset();
};

struct hknpCollisionQueryCollector
{
    virtual void vf0();
    virtual void vf1();
    virtual int reset(int);
};

void bhkPickData::Reset()
{
    npResult_m_fraction = 0x7f7fffee;
    (&mb8)[0] = 0;
    m60 = _mm_setzero_ps();
    m70 = _mm_setzero_ps();
    (&npResult_m_queryBodyInfo_m_bodyId)[0] = 0x7fffffff;
    npResult_m_queryBodyInfo_m_shapeKey = 0xffffffff;
    npResult_m_queryBodyInfo_m_shapeMaterialId = 0xffff;
    npResult_m_queryBodyInfo_m_shapeCollisionFilterInfo = 0;
    npResult_m_queryBodyInfo_m_shapeUserData = 0;
    npResult_m_hitBodyInfo_m_bodyId = 0x7fffffff;
    npResult_m_hitBodyInfo_m_shapeKey = 0xffffffff;
    npResult_m_hitBodyInfo_m_shapeMaterialId = 0xffff;
    npResult_m_hitBodyInfo_m_shapeCollisionFilterInfo = 0;
    npResult_m_hitBodyInfo_m_shapeUserData = 0;
    if (pnpCollector != 0)
    {
        pnpCollector->reset(0); return;
    }
}
}   // namespace ns_bhkPickData_Reset

// @f4 0x141d72c70  bshavok/bhkWorld.cpp:2220
namespace ns_bhkPickData_GetBody {

class hknpAutoReadAccess
{
public:
    explicit hknpAutoReadAccess(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
    ~hknpAutoReadAccess() { check->releaseReadAccess(); }
    hknpThreadSafetyCheck* check;
};


class hknpBSWorld
{
public:
    uint8_t pad00[0x20];
    hknpBody* m_bodies;                      // 0x20
    uint8_t pad28[0x690 - 0x28];
    hknpThreadSafetyCheck m_check;           // 0x690
};

class bhkPickData
{
public:
    const hknpBody* GetBody() const;

    uint8_t npCastQuery[0xa0];
    int bodyId;                              // 0xa0
    uint8_t pad[0x1c];
    hknpBSWorld* spCastWorld;          // 0xc0
};

// src: PC_PDB_2019 0x141d72c70
const hknpBody* bhkPickData::GetBody() const
{
    const hknpBody* body = 0;
    hknpBSWorld* world = spCastWorld;
    if (world) {
        int id = bodyId;
        if (id != 0x7fffffff) {
            hknpAutoReadAccess access(&world->m_check);
            body = &world->m_bodies[id];
        }
    }
    return body;
}
}   // namespace ns_bhkPickData_GetBody

// @f4 0x141d72d10  bshavok/bhkWorld.cpp:2215
namespace ns_bhkPickData_GetNiAVObject_bhkWorld {
uint64_t bhkUtilFunctions_GetAVObjectFromBodyID(uint64_t, uint32_t, uint64_t, uint64_t);

uint64_t bhkPickData_GetNiAVObject_bhkWorld(uint64_t self, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(self + 0xbc);
    if (!(value1 == 0)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(self + 0xc0);
        if (!(value2 == 0)) {
            const uint32_t value3 = *reinterpret_cast<const uint32_t*>(self + 0xa0);
            return bhkUtilFunctions_GetAVObjectFromBodyID(value2, value3, arg3, arg4);
        }
        return static_cast<uint64_t>(0);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace ns_bhkPickData_GetNiAVObject_bhkWorld

// @f4 0x141d72d40  bshavok/bhkWorld.cpp:2256
namespace ns_bhkPickData_GetNiAVObject_hknpRayCastQueryResult {

struct hknpBodyId
{
    int m_serialAndIndex;
};

class hknpBody
{
public:
    unsigned char pad00[0x40];
    unsigned int m_flags;
    unsigned char pad44[0x4c];
};


class hknpWorld
{
public:
    unsigned char pad00[0x20];
    hknpBody* m_bodies;
    unsigned int m_bodiesSize;
    unsigned int m_bodiesCapacityAndFlags;
    unsigned char pad30[0x660];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpBody& getBody(hknpBodyId aBodyId) const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_bodies[aBodyId.m_serialAndIndex];
    }
};

class hknpBSWorld : public hknpWorld
{
};

struct hknpRayCastQueryResult
{
    unsigned char pad00[0x40];
    hknpBodyId m_bodyId;
    unsigned char pad44[0x1c];
};

class bhkNPCollisionObject
{
public:
    unsigned char pad00[0x10];
    NiAVObject* m_pkSceneObject;

    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);
};

class bhkPickData
{
public:
    unsigned char pad00[0xc0];
    const hknpBSWorld* spCastWorld;

    NiAVObject* GetNiAVObject(const hknpRayCastQueryResult& arResult) const;
};

// src: PC_PDB_2019 0x141d72d40
NiAVObject* bhkPickData::GetNiAVObject(const hknpRayCastQueryResult& arResult) const
{
    NiAVObject* pResult = 0;
    if (spCastWorld)
    {
        unsigned int bValid;
        {
            const hknpBSWorld* pWorld = spCastWorld;
            hknpBodyId bodyId = arResult.m_bodyId;
            hknpWorld::ReadGuard g(&pWorld->m_threadSafetyCheck);
            bValid = bodyId.m_serialAndIndex != 0x7fffffff
                && static_cast<unsigned int>(bodyId.m_serialAndIndex) < (pWorld->m_bodiesCapacityAndFlags & 0x3fffffff)
                && (pWorld->m_bodies[bodyId.m_serialAndIndex].m_flags & 3) != 0;
        }
        if (bValid)
        {
            const hknpBody& body = spCastWorld->getBody(arResult.m_bodyId);
            bhkNPCollisionObject* pCol = bhkNPCollisionObject::Getbhk(body);
            if (pCol)
                pResult = pCol->m_pkSceneObject;
        }
    }
    return pResult;
}
}   // namespace ns_bhkPickData_GetNiAVObject_hknpRayCastQueryResult

// @f4 0x141d72e40  bshavok/bhkWorld.cpp:2246
namespace ns_bhkPickData_GetAllCollectorRayHitSize {
class hknpCollisionQueryCollector {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void reset();
    virtual void addHit();
    virtual void hasHit();
    virtual void* getNumHits();
};

struct bhkPickData {
    char unk00[0xd0];
    hknpCollisionQueryCollector* pnpCollector;  // d0
    int eCollectorType;              // d8
    void* GetAllCollectorRayHitSize() const;
};

// src: reasoned; slot 5 of the target unless disabled (then null). Name unknown.
void* bhkPickData::GetAllCollectorRayHitSize() const
{
    if (eCollectorType == 0) {
        return pnpCollector->getNumHits();
    }
    return 0;
}
}   // namespace ns_bhkPickData_GetAllCollectorRayHitSize

// @f4 0x141d72e60  bshavok/bhkWorld.cpp:2298
namespace ns_bhkPickData_GetAllCollectorRayHitAt {
typedef hkHandle<hkUint32, 0x7fffffff, hknpBodyIdDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdDiscriminant> hknpMaterialId;

struct hknpCollisionQueryType {
    enum Enum : int;
};

struct hknpCollisionResult {
    struct BodyInfo {
        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hknpCollisionQueryType::Enum m_queryType;
    hkUint32 m_hitFlags;
};

struct hknpRayCastQueryResult : hknpCollisionResult {};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
};

class hknpAllHitsCollector : public hknpCollisionQueryCollector {};

class bhkPickData {
public:
    bool GetAllCollectorRayHitAt(unsigned int index, hknpRayCastQueryResult& hit) const;

private:
    enum CollectorType { ALL_HITS };

    unsigned char m_queryState[0xd0];
    hknpAllHitsCollector* m_allHitsCollector;
    CollectorType m_collectorType;
};

// src: PC_PDB_2019 0x141d72e60
bool bhkPickData::GetAllCollectorRayHitAt(unsigned int auiIdx, hknpRayCastQueryResult& arOut) const
{
    bool found = false;
    if (m_collectorType == ALL_HITS && m_allHitsCollector &&
        m_allHitsCollector->getNumHits() > static_cast<int>(auiIdx)) {
        found = true;
        static_cast<hknpCollisionResult&>(arOut) = m_allHitsCollector->getHits()[auiIdx];
    }
    return found;
}
}   // namespace ns_bhkPickData_GetAllCollectorRayHitAt

// @f4 0x141d72f60  bshavok/bhkWorld.cpp:2238
namespace ns_bhkPickData_SortAllCollectorHits {
void hknpAllHitsCollector_sortHits(void* target);

class hknpCollisionQueryCollector;
struct bhkPickData {
    char unk00[0xd0];
    hknpCollisionQueryCollector* pnpCollector;   // d0
    int eCollectorType;   // d8
    void SortAllCollectorHits() const;
};

// src: reasoned; hknpAllHitsCollector_sortHits on the target unless disabled. Name unknown.
void bhkPickData::SortAllCollectorHits() const
{
    if (eCollectorType == 0) {
        hknpAllHitsCollector_sortHits(pnpCollector);
    }
}
}   // namespace ns_bhkPickData_SortAllCollectorHits

// @f4 0x141d72f80  bshavok/bhkWorld.cpp:2307
namespace ns_bhkPickData_AddAllCollectorRayHit {
class hknpCollisionQueryCollector {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void reset();
    virtual void addHit();
};

struct bhkPickData {
    char unk00[0xd0];
    hknpCollisionQueryCollector* pnpCollector;  // d0
    int eCollectorType;              // d8
    void AddAllCollectorRayHit() const;
};

// src: reasoned; slot 3 of the target unless disabled or missing. Name unknown.
void bhkPickData::AddAllCollectorRayHit() const
{
    if (eCollectorType == 0) {
        hknpCollisionQueryCollector* target = pnpCollector;
        if (target) {
            target->addHit();
        }
    }
}
}   // namespace ns_bhkPickData_AddAllCollectorRayHit

// @f4 0x141d72fb0  bshavok/bhkWorld.cpp:2228
namespace ns_bhkPickData_SetHitFraction {
float bhkPickData_SetHitFraction(uint64_t self, float afFraction)
{
    const float value1 = *reinterpret_cast<const float*>(self + 0x3c);
    *reinterpret_cast<float*>(self + 0x80) = (value1 * afFraction);
    return (value1 * afFraction);
}
}   // namespace ns_bhkPickData_SetHitFraction

// @f4 0x141d72fd0  bshavok/bhkWorld.cpp:2269
namespace ns_bhkPickData_HasHit {
// bhkPickData_HasHit: whether the 32-bit value at +0xBC is not zero.
// src: reasoned (name unknown)
struct bhkPickData {
    uint64_t npCastQuery_m_filter;  // 00
    uint64_t unk08;  // 08
    uint64_t npCastQuery_m_filterData_m_userData;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t npResult_m_queryBodyInfo_m_shapeUserData;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t npResult_m_hitBodyInfo_m_shapeUserData;  // B0
    uint32_t npResult_m_queryType;  // B8
    uint32_t npResult_m_hitResult;  // BC

    bool bhkPickData_HasHit();
};

bool bhkPickData::bhkPickData_HasHit()
{
    return npResult_m_hitResult != 0;
}
}   // namespace ns_bhkPickData_HasHit

// @f4 0x141d72ff0  bshavok/bhkWorld.cpp:2274
namespace ns_bhkPickData_GetHitFraction_bhkWorld {
extern "C" __m128 hkMath_hkSse_floatTwo;

struct bhkPickData
{
    uint8_t unknown000[0x30];
    __m128 components;
    uint8_t unknown040[0x40];
    float npResult_m_fraction;
};

extern "C" __m128 bhkPickData_GetHitFraction_bhkWorld(const bhkPickData* object)
{
    float scalar = object->npResult_m_fraction;
    __m128 components = object->components;
    __m128 scalarVector = _mm_load_ss(&scalar);
    __m128 zero = _mm_setzero_ps();
    __m128 wComponent = _mm_shuffle_ps(components, components, 0xff);
    scalarVector = _mm_shuffle_ps(scalarVector, scalarVector, 0);
    __m128 reciprocal = _mm_rcp_ps(wComponent);
    __m128 zeroMask = _mm_cmpeq_ps(wComponent, zero);
    __m128 product = _mm_mul_ps(reciprocal, wComponent);
    __m128 result = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    result = _mm_mul_ps(result, reciprocal);
    result = _mm_mul_ps(result, scalarVector);
    return _mm_andnot_ps(zeroMask, result);
}
}   // namespace ns_bhkPickData_GetHitFraction_bhkWorld

// @f4 0x141d73040  bshavok/bhkWorld.cpp:2278
namespace ns_bhkPickData_GetHitFraction_hknpRayCastQueryResult {
extern "C" __m128 hkMath_hkSse_floatTwo;

struct hknpRayCastQueryResult
{
    uint8_t unknown000[0x20];
    float m_fraction;
};

struct bhkPickData
{
    uint8_t unknown000[0x30];
    __m128 denominator;
};

__m128 bhkPickData_GetHitFraction_hknpRayCastQueryResult(const bhkPickData* object, const hknpRayCastQueryResult& arResult)
{
    float numerator = arResult.m_fraction;
    __m128 denominator = object->denominator;
    __m128 numeratorVector = _mm_load_ss(&numerator);
    __m128 zero = _mm_setzero_ps();
    denominator = _mm_shuffle_ps(denominator, denominator, 0xff);
    numeratorVector = _mm_shuffle_ps(numeratorVector, numeratorVector, 0);
    __m128 denominatorForMask = denominator;
    __m128 reciprocal = _mm_rcp_ps(denominator);
    __m128 isZero = _mm_cmpeq_ps(denominatorForMask, zero);
    __m128 product = _mm_mul_ps(reciprocal, denominator);
    __m128 refined = _mm_sub_ps(hkMath_hkSse_floatTwo, product);
    refined = _mm_mul_ps(refined, reciprocal);
    refined = _mm_mul_ps(refined, numeratorVector);
    return _mm_andnot_ps(isZero, refined);
}
}   // namespace ns_bhkPickData_GetHitFraction_hknpRayCastQueryResult

// @f4 0x141d73090  bshavok/bhkWorld.cpp:2282
namespace ns_bhkPickData_IsHitTriggerVolume {
struct Block64
{
    unsigned long long q0, q1, q2, q3, q4, q5, q6, q7;
};



struct hknpMaterialPalette
{
    unsigned long long unk00;
    unsigned long long unk08;
    unsigned long long unk10;
    unsigned long long unk18;
    unsigned long long unk20;
    hknpMaterial* m_entries;
};

class hknpWorld
{
public:
    Block64 blk000;
    Block64 blk040;
    Block64 blk080;
    Block64 blk0c0;
    Block64 blk100;
    Block64 blk140;
    Block64 blk180;
    Block64 blk1c0;
    Block64 blk200;
    Block64 blk240;
    Block64 blk280;
    Block64 blk2c0;
    Block64 blk300;
    Block64 blk340;
    Block64 blk380;
    Block64 blk3c0;
    Block64 blk400;
    Block64 blk440;
    Block64 blk480;
    Block64 blk4c0;
    Block64 blk500;
    Block64 blk540;
    Block64 blk580;
    unsigned long long unk5c0;
    hknpMaterialPalette* m_materialPalette;
    unsigned long long unk5d0;
    unsigned long long unk5d8;
    unsigned long long unk5e0;
    unsigned long long unk5e8;
    unsigned long long unk5f0;
    unsigned long long unk5f8;
    Block64 blk600;
    Block64 blk640;
    unsigned long long unk680;
    unsigned long long unk688;
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;

    struct ReadGuard
    {
        hknpThreadSafetyCheck* check;
        ReadGuard(hknpThreadSafetyCheck* c) : check(c) { check->acquireReadAccess(); }
        ~ReadGuard() { check->releaseReadAccess(); }
    };

    const hknpMaterialPalette* getMaterialPalette() const
    {
        ReadGuard g(&m_threadSafetyCheck);
        return m_materialPalette;
    }
};

class hknpBSWorld : public hknpWorld
{
};

struct hknpRayCastQueryResult
{
    Block64 blk00;
    unsigned int m_hitBodyInfo_m_bodyId_m_value;
    struct hknpMaterialId { unsigned short v; bool isValid() const { return v != 0xffff; } } m_materialId;
    unsigned short unk46;
    unsigned long long unk48;
    unsigned long long unk50;
    unsigned long long unk58;
};

class bhkPickData
{
public:
    bool IsHitTriggerVolume(const hknpRayCastQueryResult& arResult) const;

    Block64 blk00;
    Block64 blk40;
    Block64 blk80;
    const hknpBSWorld* spCastWorld;
};

// src: PC_PDB_2019 0x141d73090
bool bhkPickData::IsHitTriggerVolume(const hknpRayCastQueryResult& arResult) const
{
    bool bResult = false;
    if (spCastWorld)
    {
        hknpRayCastQueryResult::hknpMaterialId matId = arResult.m_materialId;
        if (matId.isValid())
        {
            bResult = spCastWorld->getMaterialPalette()->m_entries[matId.v].m_triggerType != 0;
        }
    }
    return bResult;
}
}   // namespace ns_bhkPickData_IsHitTriggerVolume

// @f4 0x141d73120  bshavok/bhkWorld.cpp:2290
namespace ns_bhkPickData_IsMotionDynamic {
struct hknpRayCastQueryResult {
    char pad00[0x40];
    int32_t index;
};


struct hknpMotion {
    char pad00[0x40];
    uint32_t flags;
};

struct hknpBSWorld {
    char pad00[0x20];
    hknpMotion* motions;
    char pad28[0x668];
    hknpThreadSafetyCheck threadSafetyCheck;
};

class bhkPickData {
public:
    char pad00[0xc0];
    hknpBSWorld* spCastWorld;
    bool IsMotionDynamic(hknpRayCastQueryResult const& arResult) const;
};

void hknpThreadSafetyCheck_acquireReadAccess(void* check);
void hknpThreadSafetyCheck_releaseReadAccess(void* check);

// src: PC_PDB_2019 0x141d73120
bool bhkPickData::IsMotionDynamic(hknpRayCastQueryResult const& arResult) const
{
    hknpBSWorld* world = spCastWorld;
    bool result = false;
    if (world) {
        int64_t motionIndex = arResult.index;
        void* check = (uint8_t*)world + 0x690;
        hknpThreadSafetyCheck_acquireReadAccess(check);
        int64_t offset = motionIndex + motionIndex * 8;
        offset <<= 4;
        hknpMotion* motion = (hknpMotion*)((uint8_t*)world->motions + offset);
        hknpThreadSafetyCheck_releaseReadAccess(check);
        result = (uint8_t)(motion->flags >> 1) & 1;
    }
    return result;
}
}   // namespace ns_bhkPickData_IsMotionDynamic

// @f4 0x141d73190  bshavok/bhkWorld.cpp:183
namespace ns_onBodyBufferFullSignal {
// The record the query runs against.  src: reasoned name
struct QueryRecord
{
    char pad0[0x58];
    int m_iField58;  // +0x58
};

// Runs the query for the record.  src: reasoned name
void hknpBodyManager_relocateBodyBuffer(QueryRecord* aRecord, int* aOut, unsigned int aFlags, int aLimit);

// Starts the query for the record with the raised limit.  src: reasoned name
void onBodyBufferFullSignal(void* aUnused, QueryRecord* aRecord)
{
    int out;
    hknpBodyManager_relocateBodyBuffer(aRecord, &out, 0, aRecord->m_iField58 + 0x1000);
}
}   // namespace ns_onBodyBufferFullSignal

// @f4 0x141d731c0  bshavok/bhkWorld.cpp:192
namespace ns_onMotionBufferFullSignal {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x24];
	unsigned int u24;
};

struct Local10
{
	char pad00[0x8];
};

void hknpMotionManager_relocateMotionBuffer(Arg1*, void*, unsigned int, unsigned int);

void onMotionBufferFullSignal(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	hknpMotionManager_relocateMotionBuffer(apArg1, &kLocal10, 0, apArg1->u24 + 0x1000);
}
}   // namespace ns_onMotionBufferFullSignal

// @f4 0x141d731f0  bshavok/bhkWorld.cpp:201
namespace ns_onConstarintBufferFullSignal {
struct Arg1;
struct Local10;

struct Arg1
{
	char pad00[0x20];
	unsigned int u20;
};

struct Local10
{
	char pad00[0x8];
};

void hknpConstraintManager_relocateConstraintBuffer(Arg1*, void*, unsigned int, unsigned int);

void onConstarintBufferFullSignal(void*, Arg1* apArg1)
{
	Local10 kLocal10;
	hknpConstraintManager_relocateConstraintBuffer(apArg1, &kLocal10, 0, apArg1->u20 + 0x1000);
}
}   // namespace ns_onConstarintBufferFullSignal

// @f4 0x141d73220  bshavok/bhkWorld.cpp:210
namespace ns_onBreakableConstraintForceExceeded {
struct hknpConstraintIdDiscriminant;
typedef hkHandle<unsigned, 0x7fffffff, hknpConstraintIdDiscriminant> ConstraintHandle;
class hknpWorld { public: void disableConstraint(ConstraintHandle); };
struct ConstraintEntry { unsigned char unknown[8]; ConstraintHandle id; };

void onBreakableConstraintForceExceeded(hknpWorld** arInput, const ConstraintEntry* arEvent)
{
    (*arInput)->disableConstraint(arEvent->id);
}
}   // namespace ns_onBreakableConstraintForceExceeded

// @f4 0x141d73240  bshavok/bhkWorld.cpp:469
namespace ns_ProcessTaskScheduleFn {
// Same code as 0x14019c020 (matched). Original name unknown.
void bhkTaskSchedule_Process();

void ProcessTaskScheduleFn(void)
{
    bhkTaskSchedule_Process();
    return;
}
}   // namespace ns_ProcessTaskScheduleFn

// @f4 0x141d73250  bshavok/bhkWorld.cpp:540
namespace ns_BSClothJobs_KillSDM {
// src: PC_PDB_2019 0x141d73250
// void BSClothJobs::KillSDM()
// Original source file: BSHavok/bhkWorld.cpp

// The cloth system object: a vtable pointer at [0], the kill routine at slot 4.
class hkMemoryAllocator
{
public:
	virtual void Function0();
	virtual void Function1();
	virtual void Function2();
	virtual void Function3();
	virtual void Kill(void* pJobData, unsigned int uiCount);
};

extern char         hkContainerHeapAllocator_s_alloc;
extern void*        BSClothJobs_ClothJobA;
extern int          BSClothJobs_ClothJobA_m_size;
extern int          BSClothJobs_ClothJobA_m_capacityAndFlags;

namespace BSClothJobs
{
	struct JobFlags
	{
		unsigned int uiCount : 30;
		unsigned int uiKill  : 2;
	};

	void KillSDM();
}

void BSClothJobs::KillSDM()
{
	int iFlags = BSClothJobs_ClothJobA_m_capacityAndFlags;
	BSClothJobs_ClothJobA_m_size = 0;
	if (iFlags >= 0) {
		((hkMemoryAllocator*)&hkContainerHeapAllocator_s_alloc)->Kill(BSClothJobs_ClothJobA, (iFlags & 0x3fffffff) * 64);
	}
	BSClothJobs_ClothJobA = 0;
	BSClothJobs_ClothJobA_m_capacityAndFlags = (int)0x80000000;
}
}   // namespace ns_BSClothJobs_KillSDM

// @f4 0x141d739d0  bshavok/bhkWorld.cpp:955
namespace ns_bhkSystemFree {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkSystemFree(void* p)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, p, true);
}
}   // namespace ns_bhkSystemFree

// @f4 0x141d73f30  bshavok/bhkWorld.cpp:2051
namespace ns_bhkWorld_lambda_d08994a9_operator_call {
struct RefCounted {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
    void* owner;
};

struct Object {
    uint8_t unk00[0x100];
    RefCounted* ptr;
};

typedef void (*FUN_VTABLE_DTOR)(void*);
typedef void (*FUN_VTABLE_DETACH)(void*, void*);

extern "C" int32_t bhkWorld_lambda_d08994a9_operator_call(Object* self, Object* apObj)
{
    RefCounted* obj = apObj->ptr;
    if (obj != nullptr) {
        apObj->ptr = nullptr;
        if (_InterlockedDecrement(&obj->refCount) == 0) {
            FUN_VTABLE_DTOR dtor =
                reinterpret_cast<FUN_VTABLE_DTOR>(obj->vtable[1]);
            dtor(obj);
        }
    }
    RefCounted* obj2 = apObj->ptr;
    if (obj2 != nullptr && obj2->owner != apObj) {
        FUN_VTABLE_DETACH detach =
            reinterpret_cast<FUN_VTABLE_DETACH>(
                obj2->vtable[0x140 / 8]);
        detach(obj2, apObj);
    }
    return BSVisit::Continue;
}
}   // namespace ns_bhkWorld_lambda_d08994a9_operator_call

// @f4 0x141d73f90  bshavok/bhkWorld.cpp:2054
namespace ns_bhkWorld_lambda_d08994a9_helper_func_cdecl {
struct NiAVObject;

struct NiCollisionObject {
    virtual void Unk00();
    virtual void DeleteThis();
    virtual void GetRTTI();
    virtual void Unk18();
    virtual void Unk20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetSceneGraphObject(NiAVObject* obj);

    volatile long refCount;
    uint32_t unk0c;
    NiAVObject* m_pkSceneObject;
};

struct NiAVObject {
    uint8_t unk00[0x100];
    NiCollisionObject* m_spCollisionObject;
};

extern "C" uint32_t bhkWorld_lambda_d08994a9_helper_func_cdecl(NiAVObject* apObj)
{
    NiCollisionObject* p = apObj->m_spCollisionObject;
    if (p != nullptr) {
        apObj->m_spCollisionObject = nullptr;
        if (_InterlockedDecrement(&p->refCount) == 0) {
            p->DeleteThis();
        }
    }
    NiCollisionObject* q = apObj->m_spCollisionObject;
    if (q != nullptr && q->m_pkSceneObject != apObj) {
        q->SetSceneGraphObject(apObj);
    }
    return BSVisit::Continue;
}
}   // namespace ns_bhkWorld_lambda_d08994a9_helper_func_cdecl

// @f4 0x141d74010  bshavok/bhkWorld.cpp:2855
namespace ns_bhkWorld_lambda_6efd7864_operator_call {
struct hknpBodyId
{
    uint32_t m_serialAndIndex;

    bool isValid() const { return m_serialAndIndex != 0x7fffffff; }
    int32_t getIndex() const { return static_cast<int32_t>(m_serialAndIndex); }
};

struct hknpThreadSafetyCheck
{
    void acquireReadAccess();
    void releaseReadAccess();

    struct ReadAccess
    {
        hknpThreadSafetyCheck& m_check;
        ReadAccess(hknpThreadSafetyCheck& check) : m_check(check) { m_check.acquireReadAccess(); }
        ~ReadAccess() { m_check.releaseReadAccess(); }
    };
};

struct hknpBody
{
    uint64_t unk00[8];
    uint8_t m_flags;
    uint8_t unk41[0x4f];
};

struct hknpWorld
{
    enum RebuildCachesMode
    {
        kRebuildNone = 0
    };

    uint64_t unk00[4];
    hknpBody* m_bodies;
    uint32_t m_bodySize;
    uint32_t m_bodyCapacityAndFlags;
    uint8_t unk30[0x660];
    hknpThreadSafetyCheck m_threadSafety;

    void activateBody(hknpBodyId bodyId);

    int isBodyValid(hknpBodyId bodyId)
    {
        hknpThreadSafetyCheck::ReadAccess guard(m_threadSafety);
        return bodyId.isValid()
            && static_cast<uint32_t>(bodyId.getIndex()) < (m_bodyCapacityAndFlags & 0x3fffffff)
            && (m_bodies[bodyId.getIndex()].m_flags & 3) != 0;
    }
};

struct ActivateBody
{
    hknpWorld* world;
    int bhkWorld_lambda_6efd7864_operator_call(hknpBodyId aBodyId) const;
};

// src: PC_PDB_2019 0x141d74010
int ActivateBody::bhkWorld_lambda_6efd7864_operator_call(hknpBodyId aBodyId) const
{
    if (world->isBodyValid(aBodyId))
        world->activateBody(aBodyId);
    return BSContainer::Continue;
}
}   // namespace ns_bhkWorld_lambda_6efd7864_operator_call

// @f4 0x141d740b0  bshavok/bhkWorld.cpp:2980
namespace ns_DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_executeCommand {
class hknpWorld;

template <class T> class hkSignal1 {
public:
    void fire(T flags);
};

class hknpShapeSignals {
public:
    hkSignal1<hkUint8> m_shapeMutated;
};

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode : int;
    virtual hknpShapeType::Enum getType() const;
    virtual int calcSize() const;
    virtual void calcAabb(const hkTransformf&, hkAabb&) const;
    virtual hknpShapeSignals* getMutationSignals();

    hkUint32 shapeProperties;
    hkReal m_convexRadius;
    hkUint8 remainingShapeData[0x18];
};



class hknpScaledConvexShape : public hknpShape {
public:
    const hknpConvexShape* m_childShape;
    hkVector4f m_scale;
    hkVector4f m_translation;
};

class hknpShapeUtil {
public:
    static void calcScalingParameters(hknpShapeType::Enum, const hkcdVertex* __restrict, int,
        hknpShape::ScaleMode, hkVector4f* __restrict, float* __restrict, hkVector4f* __restrict);
};

namespace DeferredPhysicsWorld {
    struct hknpBSScaleConvexShapeCommand : hknpApiCommand {
        hkVector4f m_scale;
        hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
        hknpShape::ScaleMode m_scaleMode;
        void executeCommand(hknpWorld*) const;
    };
}

// src: PC_PDB_2019 0x141d740b0
void DeferredPhysicsWorld::hknpBSScaleConvexShapeCommand::executeCommand(hknpWorld*) const {
    hknpScaledConvexShape& shape = *spScaledConvexShape.val();
    const hknpConvexShape& child = *shape.m_childShape;
    // Q14: Bind the in/out radius and snapshot the mode before copying the scale.
    hkReal& radius = shape.m_convexRadius;
    const hknpShape::ScaleMode mode = m_scaleMode;

    shape.m_scale = m_scale;
    radius = child.m_convexRadius;
    hknpShapeUtil::calcScalingParameters(child.getType(), child.m_vertices.begin(),
        child.m_vertices.m_size, mode, &shape.m_scale, &radius, &shape.m_translation);

    hkVector4f scaleX;
    scaleX.setBroadcast<0>(shape.m_scale);
    shape.m_scale.setInt24W(scaleX.equal(shape.m_scale).allAreSet<hkVector4ComparisonMask::MASK_XYZ>());

    if (shape.getMutationSignals())
        shape.getMutationSignals()->m_shapeMutated.fire(3);
}
}   // namespace ns_DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_executeCommand

// @f4 0x141d746e0  bshavok/bhkWorld.cpp:3104
namespace ns_bhkWorld_lambda_dfcf8f7c_operator_call {

// BSReadWriteLock::LockWrite (named after its bound neighbours TryLockWrite/UnlockWrite).
void BSReadWriteLock_LockForWrite(BSReadWriteLock* lock);

// Visitor step: takes the write lock that sits at offset 0x6D8 of the visited object, and asks to keep going.
uint32_t bhkWorld_lambda_dfcf8f7c_operator_call(void* visitor, char* apWorld)
{
    BSReadWriteLock_LockForWrite(reinterpret_cast<BSReadWriteLock*>(apWorld + 0x6d8));
    return BSContainer::Continue;
}
}   // namespace ns_bhkWorld_lambda_dfcf8f7c_operator_call

// @f4 0x141d74700  bshavok/bhkWorld.cpp:3104
namespace ns_bhkWorld_lambda_dfcf8f7c_helper_func_cdecl {

struct hknpBSWorld
{
	char pad00[0x6d8];
	BSReadWriteLock WorldLock;
};
void BSReadWriteLock_LockForWrite(void* apThis);

int bhkWorld_lambda_dfcf8f7c_helper_func_cdecl(hknpBSWorld* apWorld)
{
	BSReadWriteLock_LockForWrite(&apWorld->WorldLock);
	return BSContainer::Continue;
}
}   // namespace ns_bhkWorld_lambda_dfcf8f7c_helper_func_cdecl

// @f4 0x141d74730  bshavok/bhkWorld.cpp:3152
namespace ns_bhkWorld_lambda_7f50d2d3_operator_call {

union ReferenceWord
{
    long raw;
    struct
    {
        uint32_t count : 16;
        uint32_t memSize : 16;
    } bits;
};

class hkReferencedObject
{
public:
    virtual ~hkReferencedObject();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThisReferencedObject();

    union
    {
        long memSizeAndRefCount;
        struct
        {
            uint16_t refCount;
            uint16_t memSize;
        } halves;
    };

    void RemoveReference()
    {
        if (halves.memSize != 0)
        {
            long oldValue;
            long newValue;
            do
            {
                oldValue = memSizeAndRefCount;
                ReferenceWord word;
                word.raw = oldValue;
                word.bits.count = word.bits.count - 1;
                newValue = word.raw;
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if (static_cast<uint16_t>(newValue) == 0)
                DeleteThisReferencedObject();
        }
    }
};

class LockedWorld : public hkReferencedObject
{
public:
    BSReadWriteLock& GetLock() { return *reinterpret_cast<BSReadWriteLock*>(reinterpret_cast<uint8_t*>(this) + 0x6d8); }
};

struct WorldUnlocker
{
    int bhkWorld_lambda_7f50d2d3_operator_call(LockedWorld* world);
};

int WorldUnlocker::bhkWorld_lambda_7f50d2d3_operator_call(LockedWorld* apWorld)
{
    apWorld->GetLock().UnlockWrite();
    apWorld->RemoveReference();
    return BSContainer::Continue;
}
}   // namespace ns_bhkWorld_lambda_7f50d2d3_operator_call

// @f4 0x141d74790  bshavok/bhkWorld.cpp:3152
namespace ns_bhkWorld_lambda_7f50d2d3_helper_func_cdecl {

class hkReferencedObject
{
public:
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void Destroy();

    union
    {
        volatile long state;        // 0x08
        struct
        {
            uint16_t count;
            uint16_t extra;
        };
    };

    void Release() throw()
    {
        if (extra)
        {
            long old, desired;
            do
            {
                old = state;
                desired = old ^ (((old - 1) ^ old) & 0xffff);
            } while (_InterlockedCompareExchange(&state, desired, old) != old);
            if ((desired & 0xffff) == 0)
                Destroy();
        }
    }
};

class hknpBSWorld : public hkReferencedObject
{
public:
    char pad[0x6d8 - 0x10];
    BSReadWriteLock lock;           // 0x6d8

    int bhkWorld_lambda_7f50d2d3_helper_func_cdecl() throw();
};

int hknpBSWorld::bhkWorld_lambda_7f50d2d3_helper_func_cdecl() throw()
{
    lock.UnlockWrite();
    Release();
    return BSContainer::Continue;
}
}   // namespace ns_bhkWorld_lambda_7f50d2d3_helper_func_cdecl

// @f4 0x141d74a00  bscore/BSCRC32.h:107
extern "C" {
void BSCRC32_GenerateCRC_uint64(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_hknpBSWorld_bhkWorld: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_hknpBSWorld_bhkWorld(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *value, seed);
    return hash;
}

// @f4 0x141d74a20  bscore/BSCRC32.h:96
namespace ns_BSCRC32_CRC_hknpBSWorld_BSIntToType {
void BSCRC32_GenerateCRC_uint64(uint32_t*, uint64_t, uint32_t);

uint32_t BSCRC32_CRC_hknpBSWorld_BSIntToType(uint64_t* aData, uint32_t aInitialValue, uint32_t count)
{
    uint32_t uiCRC;
    BSCRC32_GenerateCRC_uint64(&uiCRC, *aData, aInitialValue);
    return uiCRC;
}
}   // namespace ns_BSCRC32_CRC_hknpBSWorld_BSIntToType

// @f4 0x141d74a40  bscore/bstarrayalg.h:197
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_bhkIWorldStepListener(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}

// @f4 0x141d74a90  bscore/bstarrayalg.h:220
namespace ns_Find_bhkIWorldStepListener_BSTArrayHeapAllocator_bhkIWorldStepListener {
// A qword array with its element count. The element data pointer is at offset 0
// and the count at offset 0x10; the layout follows from the search's accesses.
struct QwordArray {
    uint64_t* data;    // +0x00
    uint64_t unk08;    // +0x08
    uint32_t count;    // +0x10
};

// Returns the index of the first element equal to *value, or -1 if absent.
int Find_bhkIWorldStepListener_BSTArrayHeapAllocator_bhkIWorldStepListener(QwordArray* arArray, uint64_t* arValue) {
    int found = -1;
    uint32_t i = 0;
    while (i < arArray->count && found == -1) {
        if (arArray->data[i] == *arValue) {
            found = static_cast<int>(i);
        }
        ++i;
    }
    return found;
}
}   // namespace ns_Find_bhkIWorldStepListener_BSTArrayHeapAllocator_bhkIWorldStepListener

// @f4 0x141d74ae0  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_6efd7864 {
void BSTScatterTableBase_ForEachImpl_lambda_6efd7864(void* self, void** value);

void BSTSetBase_ForEach_hknpBodyId(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_6efd7864((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_6efd7864

// @f4 0x141d74b00  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_7f50d2d3 {
void BSTScatterTableBase_ForEachImpl_lambda_7f50d2d3(void* self, void** value);

void BSTSetBase_ForEach_hknpBSWorld(void* self, void* arFunctor)
{
    void* saved = arFunctor;
    BSTScatterTableBase_ForEachImpl_lambda_7f50d2d3((uint8_t*)self + 8, &saved);
}
}   // namespace ns_BSTSetBase_ForEach_lambda_7f50d2d3

// @f4 0x141d74b20  bscore/bstset.h:102
namespace ns_BSTSetBase_ForEach_lambda_dfcf8f7c {
extern "C" void BSReadWriteLock_LockForWrite(void* sub);
struct Entry {
    uint8_t* key;
    Entry* next;
};

struct Iter {
    Entry* cur;
    Entry* end;

    Iter(Entry* entries, uint32_t cap) : cur(0), end(0) {
        if (entries) {
            cur = entries;
            end = entries + cap;
            bool go = true;
            while (go) {
                if (cur >= end || cur->next) {
                    go = false;
                } else {
                    ++cur;
                }
            }
        }
    }

    void Advance() {
        do {
            ++cur;
        } while (cur < end && !cur->next);
    }
};

struct Table {
    uint8_t pad0[0xC];
    uint32_t cap;
    uint8_t pad1[0x18];
    Entry* entries;

    Iter Begin() const {
        return Iter(entries, cap);
    }

    Entry* End() const {
        return entries ? entries + cap : 0;
    }
};

// Iterates occupied hash-table entries and invokes the entry callback.
// src: PC_PDB_2019 0x141d74b20
void TraverseEntries(Table* table) {
    Iter it = table->Begin();
    Entry* end = table->End();
    while (it.cur != end) {
        BSReadWriteLock_LockForWrite(it.cur->key + 0x6d8);
        it.Advance();
    }
}
}   // namespace ns_BSTSetBase_ForEach_lambda_dfcf8f7c

// @f4 0x141d74bc0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6efd7864 {
struct hknpBodyId { int m_value; };
struct ScatterEntry { hknpBodyId value; int reserved; uint64_t key; };
struct ScatterTable {
    char reserved0[4];
    uint32_t entryCount;
    char reserved1[0x20 - 8];
    ScatterEntry* pTable;
};
// src: Havok Content Tools 2012.1.0
struct hknpBody { char reserved0[0x40]; uint8_t flags; char reserved1[0x90 - 0x41]; };
// src: Havok Content Tools 2012.1.0
struct hknpWorld {
    char reserved0[0x20];
    hknpBody* bodies;
    char reserved1[4];
    uint32_t numBodies;
    char reserved2[0x690 - 0x30];
    hknpThreadSafetyCheck threadSafetyCheck;
    void activateBody(hknpBodyId id);  // 0x1414c08d0
};
struct ForEachFunctor { hknpWorld** world; };
struct CheckPtr { hknpThreadSafetyCheck* p; };

// src: PC_PDB_2019 0x141d74bc0
void BSTScatterTableBase_ForEachImpl_lambda_6efd7864(const ScatterTable* table, const ForEachFunctor& aFunctor)
{
    ScatterEntry* const base = table->pTable;
    ScatterEntry* entry = 0;
    ScatterEntry* end = 0;
    if (base) {
        end = base + table->entryCount;
        entry = base;
        while (entry < end ? entry->key == 0 : false)
            ++entry;
    }
    ScatterEntry* loopEnd;
    if (table->pTable)
        loopEnd = base + table->entryCount;
    else
        loopEnd = 0;
    if (entry == loopEnd)
        return;

    do {
        hknpWorld** captured = aFunctor.world;
        hknpBodyId id = entry->value;
        hknpWorld* world = *captured;
        CheckPtr check = {&world->threadSafetyCheck};
        check.p->acquireReadAccess();

        int activate;
        if (id.m_value != 0x7fffffff &&
            static_cast<uint32_t>(id.m_value) < (world->numBodies & 0x3fffffffu) &&
            (world->bodies[id.m_value].flags & 3))
            activate = true;
        else
            activate = false;

        check.p->releaseReadAccess();
        if (activate)
            (*captured)->activateBody(id);

        do {
            ++entry;
        } while (entry < end && entry->key == 0);
    } while (entry != loopEnd);
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_6efd7864

// @f4 0x141d74cd0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7f50d2d3 {
// src: PC_PDB_2019 0x141d74cd0


// The Havok world of the game: a reference-counted object that carries a lock at +0x6d8.
class hknpBSWorld : public hkReferencedObject
{
public:
	uint64_t m_bodyManager_m_world;
	uint64_t m_bodyManager_m_motionManager;
	uint64_t m_bodyManager_m_bodies_m_data;
	uint64_t unk028;
	uint64_t unk030;
	uint64_t m_bodyManager_m_previousAabbs_m_data;
	uint64_t unk040;
	uint64_t m_bodyManager_m_bodyNames_m_data;
	uint64_t unk050;
	uint64_t m_bodyManager_m_propertyMap_m_elem;
	uint64_t unk060;
	uint64_t unk068;
	uint64_t unk070;
	uint64_t m_bodyManager_m_activeBodyIds_m_data;
	uint64_t unk080;
	uint64_t m_bodyManager_m_bodyIdToCellIndexMap_m_data;
	uint64_t unk090;
	uint64_t m_bodyManager_m_scheduledBodyChanges_m_data;
	uint64_t unk0a0;
	uint64_t m_bodyManager_m_scheduledBodyChangeIndices_m_data;
	uint64_t unk0b0;
	uint64_t m_bodyManager_m_bodiesToAddAsActive_m_data;
	uint64_t unk0c0;
	uint64_t m_bodyManager_m_bodiesToAddAsInactive_m_data;
	uint64_t unk0d0;
	uint64_t m_motionManager_m_bodyManager;
	uint64_t m_motionManager_m_motions_m_data;
	uint64_t unk0e8;
	uint64_t unk0f0;
	uint64_t unk0f8;
	uint64_t unk100;
	uint64_t m_motionManager_m_activeMotionGrid_m_data;
	uint64_t unk110;
	uint64_t unk118;
	uint64_t m_constraintManager_m_world;
	uint64_t m_constraintManager_m_constraintBuffer;
	uint64_t unk130;
	uint64_t unk138;
	uint64_t unk140;
	uint64_t unk148;
	uint64_t m_modifierManager;
	uint64_t m_persistentStreamAllocator_m_pntr;
	uint64_t m_stepLocalStreamAllocator;
	uint64_t m_simulation;
	uint64_t m_spaceSplitter;
	uint64_t m_broadPhase;
	uint64_t unk180;
	uint64_t unk188;
	uint64_t unk190;
	uint64_t unk198;
	uint64_t unk1a0;
	uint64_t unk1a8;
	uint64_t unk1b0;
	uint64_t unk1b8;
	uint64_t unk1c0;
	uint64_t unk1c8;
	uint64_t unk1d0;
	uint64_t unk1d8;
	uint64_t unk1e0;
	uint64_t unk1e8;
	uint64_t m_collisionCacheManager;
	uint64_t m_collisionDispatcher;
	uint64_t m_collisionQueryDispatcher;
	uint64_t unk208;
	uint64_t m_lastFrameContactData_m_allocator;
	uint64_t unk218;
	uint64_t m_lastFrameContactData_m_blockStreamPpu;
	uint64_t unk228;
	uint64_t m_lastFrameContactData_m_blocks_m_data;
	uint64_t unk238;
	uint64_t unk240;
	uint64_t unk248;
	uint64_t unk250;
	uint64_t unk258;
	uint64_t unk260;
	uint64_t unk268;
	uint64_t unk270;
	uint64_t unk278;
	uint64_t unk280;
	uint64_t unk288;
	uint64_t unk290;
	uint64_t unk298;
	uint64_t unk2a0;
	uint64_t unk2a8;
	uint64_t unk2b0;
	uint64_t unk2b8;
	uint64_t unk2c0;
	uint64_t unk2c8;
	uint64_t unk2d0;
	uint64_t unk2d8;
	uint64_t unk2e0;
	uint64_t unk2e8;
	uint64_t unk2f0;
	uint64_t unk2f8;
	uint64_t unk300;
	uint64_t unk308;
	uint64_t unk310;
	uint64_t m_contactSolver;
	uint64_t m_constraintAtomSolver;
	uint64_t unk328;
	uint64_t unk330;
	uint64_t unk338;
	uint64_t unk340;
	uint64_t unk348;
	uint64_t unk350;
	uint64_t unk358;
	uint64_t unk360;
	uint64_t unk368;
	uint64_t unk370;
	uint64_t unk378;
	uint64_t unk380;
	uint64_t unk388;
	uint64_t unk390;
	uint64_t unk398;
	uint64_t unk3a0;
	uint64_t unk3a8;
	uint64_t unk3b0;
	uint64_t unk3b8;
	uint64_t unk3c0;
	uint64_t unk3c8;
	uint64_t unk3d0;
	uint64_t unk3d8;
	uint64_t unk3e0;
	uint64_t unk3e8;
	uint64_t unk3f0;
	uint64_t unk3f8;
	uint64_t unk400;
	uint64_t unk408;
	uint64_t unk410;
	uint64_t unk418;
	uint64_t unk420;
	uint64_t unk428;
	uint64_t unk430;
	uint64_t unk438;
	uint64_t unk440;
	uint64_t unk448;
	uint64_t unk450;
	uint64_t unk458;
	uint64_t unk460;
	uint64_t unk468;
	uint64_t unk470;
	uint64_t m_solverVelocities_m_data;
	uint64_t unk480;
	uint64_t m_solverSumVelocities_m_data;
	uint64_t unk490;
	uint64_t unk498;
	uint64_t m_deactivationManager;
	uint64_t unk4a8;
	uint64_t m_signals_m_worldDestroyed_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_worldShifted_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyBufferFull_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyBufferChanged_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyCreated_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyAdded_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyRemoved_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyDestroyed_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_motionBufferFull_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_motionBufferChanged_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_motionCreated_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_motionDestroyed_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_staticBodyMoved_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodySwitchStaticDynamic_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyAttached_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyDetached_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyShapeChanged_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_bodyChanged_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_constraintBufferFull_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_constraintBufferChanged_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_constraintCreated_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_constraintDestroyed_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_constraintEnabled_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_constraintDisabled_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_immediateConstraintAdded_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_preCollide_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_postCollide_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_preSolve_m_slots_m_ptrAndInt;
	uint64_t m_signals_m_postSolve_m_slots_m_ptrAndInt;
	uint64_t m_commandDispatcher;
	uint64_t m_traceDispatcher_m_pntr;
	uint64_t m_userData;
	uint64_t unk5b0;
	uint64_t unk5b8;
	uint64_t m_defaultModifierSet_m_pntr;
	uint64_t m_materialLibrary_m_pntr;
	uint64_t m_motionPropertiesLibrary_m_pntr;
	uint64_t m_qualityLibrary_m_pntr;
	uint64_t m_dirtyMaterials_m_storage_m_words_m_data;
	uint64_t unk5e8;
	uint64_t unk5f0;
	uint64_t m_dirtyQualities_m_storage_m_words_m_data;
	uint64_t unk600;
	uint64_t unk608;
	uint64_t m_shapeManager_m_mutableShapeInfos_m_data;
	uint64_t unk618;
	uint64_t m_shapeManager_m_freeMutableShapeInfos_m_data;
	uint64_t unk628;
	uint64_t unk630;
	uint64_t m_shapeTagCodec_m_pntr;
	uint64_t m_nullShapeTagCodec;
	uint64_t m_eventDispatcher_m_pntr;
	uint64_t m_internalPhysicsCommandDispatcher_m_pntr;
	uint64_t unk658;
	uint64_t m_postCollideTask;
	uint64_t m_postSolveTask;
	uint64_t unk670;
	uint64_t m_simulationContext;
	uint64_t m_actionManager;
	uint64_t unk688;
	uint64_t unk690;
	uint64_t m_threadSafetyCheck_m_criticalSection_m_section_DebugInfo;
	uint64_t unk6a0;
	uint64_t m_threadSafetyCheck_m_criticalSection_m_section_OwningThread;
	uint64_t m_threadSafetyCheck_m_criticalSection_m_section_LockSemaphore;
	uint64_t m_threadSafetyCheck_m_criticalSection_m_section_SpinCount;
	uint64_t unk6c0;
	uint64_t unk6c8;
	uint64_t unk6d0;
	BSReadWriteLock lock;  // 6d8
};

struct SetEntry
{
	hknpBSWorld* key;  // 00
	unsigned __int64 next;       // 08: zero when the slot is free
};

struct SetTable
{
	static bool Skippable(const SetEntry* p, const SetEntry* e) { return p < e && p->next == 0; }

	unsigned int unk00;
	unsigned int size;  // 04
	unsigned __int64 unk08;
	unsigned __int64 unk10;
	unsigned __int64 unk18;
	SetEntry* entries;  // 20

	void BSTScatterTableBase_ForEachImpl_lambda_7f50d2d3() const;
};

void SetTable::BSTScatterTableBase_ForEachImpl_lambda_7f50d2d3() const
{
	SetEntry* last = 0;
	SetEntry* it = 0;
	SetEntry* end = 0;
	if (entries) {
		end = entries + size;
		it = entries;
		while (Skippable(it, end))
			++it;
	}
	if (entries)
		last = entries + size;
	for (; it != last;) {
		hknpBSWorld* world = it->key;
		world->lock.UnlockWrite();
		world->removeReference();
		do
			++it;
		while (it < end && it->next == 0);
	}
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_7f50d2d3

// @f4 0x141d74da0  bscore/BSTScatterTable.h:1505
namespace ns_BSTScatterTableBase_ForEachImpl_lambda_dfcf8f7c {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager MemoryManager_Instance_cbuffer;
// Its init state (2 when ready).  src: reasoned
extern uint32_t MemoryManager_Instance_uiinitFence;

inline MemoryManager& GetMemoryManager()
{
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    return MemoryManager_Instance_cbuffer;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}


// A lock that many readers or one writer can hold.  src: RTTI; layout src: reasoned (8 bytes)
class BSReadWriteLock {
public:
    // BSReadWriteLock::LockForWrite  // src: modding community (Buffout 4 PDB)
    void BSReadWriteLock_LockForWrite();

    uint32_t writerThread;
    volatile int32_t lockValue;
};

// A physics world.  src: RTTI; layout src: reasoned (lock at +0x6d8)
class hknpBSWorld {
public:
    uint8_t pad000[0x6d8];
    BSReadWriteLock lock;
};

// A hash table: a set of physics worlds.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class WorldSet {
public:
    struct Entry {
        hknpBSWorld* key;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<BSTSetBase<BSTSetTraits<hknpBSWorld*,BSTScatterTableDefaultHashPolicy,BSTScatt  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_lambda_dfcf8f7c(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// SetForEachConstShimFunctor<_lambda_dfcf8f7c4caefce714415872774ce214_>: write-locks each world (the lambda's type
// has no name in C++).
struct LockWorldsDfcf8f7c {
    BSContainer::ForEachResult operator()(hknpBSWorld* const& world)
    {
        world->lock.BSReadWriteLock_LockForWrite();
        return BSContainer::kContinue;
    }
};

// Calls the functor on each used entry until it says to stop.
template <>
void WorldSet::BSTScatterTableBase_ForEachImpl_lambda_dfcf8f7c<LockWorldsDfcf8f7c>(LockWorldsDfcf8f7c& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace ns_BSTScatterTableBase_ForEachImpl_lambda_dfcf8f7c

// @f4 0x141d74e40  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bhkCharProxyController {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_bhkCharProxyController(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bhkCharProxyController

// @f4 0x141d74f00  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_bhkCharRigidBodyController {
struct PoolAllocator;

extern int MemoryManager_Instance_uiinitFence;
extern PoolAllocator MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_bhkCharRigidBodyController(PoolOwner* owner, void (*aFunctor)(PoolEntry*, void*), bool abFreeMemory)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                aFunctor(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (abFreeMemory) {
            PoolEntry* block = owner->entries;
            if (MemoryManager_Instance_uiinitFence != 2) {
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            }
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_bhkCharRigidBodyController

// @f4 0x141d74fc0  bscore/BSTScatterTable.h:962
namespace ns_BSTScatterTableBase_KillTable_hknpBSWorld {
struct Entry {
    void* field_00;
    void* payload;
};

struct EntryTable {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    uint64_t EntryPages_Root_pVoidPrev;
    uint64_t EntryPages_Root_pVoidNext;
    Entry* entries;
};

extern uint32_t MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;
void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, int flags);

// Runs a callback on every occupied entry, clears it, and optionally frees the storage.
void BSTScatterTableBase_KillTable_hknpBSWorld(EntryTable* table, void (*aFunctor)(Entry*, Entry*), bool abFreeMemory)
{
    Entry* entry = table->entries;
    if (entry) {
        uint32_t remaining = table->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->payload) {
                    aFunctor(entry, entry);
                    entry->payload = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (abFreeMemory) {
            void* memory = table->entries;
            if (MemoryManager_Instance_uiinitFence != 2)
                MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
            MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
            table->count = 0;
            table->entries = 0;
        }
    } else {
        table->count = 0;
    }
    table->field_08 = table->count;
    table->field_0c = table->count;
}
}   // namespace ns_BSTScatterTableBase_KillTable_hknpBSWorld

// @f4 0x141d75080  bscore/BSTScatterTable.h:527
namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_hknpBSWorld {
struct ScatterEntry {
    uint64_t key;
    ScatterEntry* next;
    ScatterEntry(const uint64_t& newKey, ScatterEntry* nextEntry)
        : key(newKey), next(nextEntry) {}
};

struct ScatterTable;
extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_hknpBSWorld(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC_uint64(uint32_t* outHash, uint64_t key, uint32_t seed);

struct ScatterTable {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry* sentinel;
    int SetAtIfNotPresent(ScatterEntry* entries, uint32_t hash, const uint64_t* key);
};

// src: PC_PDB_2019 0x141d75080
int ScatterTable::SetAtIfNotPresent(ScatterEntry* entries, uint32_t auiHashValue, const uint64_t* aKey) {
    int result = 0;
    if (entries) {
        ScatterEntry* entry = &entries[auiHashValue & (capacity - 1)];
        if (!entry->next) {
            new (entry) ScatterEntry(*aKey, sentinel);
            --freeCount;
            result = 1;
        } else {
            ScatterEntry* cur = entry;
            do {
                if (cur->key == *aKey) {
                    result = -1;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);
            if (!result) {
                ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_hknpBSWorld(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_uint64(&existingHash, entry->key, 0);
                    ScatterEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        new (freeEntry) ScatterEntry(*aKey, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(ScatterEntry), entry, sizeof(ScatterEntry));
                        home->next = freeEntry;
                        new (entry) ScatterEntry(*aKey, sentinel);
                    }
                    result = 1;
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_SetAtIfNotPresent_hknpBSWorld

// @f4 0x141d751d0  bscore/BSTScatterTable.h:1098
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld_BSTSetKeyValuePolicy_BSTScatterTableKernel {
void BSCRC32_GenerateCRC_uint64(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);

struct HashMap
{
    uint32_t unk00;     // 00
    uint32_t capacity;  // 04
    uint64_t unk08;     // 08
    void* sentinel;     // 10
    uint64_t unk18;     // 18
    void* entries;      // 20

    int BSTScatterTableKernel_SetAtIfNotPresent_hknpBSWorld(void* a_entries, uint32_t a_hash, void** a_key, void* a_value, void* a_extra);
    void BSTScatterTableBase_Rehash_hknpBSWorld();
    static uint32_t CalculateHash(void* a_key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC_uint64(&hash, (uint64_t)a_key, 0);
        return hash;
    }

    bool BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld_BSTSetKeyValuePolicy_BSTScatterTableKernel(void** a_key, void* a_value, void* a_extra);
};

bool HashMap::BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld_BSTSetKeyValuePolicy_BSTScatterTableKernel(void** aKey, void* aValue, void* arPreviousValue)
{
    uint32_t hash = CalculateHash(*aKey);
    int result = BSTScatterTableKernel_SetAtIfNotPresent_hknpBSWorld(entries, hash, aKey, aValue, arPreviousValue);
    while (result == 0) {
        BSTScatterTableBase_Rehash_hknpBSWorld();
        result = BSTScatterTableKernel_SetAtIfNotPresent_hknpBSWorld(entries, hash, aKey, aValue, arPreviousValue);
    }
    return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld_BSTSetKeyValuePolicy_BSTScatterTableKernel

// @f4 0x141d75270  bshavok/bhkWorld.cpp:482
namespace ns_StepHelper_lambda_6bb8fd84 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct hkTask {
    virtual void slot_0();
    virtual void slot_1();
    virtual void getClassType();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t m_memSizeAndRefCount;
};

struct Entry {
    hkTask* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(hkTask* job)
{
    if (static_cast<uint16_t>(job->m_memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->m_memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&job->m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_6bb8fd84(Queue* arGraph, Pool* apJobList, uint32_t aTotalThreads, bool abThread)
{
    bool empty;
    do {
        empty = arGraph->count == 0;
        if (!empty) {
            if (arGraph->count == 1 && arGraph->entries[0].state == 1) {
                arGraph->entries[0].job->Run();
            } else {
                Batch schedule;
                bhkTaskSchedule_ctor(&schedule, arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t count = schedule.count;
                if (aTotalThreads < count)
                    count = aTotalThreads;
                schedule.signalCount = abThread ? count : 0;
                if (schedule.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, schedule.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(apJobList, &ProcessTaskScheduleFn, &schedule, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(apJobList, 0, !abThread);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&schedule);
            }
        }
        Entry* entries = arGraph->entries;
        for (int index = arGraph->count - 1; index >= 0; --index) {
            hkTask* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        arGraph->count = 0;
        arGraph->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_6bb8fd84

// @f4 0x141d75410  bshavok/bhkWorld.cpp:482
namespace ns_StepHelper_lambda_9506c988 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct hkTask {
    virtual void slot_0();
    virtual void slot_1();
    virtual void getClassType();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t m_memSizeAndRefCount;
};

struct Entry {
    hkTask* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(hkTask* job)
{
    if (static_cast<uint16_t>(job->m_memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->m_memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&job->m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_9506c988(Queue* arGraph, Pool* apJobList, uint32_t aTotalThreads, bool abThread)
{
    bool empty;
    do {
        empty = arGraph->count == 0;
        if (!empty) {
            if (arGraph->count == 1 && arGraph->entries[0].state == 1) {
                arGraph->entries[0].job->Run();
            } else {
                Batch schedule;
                bhkTaskSchedule_ctor(&schedule, arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t count = schedule.count;
                if (aTotalThreads < count)
                    count = aTotalThreads;
                schedule.signalCount = abThread ? count : 0;
                if (schedule.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, schedule.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(apJobList, &ProcessTaskScheduleFn, &schedule, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(apJobList, 0, !abThread);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&schedule);
            }
        }
        Entry* entries = arGraph->entries;
        for (int index = arGraph->count - 1; index >= 0; --index) {
            hkTask* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        arGraph->count = 0;
        arGraph->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_9506c988

// @f4 0x141d755b0  bshavok/bhkWorld.cpp:482
namespace ns_StepHelper_lambda_a931b903 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct hkTask {
    virtual void slot_0();
    virtual void slot_1();
    virtual void getClassType();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t m_memSizeAndRefCount;
};

struct Entry {
    hkTask* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(hkTask* job)
{
    if (static_cast<uint16_t>(job->m_memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->m_memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&job->m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_a931b903(Queue* arGraph, Pool* apJobList, uint32_t aTotalThreads, bool abThread)
{
    bool empty;
    do {
        empty = arGraph->count == 0;
        if (!empty) {
            if (arGraph->count == 1 && arGraph->entries[0].state == 1) {
                arGraph->entries[0].job->Run();
            } else {
                Batch schedule;
                bhkTaskSchedule_ctor(&schedule, arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t count = schedule.count;
                if (aTotalThreads < count)
                    count = aTotalThreads;
                schedule.signalCount = abThread ? count : 0;
                if (schedule.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, schedule.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(apJobList, &ProcessTaskScheduleFn, &schedule, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(apJobList, 0, !abThread);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&schedule);
            }
        }
        Entry* entries = arGraph->entries;
        for (int index = arGraph->count - 1; index >= 0; --index) {
            hkTask* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        arGraph->count = 0;
        arGraph->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_a931b903

// @f4 0x141d75750  bshavok/bhkWorld.cpp:482
namespace ns_StepHelper_lambda_b42a698c {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct hkTask {
    virtual void slot_0();
    virtual void slot_1();
    virtual void getClassType();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t m_memSizeAndRefCount;
};

struct Entry {
    hkTask* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(hkTask* job)
{
    if (static_cast<uint16_t>(job->m_memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->m_memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&job->m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_b42a698c(Queue* arGraph, Pool* apJobList, uint32_t aTotalThreads, bool abThread)
{
    bool empty;
    do {
        empty = arGraph->count == 0;
        if (!empty) {
            if (arGraph->count == 1 && arGraph->entries[0].state == 1) {
                arGraph->entries[0].job->Run();
            } else {
                Batch schedule;
                bhkTaskSchedule_ctor(&schedule, arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t count = schedule.count;
                if (aTotalThreads < count)
                    count = aTotalThreads;
                schedule.signalCount = abThread ? count : 0;
                if (schedule.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, schedule.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(apJobList, &ProcessTaskScheduleFn, &schedule, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(apJobList, 0, !abThread);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&schedule);
            }
        }
        Entry* entries = arGraph->entries;
        for (int index = arGraph->count - 1; index >= 0; --index) {
            hkTask* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        arGraph->count = 0;
        arGraph->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_b42a698c

// @f4 0x141d75c90  bshavok/bhkWorld.cpp:482
namespace ns_StepHelper_lambda_eb280a05 {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* handle, long releaseCount, long* previousCount);

struct hkTask {
    virtual void slot_0();
    virtual void slot_1();
    virtual void getClassType();
    virtual void DeleteThis();
    virtual void Run();
    uint32_t m_memSizeAndRefCount;
};

struct Entry {
    hkTask* job;
    int state;
    int field_0c;
};

struct Queue {
    Entry* entries;
    int count;
    int field_0c;
    int field_10;
    int field_14;
    int field_18;
};

struct Pool;

struct Group {
    uint8_t pad_00[0x38];
    void* handle;
};

void bhkTaskSchedule_ctor(Batch* batch, Queue* queue);
void BSJobs_JobList_Wait(Pool* pool);
void BSJobs_JobList_AddJob(Pool* pool, void* callback, Batch* batch, int flags);
void BSJobs_JobList_Submit(Pool* pool, int mode, bool wait);
void MemoryManager_AutoScrapBuffer_dtor(Batch* batch);

extern void* bhkTaskSchedule_TasksAvailSema;
extern Group* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern char ProcessTaskScheduleFn;

static inline void RemoveReference(hkTask* job)
{
    if (static_cast<uint16_t>(job->m_memSizeAndRefCount >> 16) != 0) {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = job->m_memSizeAndRefCount;
            newValue = (oldValue & 0xFFFF0000) | (((oldValue & 0xFFFF) - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&job->m_memSizeAndRefCount, newValue, oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0)
            job->DeleteThis();
    }
}

void StepHelper_lambda_eb280a05(Queue* arGraph, Pool* apJobList, uint32_t aTotalThreads, bool abThread)
{
    bool empty;
    do {
        empty = arGraph->count == 0;
        if (!empty) {
            if (arGraph->count == 1 && arGraph->entries[0].state == 1) {
                arGraph->entries[0].job->Run();
            } else {
                Batch schedule;
                bhkTaskSchedule_ctor(&schedule, arGraph);
                BSJobs_JobList_Wait(apJobList);
                uint32_t count = schedule.count;
                if (aTotalThreads < count)
                    count = aTotalThreads;
                schedule.signalCount = abThread ? count : 0;
                if (schedule.signalCount != 0) {
                    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102) {
                    }
                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, schedule.releaseCount, 0);
                }
                if (count != 0) {
                    uint64_t remaining = count;
                    do {
                        BSJobs_JobList_AddJob(apJobList, &ProcessTaskScheduleFn, &schedule, 0);
                        --remaining;
                    } while (remaining != 0);
                }
                BSJobs_JobList_Submit(apJobList, 0, !abThread);
                WaitForSingleObjectEx(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem->handle, 0xFFFFFFFF, 0);
                MemoryManager_AutoScrapBuffer_dtor(&schedule);
            }
        }
        Entry* entries = arGraph->entries;
        for (int index = arGraph->count - 1; index >= 0; --index) {
            hkTask* job = entries[index].job;
            if (job != 0)
                RemoveReference(job);
            entries[index].job = 0;
        }
        arGraph->count = 0;
        arGraph->field_18 = 0;
    } while (!empty);
}
}   // namespace ns_StepHelper_lambda_eb280a05

// @f4 0x141d75e30  bsmain/bsnodevisitation.h:431
namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9 {
struct NiAVObject;
struct SceneNode;

// Reference-counted base: the count follows the vtable and slot 1 frees the object.
struct NiRefObject
{
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if (_InterlockedDecrement(&m_uiRefCount) == 0)
            DeleteThis();
    }

    long m_uiRefCount;
};

// The object attached to a scene object at 0x100; it points back at its owner.
struct NiCollisionObject : NiRefObject
{
    virtual void GetRTTI();
    virtual void Slot18();
    virtual void Slot20();
    virtual void IsSwitchNode();
    virtual void IsFadeNode();
    virtual void IsMultiBoundNode();
    virtual void IsGeometry();
    virtual void IsTriStrips();
    virtual void IsTriShape();
    virtual void IsDynamicTriShape();
    virtual void IsSegmentedTriShape();
    virtual void IsSubIndexTriShape();
    virtual void IsNiGeometry();
    virtual void IsNiTriBasedGeom();
    virtual void IsNiTriShape();
    virtual void IsParticlesGeom();
    virtual void IsParticleSystem();
    virtual void IsLinesGeom();
    virtual void IsLight();
    virtual void IsBhkNiCollisionObject();
    virtual void IsBhkBlendCollisionObject();
    virtual void IsBhkRigidBody();
    virtual void IsBhkLimitedHingeConstraint();
    virtual void IsbhkNPCollisionObject();
    virtual void CreateClone();
    virtual void LoadBinary();
    virtual void LinkObject();
    virtual void RegisterStreamables();
    virtual void SaveBinary();
    virtual void IsEqual();
    virtual void ProcessClone();
    virtual void PostLinkObject();
    virtual void StreamCanSkip();
    virtual void GetStreamableRTTI();
    virtual void GetBlockAllocationSize();
    virtual void GetGroup();
    virtual void SetGroup();
    virtual void IsNiControllerManager();
    virtual void SetOwner(NiAVObject* owner);

    NiAVObject* m_pkSceneObject;
};

struct NiAVObject : NiRefObject
{
    virtual void GetRTTI();
    virtual void Slot18();
    virtual SceneNode* AsNode();

    void ClearAttached()
    {
        NiCollisionObject* old = attached;
        if (old != NULL)
        {
            attached = NULL;
            old->DecRefCount();
        }
        if (attached != NULL && attached->m_pkSceneObject != this)
            attached->SetOwner(this);
    }

    uint8_t unknown010[0xF0];
    NiCollisionObject* attached;
};

struct SceneNode : NiAVObject
{
    uint8_t unknown108[0x20];
    NiAVObject** children;
    unsigned short capacity;
    unsigned short childCount;
};

int BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9(NiAVObject* apAVObject, void* visitor)
{
    int result = 0;
    if (apAVObject != NULL)
    {
        apAVObject->ClearAttached();

        SceneNode* node = apAVObject->AsNode();
        if (node != NULL)
        {
            unsigned int count = node->childCount;
            for (unsigned int i = 0; i < count && result != 1; ++i)
            {
                NiAVObject* child = node->children[i];
                result = BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9(child, visitor);
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphAVObjects_lambda_d08994a9

// @f4 0x141d75f20  bsmain/bsnodevisitation.h:241
namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16 {
struct NiAVObject;
struct Context;

struct NodeVtable {
    void* slots_00_1f[4];
    NiAVObject* (*getOwner)(NiAVObject* self);
    void* slots_28_c7[20];
    void* (*queryChild)(NiAVObject* self);
};

struct NiAVObject {
    NodeVtable* vtable;
    char pad_08[0xf8];
    NiAVObject* m_spCollisionObject;
    char pad_108[0x20];
    NiAVObject** items;
    char pad_130[2];
    unsigned short itemCount;
};

int bhkWorld_lambda_298d2b16_operator_call(Context* context, NiAVObject* node);

// Visits a node's child, then recurses through the items of its owner.
int BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16(NiAVObject* apAVObject, Context* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (apAVObject) {
        NiAVObject* child = apAVObject->m_spCollisionObject;
        if (child && child->vtable->queryChild(child)) {
            result = bhkWorld_lambda_298d2b16_operator_call(visitor, child);
        }
        if (result == 2) {
            result = 0;
        } else {
            NiAVObject* owner = apAVObject->vtable->getOwner(apAVObject);
            if (owner) {
                unsigned int count = owner->itemCount;
                for (; index < count && result != 1; ++index) {
                    NiAVObject* item = owner->items[index];
                    result = BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16(item, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace ns_BSVisit_TraverseScenegraphNPCollision_lambda_298d2b16

// @f4 0x141d76020  Havok/common/base/memory/router/hkMemoryRouter.h:304
namespace ns_hkAlignedAllocate {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t index);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedAlloc(void* self, uint32_t offset, uint32_t value);

extern "C" void hkAlignedAllocate_BSTLocklessQueue_PtrMultiProdCons(uint32_t alignment, uint32_t numberOfObjects)
{
    void* tls = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    void* base = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(tls) + 0x58);
    hkMemoryRouter_alignedAlloc(base, numberOfObjects * 0x8200, alignment);
}
}   // namespace ns_hkAlignedAllocate

// @f4 0x141d76060  Havok/common/base/memory/router/hkMemoryRouter.h:312
namespace ns_hkAlignedDeallocate {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hkMemoryRouter_alignedFree(void* heap, void* p);

struct hkMemoryRouter {
    uint64_t unk00[11];
    hkMemoryAllocator* m_heap;
};

void hkAlignedDeallocate_BSTLocklessQueue_PtrMultiProdCons(void* ptr) {
    hkMemoryRouter* r = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(r->m_heap, ptr);
}
}   // namespace ns_hkAlignedDeallocate

// @f4 0x141d76110  Havok/common/base/types/hkSignalSlots.hxx:77
namespace ns_hkSignal2_subscribe_hknpBodyManager {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;
extern const void* hkSlot_vftable[];
extern const void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_vftable[];

class hknpWorld;
class hknpBodyManager;

class hkMemoryAllocator
{
public:
    virtual void V00();
    virtual void* BlockAlloc(int numBytes);
};

struct MemoryRouter
{
    uint8_t unk00[0x58];
    hkMemoryAllocator* heap;
};

typedef void (*BodyManagerCallback)(hknpWorld* world, hknpBodyManager* manager);

struct SignalSlot
{
    const void* const* vtable;
    SignalSlot* next;
    void* object;
    BodyManagerCallback function;

    void Init(SignalSlot* nextSlot, void* owner)
    {
        next = nextSlot;
        object = owner;
    }
};

struct BodyManagerSignal
{
    SignalSlot* slots;

    SignalSlot* GetFirst() const { return reinterpret_cast<SignalSlot*>(reinterpret_cast<uintptr_t>(slots) & ~static_cast<uintptr_t>(3)); }
    uint32_t GetFlags() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slots)) & 3; }

    SignalSlot* hkSignal2_subscribe_hknpBodyManager(BodyManagerCallback function);
};

SignalSlot* BodyManagerSignal::hkSignal2_subscribe_hknpBodyManager(BodyManagerCallback method)
{
    MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    SignalSlot* slot = static_cast<SignalSlot*>(router->heap->BlockAlloc(sizeof(SignalSlot)));
    if (slot)
    {
        slot->vtable = hkSlot_vftable;
        slot->next = GetFirst();
        void** owner = &slot->object;
        *owner = 0;
        slots = reinterpret_cast<SignalSlot*>(reinterpret_cast<uintptr_t>(slot) | GetFlags());
        slot->function = method;
        slot->vtable = hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_vftable;
        return slot;
    }
    return 0;
}
}   // namespace ns_hkSignal2_subscribe_hknpBodyManager

// @f4 0x141d76190  Havok/common/base/types/hkSignalSlots.hxx:77
namespace ns_hkSignal2_subscribe_hknpConstraintManager {
// src: PDB 1.10.155 - hkSignal2<hknpWorld*,hknpConstraintManager*>::subscribe<void (*)(hknpWorld*,hknpConstraintManager*)>

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_vftable[]; // GlobalSlot vftable

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_hknpConstraintManager(Signal* signal, const void* method)
{
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_vftable;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_hknpConstraintManager

// @f4 0x141d76210  Havok/common/base/types/hkSignalSlots.hxx:77
namespace ns_hkSignal2_subscribe_hknpMotionManager {
// src: PDB 1.10.155 - hkSignal2<hknpWorld*,hknpMotionManager*>::subscribe<void (*)(hknpWorld*,hknpMotionManager*)>

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_vftable[]; // GlobalSlot vftable

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    unsigned __int64 owner;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_hknpMotionManager(Signal* signal, const void* method)
{
    void* memory = hkMemoryRouter::getInstance().heap().blockAlloc(32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->owner = 0;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_vftable;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_hknpMotionManager

// @f4 0x141d76290  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_bhkTrapListener {
// hkSignal2_subscribe_bhkTrapListener: subscribes a member function of a bhkTrapListener to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_bhkTrapListener(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;

// src: RTTI (class name)
class __single_inheritance bhkTrapListener;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (bhkTrapListener::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::hkSignal2_subscribe_bhkTrapListener<bhkTrapListener, SlotMethod>(bhkTrapListener* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_bhkTrapListener

// @f4 0x141d76320  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpSolverData_hknpBSWorld {
// hkSignal2_subscribe_hknpSolverData_hknpBSWorld: subscribes a member function of a hknpBSWorld to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpSolverData_hknpBSWorld(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpSolverData;

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal2<hknpWorld*, hknpSolverData*> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, hknpSolverData*);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpSolverData_hknpBSWorld<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpSolverData_hknpBSWorld

// @f4 0x141d763b0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal3_subscribe_hknpConstraintCinfo {
// hkSignal3_subscribe_hknpConstraintCinfo: subscribes a member function of a hknpBSWorld to a Havok three-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the three-argument signal)
template <typename P0, typename P1, typename P2>
struct hkSignal3 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1, P2 p2) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1, P2 p2) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1, p2); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal3_subscribe_hknpConstraintCinfo(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;
class hknpConstraintCinfo;

typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal3<hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);

template SignalType::Slot* SignalType::hkSignal3_subscribe_hknpConstraintCinfo<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal3_subscribe_hknpConstraintCinfo

// @f4 0x141d76440  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hkHandle_hknpBSWorld {
// src: PDB 1.10.155 - hkSignal2<hknpWorld *,hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant> >::subscribe<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld *, hkHandle<unsigned int,2147483647,hknpConstraintIdDiscriminant>)>
// Registers: rcx = signal, rdx = observer, r8 = method, r9 = debug name (unused).

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsIndex);

extern const unsigned char hkSlot_vftable[]; // hkSlot::`vftable'
extern const unsigned char hkSignal2_MemberSlot_vftable_hknpWorld_hkHandle_uint_2_hknpConstraintIdDiscriminant_hknpBSWorld[]; // member slot `vftable'
extern unsigned hkMemoryRouter_s_memoryRouter;              // hkMemoryRouter::s_memoryRouter.m_slotID

struct AllocatorVtable
{
    void* reserved;
    void* (__fastcall* allocate)(void* allocator, unsigned __int64 size);
};

struct Allocator
{
    AllocatorVtable* vtable;
};

struct SignalSlot
{
    const unsigned char* vftable;
    unsigned __int64 next;
    void* observer;
    const void* method;
};

struct Signal
{
    unsigned __int64 slots;
};

void* hkSignal2_subscribe_hkHandle_hknpBSWorld(Signal* signal, void* object, const void* method, const char* name)
{
    (void)name;
    void** router = (void**)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Allocator* allocator = (Allocator*)router[11];
    void* memory = allocator->vtable->allocate(allocator, 32);
    SignalSlot* slot = (SignalSlot*)memory;
    if (slot != nullptr)
    {
        slot->vftable = hkSlot_vftable;
        slot->next = signal->slots & 0xFFFFFFFFFFFFFFFCull;
        slot->observer = object;
        SignalSlot*& slotRef = slot;
        unsigned int flags = (unsigned int)signal->slots & 3;
        signal->slots = flags | (unsigned __int64)slotRef;
        slot->method = method;
        slot->vftable = hkSignal2_MemberSlot_vftable_hknpWorld_hkHandle_uint_2_hknpConstraintIdDiscriminant_hknpBSWorld;
        return slot;
    }
    return nullptr;
}
}   // namespace ns_hkSignal2_subscribe_hkHandle_hknpBSWorld

// @f4 0x141d764d0  Havok/common/base/types/hkSignalSlots.hxx:97
namespace ns_hkSignal2_subscribe_hknpBodyId_hknpBSWorld {
// hkSignal2_subscribe_hknpBodyId_hknpBSWorld: subscribes a member function of a hknpBSWorld to a Havok two-argument signal: a new member
// slot (from the thread's Havok heap) is put at the head of the signal's slot list, keeping the list's flag bits.
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h and .inl, hkMemoryRouter.h,
// hkMemoryAllocator.h, hkThreadLocalData.h), whose HK_FORCE_INLINE is __forceinline on this compiler; private stand-ins
// of those classes until include/ has them. The thread-local slot of the memory router is a placeholder global.

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);



// src: Havok 2014.1.0 SDK, Common/Base/Memory/Router/hkMemoryRouter.h
class hkMemoryRouter
{
public:
    static inline hkMemoryRouter& getInstance();
    inline hkMemoryAllocator& heap() { return *m_heap; }

    uint8_t unknown000[0x58];   // the stack (lifo) allocator and the temp allocator
    hkMemoryAllocator* m_heap;
};

extern hkThreadLocalData<hkMemoryRouter*> hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter::s_memoryRouter

inline hkMemoryRouter& hkMemoryRouter::getInstance()
{
    return *hkMemoryRouter_s_memoryRouter.getData();
}

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkPtrAndInt.h and .inl
template <class PTYPE, class ITYPE = unsigned, ITYPE MASK = 0x3>
class hkPtrAndInt
{
public:
    __forceinline hkPtrAndInt(PTYPE* pntr, ITYPE i = 0) : m_ptrAndInt(reinterpret_cast<uintptr_t>(pntr) | static_cast<uintptr_t>(i)) {}
    __forceinline PTYPE* getPtr() const { return reinterpret_cast<PTYPE*>(m_ptrAndInt & ~static_cast<uintptr_t>(MASK)); }
    __forceinline ITYPE getInt() const { return static_cast<ITYPE>(m_ptrAndInt) & MASK; }
    __forceinline void setPtr(PTYPE* e) { m_ptrAndInt = reinterpret_cast<uintptr_t>(e) | getInt(); }

    uintptr_t m_ptrAndInt;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.h
struct hkSlot
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    __forceinline hkSlot(SlotList& slots, void* object, const char* name) : m_next(slots.getPtr()), m_object(object)
    {
        // Replaces the head of the list with this slot, keeping the list's flag bits.
        slots.setPtr(this);
    }
    __forceinline virtual ~hkSlot() {}
    virtual uint32_t matchMethod(const void* methodData, int methodLength) const = 0;

    mutable SlotList m_next;
    void* m_object;
};

struct hkSignal
{
    typedef hkPtrAndInt<hkSlot> SlotList;

    mutable SlotList m_slots;
};

// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        template <typename TYPE>
        __forceinline Slot(SlotList& _slots, TYPE* object, const char* name) : hkSlot(_slots, object, name) {}
        virtual ~Slot() {}
        virtual void call(P0 p0, P1 p1) = 0;
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        __forceinline void* operator new(size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(MemberSlot)); }

        __forceinline MemberSlot(SlotList& _slots, TYPE* object, METHOD method, const char* name) : Slot(_slots, object, name), m_method(method) {}

        virtual void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        virtual uint32_t matchMethod(const void* methodData, int methodLength) const
        {
            const bool sizeMatch = methodLength == sizeof(METHOD);
            const bool addrMatch = *reinterpret_cast<const METHOD*>(methodData) == m_method;
            return sizeMatch && addrMatch;
        }

        METHOD m_method;
    };

    // Connects a member method to this signal (the SDK's subscribe).
    template <typename TYPE, typename METHOD>
    Slot* hkSignal2_subscribe_hknpBodyId_hknpBSWorld(TYPE* object, METHOD method, const char* name)
    {
        return new MemberSlot<TYPE, METHOD>(m_slots, object, method, name);
    }
};

class hknpWorld;

// src: RTTI (class name)
class __single_inheritance hknpBSWorld;

typedef hkSignal2<hknpWorld*, hknpBodyId> SignalType;
typedef void (hknpBSWorld::*SlotMethod)(hknpWorld*, hknpBodyId);

template SignalType::Slot* SignalType::hkSignal2_subscribe_hknpBodyId_hknpBSWorld<hknpBSWorld, SlotMethod>(hknpBSWorld* object, SlotMethod method, const char* name);
}   // namespace ns_hkSignal2_subscribe_hknpBodyId_hknpBSWorld

// @f4 0x141d76560  bscore/bsautolock.h:104
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor_bhkWorld {
extern void BSReadWriteLock_LockForRead(void* object);

// src: reasoned name; initializes a retained pointer and acquires its non-null object.
void** InitializeRetainedObjectPointer(void** destination, void* apLock)
{
    *destination = apLock;
    if (apLock)
        BSReadWriteLock_LockForRead(apLock);
    return destination;
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_ctor_bhkWorld

// @f4 0x141d76590  bscore/BSTArray.inl:43
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_ctor {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_ctor

// @f4 0x141d765b0  bscore/BSTArray.inl:43
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141d765d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_ctor {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_ctor: construct the array allocator and base, then return it.
void* BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_ctor(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_ctor

// @f4 0x141d765f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_hknpBSScaleConvexShapeCommand {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_hknpBSScaleConvexShapeCommand: construct the array allocator and base, then return it.
void* BSTArray_ctor_hknpBSScaleConvexShapeCommand(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_hknpBSScaleConvexShapeCommand

// @f4 0x141d76610  bscore/BSTArray.inl:43
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_hknpSetBodyMassCommand: construct the array allocator and base, then return it.
void* BSTArray_ctor_hknpSetBodyMassCommand(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141d76630  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_hknpSetBodyPositionCommand {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_hknpSetBodyPositionCommand: construct the array allocator and base, then return it.
void* BSTArray_ctor_hknpSetBodyPositionCommand(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_hknpSetBodyPositionCommand

// @f4 0x141d76650  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_hknpSetBodyTransformCommand {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_hknpSetBodyTransformCommand: construct the array allocator and base, then return it.
void* BSTArray_ctor_hknpSetBodyTransformCommand(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_hknpSetBodyTransformCommand

// @f4 0x141d76670  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_hknpSetBodyVelocityCommand {
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_hknpSetBodyVelocityCommand: construct the array allocator and base, then return it.
void* BSTArray_ctor_hknpSetBodyVelocityCommand(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_hknpSetBodyVelocityCommand

// @f4 0x141d76690  bscore/BSTArray.inl:43
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141d766b0  bscore/BSTArray.inl:43
extern "C" {
void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds: construct the array allocator and base, then return it.
void* BSTArray_ctor_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds(void* array)
{
    BSTAlignedHeapArrayAllocatorBase_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}

// @f4 0x141d766d0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_ThreadLocalCommands {
// A heap-allocated BSTArray: allocator block, then the element count.
struct HeapArrayHeader {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// src: reasoned name (constructs the allocator, then the element count, and returns the array)
HeapArrayHeader* HeapArrayHeader_Construct(HeapArrayHeader* array)
{
    BSTArrayHeapAllocator_ctor(&array->allocator);
    BSTArrayBase_ctor(&array->base);
    return array;
}
}   // namespace ns_BSTArray_ctor_ThreadLocalCommands

// @f4 0x141d766f0  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_NiPointer_bhkNPCollisionObject {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_NiPointer_bhkNPCollisionObject: construct the array allocator and base, then return it.
void* BSTArray_ctor_NiPointer_bhkNPCollisionObject(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_NiPointer_bhkNPCollisionObject

// @f4 0x141d76710  bscore/BSTArray.inl:43
namespace ns_BSTArray_ctor_hkRefPtr {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_hkRefPtr: construct the array allocator and base, then return it.
void* BSTArray_ctor_hkRefPtr(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace ns_BSTArray_ctor_hkRefPtr

// @f4 0x141d76ba0
namespace ns_DeferredPhysicsWorld_Command_ctor_bhkWorld {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    // Takes a reference.
    LocalHkRefPtr(const LocalHkRefPtr& other)
    {
        if (other.object)
            other.object->addReference();
        object = other.object;
    }
    hkReferencedObject* object;
};

// A Havok record: three ints, a vector, a reference-counted object, an int and a pointer.  src: reasoned (layout)
struct HavokReferenceRecord {
    HavokReferenceRecord(const HavokReferenceRecord& other);

    int32_t a;
    int32_t b;
    int32_t c;
    __m128 vector;
    LocalHkRefPtr object;
    int32_t d;
    void* user;
};

// src: reasoned (copy constructor)
HavokReferenceRecord::HavokReferenceRecord(const HavokReferenceRecord& other)
    : a(other.a), b(other.b), c(other.c), vector(other.vector), object(other.object), d(other.d), user(other.user)
{
}
}   // namespace ns_DeferredPhysicsWorld_Command_ctor_bhkWorld

// @f4 0x141d76c20  bshavok/bhkWorld.cpp:2994
namespace ns_DeferredPhysicsWorld_Command_ctor_hknpBSWorld {
class hknpBSWorld;

class hknpShape : public hkReferencedObject {
public:
    enum ScaleMode {
        SCALE_SURFACE = 0
    };
};

class hknpScaledConvexShape : public hknpShape {
};

struct hknpApiCommand {
    uint32_t m_field0;
    uint32_t m_field4;
    uint32_t m_field8;
};

namespace DeferredPhysicsWorld {

struct hknpBSScaleConvexShapeCommand : public hknpApiCommand {
    hkVector4f m_scale;
    hkRefPtr<hknpScaledConvexShape> spScaledConvexShape;
    hknpShape::ScaleMode m_scaleMode;
};

template <class T>
struct Command {
    Command(const T& arNPCommand, hknpBSWorld* apPhysicsWorld);

    T NPCommand;
    hknpBSWorld* pPhysicsWorld;
};

// src: PC_PDB_2019 0x141d76c20
template <>
Command<hknpBSScaleConvexShapeCommand>::Command(
    const hknpBSScaleConvexShapeCommand& arNPCommand,
    hknpBSWorld* apPhysicsWorld)
    : NPCommand(arNPCommand)
    , pPhysicsWorld(apPhysicsWorld) {
}

} // namespace DeferredPhysicsWorld
}   // namespace ns_DeferredPhysicsWorld_Command_ctor_hknpBSWorld

// @f4 0x141d76c90  bshavok/bhkWorld.cpp:2994
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyMassCommand_ctor {
struct hknpSetBodyMassCommand;
struct Object;

struct hknpSetBodyMassCommand
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int m_massOrNegativeDensity;
};

struct Object
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
};

Object* DeferredPhysicsWorld_Command_hknpSetBodyMassCommand_ctor(Object* apThis, hknpSetBodyMassCommand* arNPCommand, unsigned __int64 apPhysicsWorld)
{
	apThis->u0 = arNPCommand->u0;
	apThis->u4 = arNPCommand->u4;
	apThis->u8 = arNPCommand->u8;
	unsigned int v0 = arNPCommand->m_massOrNegativeDensity;
	apThis->u10 = apPhysicsWorld;
	apThis->uc = v0;
	return apThis;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyMassCommand_ctor

// @f4 0x141d76cb0
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_bhkWorld {
struct VectorRecord
{
    uint32_t type;
    uint32_t flags;
    uint32_t index;
    uint32_t count;
    __m128 vector;
    void* payload;

    VectorRecord& DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_bhkWorld(const VectorRecord& source);
};

VectorRecord& VectorRecord::DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_bhkWorld(const VectorRecord& source)
{
    type = source.type;
    flags = source.flags;
    index = source.index;
    count = source.count;
    vector = source.vector;
    payload = source.payload;
    return *this;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_bhkWorld

// @f4 0x141d76ce0  bshavok/bhkWorld.cpp:2994
uint64_t DeferredPhysicsWorld_Command_hknpSetBodyPositionCommand_ctor_hknpBSWorld(uint64_t self, uint64_t arNPCommand, uint64_t apPhysicsWorld)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arNPCommand);
    *reinterpret_cast<uint32_t*>(self) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arNPCommand + 0x4);
    *reinterpret_cast<uint32_t*>(self + 0x4) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arNPCommand + 0x8);
    *reinterpret_cast<uint32_t*>(self + 0x8) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arNPCommand + 0xc);
    *reinterpret_cast<uint32_t*>(self + 0xc) = value7;
    const __m128 value9 = _mm_load_ps(reinterpret_cast<const float*>(arNPCommand + 0x10));
    _mm_store_ps(reinterpret_cast<float*>(self + 0x10), value9);
    *reinterpret_cast<uint64_t*>(self + 0x20) = apPhysicsWorld;
    return self;
}

// @f4 0x141d76d10
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_bhkWorld {
// src: reasoned name. Copies a fixed-size header block including its trailing word.
struct Base
{
    int field00;    // 0x00
    int field04;    // 0x04
    int field08;    // 0x08
    int field0C;    // 0x0C
    __m128 v10;     // 0x10
    __m128 v20;     // 0x20
    __m128 v30;     // 0x30
    __m128 v40;     // 0x40
    uint64_t field50;  // 0x50
};

Base* DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_bhkWorld(Base* self, Base* src)
{
    self->field00 = src->field00;
    self->field04 = src->field04;
    self->field08 = src->field08;
    self->field0C = src->field0C;
    __m128 a = src->v20;
    __m128 b = src->v30;
    __m128 c = src->v40;
    __m128 d = src->v10;
    self->v10 = d;
    self->v20 = a;
    self->v30 = b;
    self->v40 = c;
    self->field50 = src->field50;
    return self;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_bhkWorld

// @f4 0x141d76d60  bshavok/bhkWorld.cpp:2994
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_hknpBSWorld {
// src: reasoned name. Copies a fixed-size header block and stores a trailing id.
struct hknpSetBodyTransformCommand
{
    int field00;    // 0x00
    int field04;    // 0x04
    int m_bodyId;    // 0x08
    int m_activationBehavior;    // 0x0C
    __m128 v10;     // 0x10
    __m128 v20;     // 0x20
    __m128 v30;     // 0x30
    __m128 v40;     // 0x40
};

struct Big : hknpSetBodyTransformCommand
{
    uint64_t field50;  // 0x50
};

Big* DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_hknpBSWorld(Big* self, hknpSetBodyTransformCommand* arNPCommand, uint64_t apPhysicsWorld)
{
    uint64_t* tail = &self->field50;
    self->field00 = arNPCommand->field00;
    self->field04 = arNPCommand->field04;
    self->m_bodyId = arNPCommand->m_bodyId;
    self->m_activationBehavior = arNPCommand->m_activationBehavior;
    __m128 a = arNPCommand->v20;
    __m128 b = arNPCommand->v30;
    __m128 c = arNPCommand->v40;
    __m128 d = arNPCommand->v10;
    self->v10 = d;
    self->v20 = a;
    self->v30 = b;
    self->v40 = c;
    *tail = apPhysicsWorld;
    return self;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyTransformCommand_ctor_hknpBSWorld

// @f4 0x141d76da0
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_bhkWorld {
struct DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_bhkWorld_Data
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint8_t unknown00c[0x4];
    __m128 unknown010;
    __m128 unknown020;
    uint64_t unknown030;
};

DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_bhkWorld_Data* DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_bhkWorld(DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_bhkWorld_Data* object, const DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_bhkWorld_Data& source)
{
    object->unknown000 = source.unknown000;
    object->unknown004 = source.unknown004;
    object->unknown008 = source.unknown008;
    object->unknown010 = source.unknown010;
    object->unknown020 = source.unknown020;
    object->unknown030 = source.unknown030;
    return object;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_bhkWorld

// @f4 0x141d76dd0  bshavok/bhkWorld.cpp:2994
namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_hknpBSWorld {
// src: reasoned name. Copies a short header block and stores a trailing id.
struct Data
{
    int field00;      // 0x00
    int field04;      // 0x04
    int field08;      // 0x08
    __m128 v10;       // 0x10
    __m128 v20;       // 0x20
    uint64_t field30; // 0x30
};

Data* DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_hknpBSWorld(Data* self, Data* arNPCommand, uint64_t apPhysicsWorld)
{
    uint64_t* tail = &self->field30;
    self->field00 = arNPCommand->field00;
    self->field04 = arNPCommand->field04;
    self->field08 = arNPCommand->field08;
    Data* result = self;
    self->v10 = arNPCommand->v10;
    self->v20 = arNPCommand->v20;
    *tail = apPhysicsWorld;
    return result;
}
}   // namespace ns_DeferredPhysicsWorld_Command_hknpSetBodyVelocityCommand_ctor_hknpBSWorld

// @f4 0x141d76e00  Havok/common/base/types/hkSignalSlots.hxx:39
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_ctor {
// src: PC_PDB_2019 0x141d76e00 (declaration types; members are read and written at byte offsets)

extern uint8_t hkSlot_vftable[];
extern uint8_t hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_vftable[];

uint64_t hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_ctor(uint8_t* self, uint8_t* _slots, uint64_t method)
{
    *(uint64_t*)(self) = (uint64_t)hkSlot_vftable;
    *(uint64_t*)(self + 0x8) = (*(uint64_t*)(_slots) & 0xfffffffffffffffcull);
    ((uint64_t*)(self + 0x10))[0] = (uint64_t)0;
    *(uint64_t*)(_slots) = ((uint64_t)(*(uint32_t*)(_slots) & 3) | (uint64_t)self);
    *(uint64_t*)(self + 0x18) = method;
    *(uint64_t*)(self) = (uint64_t)hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_vftable;
    return (uint64_t)self;
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_ctor

// @f4 0x141d76e40  Havok/common/base/types/hkSignalSlots.hxx:39
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_ctor {
// src: PC_PDB_2019 0x141d76e40 (declaration types; members are read and written at byte offsets)

extern uint8_t hkSlot_vftable[];
extern uint8_t hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_vftable[];

uint64_t hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_ctor(uint8_t* self, uint8_t* _slots, uint64_t method)
{
    *(uint64_t*)(self) = (uint64_t)hkSlot_vftable;
    *(uint64_t*)(self + 0x8) = (*(uint64_t*)(_slots) & 0xfffffffffffffffcull);
    ((uint64_t*)(self + 0x10))[0] = (uint64_t)0;
    *(uint64_t*)(_slots) = ((uint64_t)(*(uint32_t*)(_slots) & 3) | (uint64_t)self);
    *(uint64_t*)(self + 0x18) = method;
    *(uint64_t*)(self) = (uint64_t)hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_vftable;
    return (uint64_t)self;
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_ctor

// @f4 0x141d76e80  Havok/common/base/types/hkSignalSlots.hxx:39
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_ctor {
class hknpWorld;
class hknpMotionManager;

// A signal keeps a singly linked list of slots; the low two bits of the head pointer are flags.
struct hkSlot;
struct hkSignal {
    hkSlot* slots;
    uint32_t GetFlags() const { return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(slots)) & 3; }
    hkSlot* GetFirst() const { return reinterpret_cast<hkSlot*>(reinterpret_cast<uintptr_t>(slots) & ~static_cast<uintptr_t>(3)); }
};

// src: RTTI
struct hkSlot {
    hkSlot(hkSignal* signal) : next(signal->GetFirst()) {
        void** slot = &object;
        *slot = 0;
        signal->slots = reinterpret_cast<hkSlot*>(reinterpret_cast<uintptr_t>(this) | signal->GetFlags());
    }

    virtual void Unk00();
    virtual void matchMethod() = 0;

    hkSlot* next;  // +0x08
    void* object;  // +0x10
};

// src: RTTI
template <class P1, class P2>
struct hkSignal2 : hkSignal {
    template <class F>
    struct GlobalSlot : hkSlot {
        GlobalSlot(hkSignal2* signal, F function);

        virtual void Unk00();
        virtual void matchMethod();
        virtual void Unk02();

        F function;  // +0x18
    };
};

// src: RTTI (hkSignal2<hknpWorld*, hknpMotionManager*>::GlobalSlot vtable)
template <>
template <>
hkSignal2<hknpWorld*, hknpMotionManager*>::GlobalSlot<void (*)(hknpWorld*, hknpMotionManager*)>::GlobalSlot(
    hkSignal2* signal, void (*callback)(hknpWorld*, hknpMotionManager*))
    : hkSlot(signal), function(callback) {}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_ctor

// @f4 0x141d76ec0  Havok/common/base/types/hkSignalSlots.hxx:55
namespace ns_hkSignal2_MemberSlot_ctor_bhkTrapListener {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal2_MemberSlot_vftable_bhkTrapListener: MemberSlot of bhkTrapListener).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal2_MemberSlot_vftable_bhkTrapListener;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};


// MemberSlot<bhkTrapListener, method, signal>: the slot with the subscriber's method.
struct LocalMemberSlot : HavokSlot
{
	typedef void (bhkTrapListener::*Method)();
	Method m_method;              // 18

	LocalMemberSlot* hkSignal2_MemberSlot_ctor_bhkTrapListener(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
LocalMemberSlot* LocalMemberSlot::hkSignal2_MemberSlot_ctor_bhkTrapListener(HavokSignalHead* _slots, void* object, Method method)
{
	m_vtable = &hkSlot_vftable;
	m_next = _slots->m_slots & ~static_cast<uintptr_t>(3);
	m_object = object;
	_slots->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(_slots->m_slots) & 3);
	m_method = method;
	m_vtable = &hkSignal2_MemberSlot_vftable_bhkTrapListener;
	return this;
}
}   // namespace ns_hkSignal2_MemberSlot_ctor_bhkTrapListener

// @f4 0x141d76f00  Havok/common/base/types/hkSignalSlots.hxx:55
namespace ns_hkSignal2_MemberSlot_ctor_hknpSolverData {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal2_MemberSlot_vftable_hknpSolverData: MemberSlot of hknpBSWorld).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal2_MemberSlot_vftable_hknpSolverData;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct LocalMemberSlot : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	LocalMemberSlot* hkSignal2_MemberSlot_ctor_hknpSolverData(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
LocalMemberSlot* LocalMemberSlot::hkSignal2_MemberSlot_ctor_hknpSolverData(HavokSignalHead* _slots, void* object, Method method)
{
	m_vtable = &hkSlot_vftable;
	m_next = _slots->m_slots & ~static_cast<uintptr_t>(3);
	m_object = object;
	_slots->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(_slots->m_slots) & 3);
	m_method = method;
	m_vtable = &hkSignal2_MemberSlot_vftable_hknpSolverData;
	return this;
}
}   // namespace ns_hkSignal2_MemberSlot_ctor_hknpSolverData

// @f4 0x141d76f40  Havok/common/base/types/hkSignalSlots.hxx:55
namespace ns_hkSignal3_MemberSlot_ctor {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal3_MemberSlot_vftable_hknpConstraintCinfo: MemberSlot of hknpBSWorld).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal3_MemberSlot_vftable_hknpConstraintCinfo;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct LocalMemberSlot : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	LocalMemberSlot* hkSignal3_MemberSlot_ctor(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
LocalMemberSlot* LocalMemberSlot::hkSignal3_MemberSlot_ctor(HavokSignalHead* _slots, void* object, Method method)
{
	m_vtable = &hkSlot_vftable;
	m_next = _slots->m_slots & ~static_cast<uintptr_t>(3);
	m_object = object;
	_slots->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(_slots->m_slots) & 3);
	m_method = method;
	m_vtable = &hkSignal3_MemberSlot_vftable_hknpConstraintCinfo;
	return this;
}
}   // namespace ns_hkSignal3_MemberSlot_ctor

// @f4 0x141d76f80  Havok/common/base/types/hkSignalSlots.hxx:55
namespace ns_hkSignal2_MemberSlot_ctor_hkHandle {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal2_MemberSlot_vftable_hknpWorld_hkHandle_uint_2_hknpConstraintIdDiscriminant_hknpBSWorld: MemberSlot of hknpBSWorld).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal2_MemberSlot_vftable_hknpWorld_hkHandle_uint_2_hknpConstraintIdDiscriminant_hknpBSWorld;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct LocalMemberSlot : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	LocalMemberSlot* hkSignal2_MemberSlot_ctor_hkHandle(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
LocalMemberSlot* LocalMemberSlot::hkSignal2_MemberSlot_ctor_hkHandle(HavokSignalHead* _slots, void* object, Method method)
{
	m_vtable = &hkSlot_vftable;
	m_next = _slots->m_slots & ~static_cast<uintptr_t>(3);
	m_object = object;
	_slots->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(_slots->m_slots) & 3);
	m_method = method;
	m_vtable = &hkSignal2_MemberSlot_vftable_hknpWorld_hkHandle_uint_2_hknpConstraintIdDiscriminant_hknpBSWorld;
	return this;
}
}   // namespace ns_hkSignal2_MemberSlot_ctor_hkHandle

// @f4 0x141d76fc0  Havok/common/base/types/hkSignalSlots.hxx:55
namespace ns_hkSignal2_MemberSlot_ctor_hknpBodyId_hknpBSWorld {
// src: RTTI (??_7hkSlot@@6B@ at hkSlot_vftable, and the MemberSlot vtable at hkSignal2_MemberSlot_vftable_hknpBodyId_hknpBSWorld: MemberSlot of hknpBSWorld).
extern const void* const hkSlot_vftable;
extern const void* const hkSignal2_MemberSlot_vftable_hknpBodyId_hknpBSWorld;

// hkSignal: the head of its slot list; the pointer's two low bits are flags kept by the signal.
struct HavokSignalHead
{
	uintptr_t m_slots;  // 00
};

// The subscribed object pointer, assigned as a value.
struct SlotObject
{
	void* m_pointer;

	SlotObject& operator=(void* a_pointer) { m_pointer = a_pointer; return *this; }
};

// hkSlot: a link in a signal's slot list (vtable, next slot with the list's flag bits cleared, the subscribed object).
struct HavokSlot
{
	const void* const* m_vtable;  // 00
	uintptr_t m_next;             // 08
	SlotObject m_object;          // 10
};

// The subscriber's class, for the method pointer (single inheritance: one pointer wide).
class hknpBSWorld
{
};

// MemberSlot<hknpBSWorld, method, signal>: the slot with the subscriber's method.
struct LocalMemberSlot : HavokSlot
{
	typedef void (hknpBSWorld::*Method)();
	Method m_method;              // 18

	LocalMemberSlot* hkSignal2_MemberSlot_ctor_hknpBodyId_hknpBSWorld(HavokSignalHead* a_signal, void* a_object, Method a_method);
};

// The constructor: links this slot at the head of the signal's list (keeping the list's flag bits), stores the
// object and its method, then installs the MemberSlot vtable.
LocalMemberSlot* LocalMemberSlot::hkSignal2_MemberSlot_ctor_hknpBodyId_hknpBSWorld(HavokSignalHead* _slots, void* object, Method method)
{
	m_vtable = &hkSlot_vftable;
	m_next = _slots->m_slots & ~static_cast<uintptr_t>(3);
	m_object = object;
	_slots->m_slots = reinterpret_cast<uintptr_t>(this) | (static_cast<uint32_t>(_slots->m_slots) & 3);
	m_method = method;
	m_vtable = &hkSignal2_MemberSlot_vftable_hknpBodyId_hknpBSWorld;
	return this;
}
}   // namespace ns_hkSignal2_MemberSlot_ctor_hknpBodyId_hknpBSWorld

// @f4 0x141d77000  bscore/bstlocklessqueue.h:193
// A fixed buffer followed by its counters.  src: reasoned name
struct Buffers {
    char data[0x8000];
    uint32_t count8000;
    char unknown8004[0x7c];
    uint32_t count8080;
    char unknown8084[0x7c];
    uint32_t count8100;
    char unknown8104[0x7c];
    uint32_t count8180;

    Buffers* BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_ctor();
};

// Starts with a cleared buffer and every counter at zero.
Buffers* Buffers::BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_ctor()
{
    memset(data, 0, sizeof(data));
    count8000 = 0;
    count8100 = 0;
    count8080 = 0;
    count8180 = 0;
    return this;
}

// @f4 0x141d771a0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:33
namespace ns_hkMultiMap_ctor_uint {
extern "C" void* hkContainerHeapAllocator_s_alloc;

struct Cls {
    void* data;
    uint32_t unk08;
    uint32_t unk0c;
};

extern "C" Cls* hkMultiMap_ctor_uint(Cls* self)
{
    void* rax = reinterpret_cast<hkMemoryAllocator*>(&hkContainerHeapAllocator_s_alloc)->blockAlloc(0x80);
    self->unk0c = 0xF;
    self->data = rax;
    self->unk08 = 0;
    if (rax != nullptr) {
        int64_t rdx = 0;
        do {
            void* p = self->data;
            ++rdx;
            *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(p) + rdx * 8 - 8) = -1;
        } while (rdx * 8 < 0x80);
        self->unk08 &= 0x80000000U;
    }
    return self;
}
}   // namespace ns_hkMultiMap_ctor_uint

// @f4 0x141d77310
namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_ctor {
extern char BSTScatterTableKernel_deadbeef_hknpBSWorld[4];

void BSTAlignedHeapArrayAllocatorBase_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

struct TLCArray {
    TLCArray() { BSTAlignedHeapArrayAllocatorBase_ctor(&alloc); BSTArrayBase_ctor(&base); }
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t unk14;
};

struct DeferredPhysicsWorld {
    struct ThreadLocalCommands {
        ThreadLocalCommands();

        TLCArray a0;
        TLCArray a1;
        TLCArray a2;
        TLCArray a3;
        TLCArray a4;
        uint32_t unk78;
        uint32_t unk7c;
        uint32_t unk80;
        uint32_t unk84;
        uint32_t unk88;
        uint32_t unk8c;
        char* unk90;
        uint64_t unk98;
        uint64_t unka0;
    };
};

// src: PC_PDB_2019 0x141d77310
DeferredPhysicsWorld::ThreadLocalCommands::ThreadLocalCommands()
    : unk84(0), unk88(0), unk8c(0), unk90(BSTScatterTableKernel_deadbeef_hknpBSWorld), unka0(0)
{
}
}   // namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_ctor

// @f4 0x141d773b0
namespace ns_bhkCharProxyManager_ctor {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);

extern uint8_t BSTScatterTableKernel_deadbeef_bhkCharProxyController[];

class bhkIWorldStepListener {
public:
    bhkIWorldStepListener() : pDeferredReleaseColObjs(0) {}
    virtual ~bhkIWorldStepListener();
    uint64_t pDeferredReleaseColObjs;
};

struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase() {
        BSTAlignedHeapArrayAllocatorBase_ctor(this);
    }
    void* data;
    uint32_t capacity;
};

struct ProxyControllersArray {
    ProxyControllersArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ProxyControllerHashMap {
    ProxyControllerHashMap()
        : capacity(0)
        , freeCount(0)
        , freeIdx(0)
        , sentinel(BSTScatterTableKernel_deadbeef_bhkCharProxyController)
        , entries(nullptr) {}
    uint8_t pad00[12];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    void* sentinel;
    uint64_t pad20;
    void* entries;
};

struct DeferredCommandsArray {
    DeferredCommandsArray() {
        BSTArrayBase_ctor(&base);
    }
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

class bhkCharProxyManager : public bhkIWorldStepListener {
public:
    bhkCharProxyManager();
    virtual ~bhkCharProxyManager();

    ProxyControllersArray ProxyControllersA;
    ProxyControllerHashMap mProxyControllerIndex;
    DeferredCommandsArray DeferredCommandsA;
};

// src: PC_PDB_2019 0x141d773b0
bhkCharProxyManager::bhkCharProxyManager() {}
}   // namespace ns_bhkCharProxyManager_ctor

// @f4 0x141d77420
namespace ns_bhkCharRigidBodyManager_ctor {
extern "C" void BSTArrayBase_ctor(BSTArrayBase* self);
extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
extern "C" void BSTAlignedHeapArrayAllocatorBase_ctor(void* self);

extern uint8_t BSTScatterTableKernel_deadbeef_bhkCharRigidBodyController[];

class bhkIWorldStepListener {
public:
    bhkIWorldStepListener() : pDeferredReleaseColObjs(0) {}
    virtual ~bhkIWorldStepListener();
    uint64_t pDeferredReleaseColObjs;
};

struct BSTAlignedHeapArrayAllocatorBase {
    BSTAlignedHeapArrayAllocatorBase() {
        BSTAlignedHeapArrayAllocatorBase_ctor(this);
    }
    void* data;
    uint32_t capacity;
};

struct ProxyControllersArray {
    ProxyControllersArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct ProxyControllerHashMap {
    ProxyControllerHashMap()
        : capacity(0)
        , freeCount(0)
        , freeIdx(0)
        , sentinel(BSTScatterTableKernel_deadbeef_bhkCharRigidBodyController)
        , entries(nullptr) {}
    uint8_t pad00[12];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIdx;
    void* sentinel;
    uint64_t pad20;
    void* entries;
};

struct DeferredCommandsArray {
    DeferredCommandsArray() {
        BSTArrayBase_ctor(&base);
    }
    BSTAlignedHeapArrayAllocatorBase allocator;
    BSTArrayBase base;
};

class bhkCharRigidBodyManager : public bhkIWorldStepListener {
public:
    bhkCharRigidBodyManager();
    virtual ~bhkCharRigidBodyManager();

    ProxyControllersArray ProxyControllersA;
    ProxyControllerHashMap mProxyControllerIndex;
    DeferredCommandsArray DeferredCommandsA;
};

// src: PC_PDB_2019 0x141d77420
bhkCharRigidBodyManager::bhkCharRigidBodyManager() {}
}   // namespace ns_bhkCharRigidBodyManager_ctor

// @f4 0x141d77490  bshavok/bhkWorld.cpp:295
namespace ns_bhkTaskSchedule_ctor {
// src: PC_PDB_2019 (BSTAtomicValue)
template <typename T>
struct BSTAtomicValue {
    T operator=(T aValue) { Value = aValue; return Value; }
    T Value;
};


// src: PDB 1.10.155
struct hkTaskGraph {
    struct TaskInfo {
        hkRefPtr<hkTask> m_task;
        int m_multiplicity;
    };

    struct TaskId {
        unsigned short m_value;
    };

    struct Dependency {
        TaskId m_parentId;
        TaskId m_childId;
    };

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;
};

namespace {
// src: PC_PDB_2019 (bhkTaskSchedule; names from the 1.10.155 symbols)
struct bhkTaskSchedule {
    struct TaskDesc {
        hkTask* pTask;
        BSTAtomicValue<int volatile> RemainingRuns;
        BSTAtomicValue<long volatile> RemainingParents;
        unsigned int TotalRuns;
        unsigned short ChildLink;
    };

    struct TaskArrayPtr {
        TaskDesc* p;
        TaskArrayPtr(TaskDesc* aP) : p(aP) {}
        TaskDesc& operator[](unsigned int idx) { return p[idx]; }
        operator TaskDesc*() const { return p; }
    };

    struct ChildLink {
        unsigned short Task;
        unsigned short Next;
    };

    MemoryManager::AutoScrapBuffer MemoryRoot;
    TaskArrayPtr pTaskA;
    ChildLink* pLinksA;
    const unsigned int TotalTasks;
    BSTAtomicValue<unsigned int volatile> RemainingTasks;
    unsigned int TotalRuns;
    unsigned int ThreadCount;
    unsigned int InitialRunnable;

    bhkTaskSchedule(hkTaskGraph& arGraph);
};

// src: PC_PDB_2019 0x141d77490
bhkTaskSchedule::bhkTaskSchedule(hkTaskGraph& arGraph)
    : MemoryRoot(sizeof(TaskDesc) * arGraph.m_tasks.getSize() + sizeof(ChildLink) * arGraph.m_dependencies.getSize(), 8),
      pTaskA(static_cast<TaskDesc*>(MemoryRoot.pPtr)),
      pLinksA(reinterpret_cast<ChildLink*>(pTaskA + arGraph.m_tasks.getSize())),
      TotalTasks(arGraph.m_tasks.getSize())
{
    RemainingTasks = arGraph.m_tasks.getSize();
    TotalRuns = 0;
    ThreadCount = 0;
    InitialRunnable = 0;
    for (unsigned int i = 0; i < TotalTasks; ++i)
    {
        const int iruns = arGraph.m_tasks[i].m_multiplicity;
        pTaskA[i].pTask = arGraph.m_tasks[i].m_task;
        pTaskA[i].RemainingRuns = iruns;
        pTaskA[i].RemainingParents = 0;
        pTaskA[i].TotalRuns = iruns;
        pTaskA[i].ChildLink = 0xffff;
        TotalRuns += iruns;
    }
    InitialRunnable = TotalRuns;
    const unsigned int iDependencies = arGraph.m_dependencies.getSize();
    unsigned short usLink = 0;
    for (unsigned int i = 0; i < iDependencies; ++i)
    {
        const hkTaskGraph::Dependency& rdep = arGraph.m_dependencies[i];
        const unsigned short usThis = usLink++;
        ChildLink& rlink = pLinksA[usThis];
        TaskDesc& rparent = pTaskA[rdep.m_parentId.m_value];
        rlink.Task = rdep.m_childId.m_value;
        rlink.Next = rparent.ChildLink;
        rparent.ChildLink = usThis;
        if (_InterlockedIncrement(&pTaskA[rdep.m_childId.m_value].RemainingParents.Value) == 1)
            InitialRunnable -= pTaskA[rdep.m_childId.m_value].TotalRuns;
    }
}
}
}   // namespace ns_bhkTaskSchedule_ctor

// @f4 0x141d77630  bshavok/bhkWorld.h:134
namespace ns_hclBSWorld_ctor {

class BSReadWriteLock
{
public:
    BSReadWriteLock() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};

class hclWorld
{
public:
    struct Options
    {
        hkBool m_onTheFlyNotifications;
    };

    hclWorld(const Options& options) throw();
    virtual ~hclWorld();

    char pad08[0x98];
};

class hclBSWorld : public hclWorld
{
public:
    hclBSWorld(const Options& options) throw();
    virtual ~hclBSWorld();

    BSReadWriteLock WorldLock;      // 0xa0
};

// src: PC_PDB_2019 0x141d77630
hclBSWorld::hclBSWorld(const Options& options) throw()
    : hclWorld(options)
{
}
}   // namespace ns_hclBSWorld_ctor

// @f4 0x141d77780  bshavok/bhkWorld.h:161
namespace ns_hknpBSWorld_ctor {
extern uint32_t BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy;

// src: PC_PDB_2019 0x1414ba770
struct hknpWorldCinfo;

// src: PC_PDB_2019 0x1414ba770
class hknpWorld {
public:
    hknpWorld(const hknpWorldCinfo& arInfo);  // src: PC_PDB_2019 0x1414ba770
    virtual void unk00();
    char unk008[0x6D0 - 0x8];
};

// BSReadWriteLock has the same two members as BSSpinLock: a thread id and a volatile count.
BSSpinLock* BSReadWriteLock_ctor(BSSpinLock*);
void hkMultiMap_ctor_uint(void*);

struct BSReadWriteLock {
    BSReadWriteLock() { *BSReadWriteLock_ctor(&lock); }
    BSSpinLock lock;
};

struct BodySet {
    BodySet() {
        *reinterpret_cast<uint64_t*>(&capacity) = 0;
        good = 0;
        entries = 0;
        sentinel = &BSTScatterTableKernel_deadbeef_hknpBodyId_BSTSetKeyValuePolicy;
    }
    uint32_t unk00[3];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t good;
    const void* sentinel;
    uint64_t allocator;
    void* entries;
};

// src: RTTI hknpBSWorld
class hknpBSWorld : public hknpWorld {
public:
    hknpBSWorld(const hknpWorldCinfo& arInfo);

    void* m_userData;
    BSReadWriteLock WorldLock;
    BodySet ActivateBodyPostCollideSet;
    BSSpinLock ActivateBodyPostCollideLock;
    char ConstrainedBodyFromBody[0x10];
};

// src: PC_PDB_2019 0x141d77780
hknpBSWorld::hknpBSWorld(const hknpWorldCinfo& arInfo) : hknpWorld(arInfo) {
    ActivateBodyPostCollideLock.owningThread = 0;
    ActivateBodyPostCollideLock.lockCount = 0;
    *(&ActivateBodyPostCollideLock);
    hkMultiMap_ctor_uint(ConstrainedBodyFromBody);
    m_userData = 0;
}
}   // namespace ns_hknpBSWorld_ctor

// @f4 0x141d77900  bscore/BSTArray.inl:155
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_dtor {
struct BhkCharProxyController;  // bhkCharProxyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharProxyControllerPtrArray::BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_dtor

// @f4 0x141d77940  bscore/BSTArray.inl:155
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_dtor {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkCharRigidBodyControllerPtrArray::BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_dtor

// @f4 0x141d77980  bscore/BSTArray.inl:155
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_dtor {
struct BhkIWorldStepListener;  // bhkIWorldStepListener
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BhkIWorldStepListenerPtrArray::BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_dtor

// @f4 0x141d779c0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_hknpBSScaleConvexShapeCommand {
void BSTArray_Clear_hknpBSScaleConvexShapeCommand(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_hknpBSScaleConvexShapeCommand(void* apArg1)
{
    BSTArray_Clear_hknpBSScaleConvexShapeCommand(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_hknpBSScaleConvexShapeCommand

// @f4 0x141d779f0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_hknpSetBodyMassCommand {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_hknpSetBodyMassCommand(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_hknpSetBodyMassCommand

// @f4 0x141d77a30  bscore/BSTArray.inl:155
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_hknpSetBodyPositionCommand(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}

// @f4 0x141d77a70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_hknpSetBodyTransformCommand {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_hknpSetBodyTransformCommand(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_hknpSetBodyTransformCommand

// @f4 0x141d77ab0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_hknpSetBodyVelocityCommand {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_hknpSetBodyVelocityCommand(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_hknpSetBodyVelocityCommand

// @f4 0x141d77af0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AddConstraintImmediateCmd {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_AddConstraintImmediateCmd(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_AddConstraintImmediateCmd

// @f4 0x141d77b30  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_AddDynamicBodyContactCmd {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_AddDynamicBodyContactCmd(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_AddDynamicBodyContactCmd

// @f4 0x141d77b70  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_DeferredHkObjectInteractionsCmd {
void BSTArray_Clear_DeferredHkObjectInteractionsCmd(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);

void BSTArray_dtor_DeferredHkObjectInteractionsCmd(void* apArg1)
{
    BSTArray_Clear_DeferredHkObjectInteractionsCmd(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_DeferredHkObjectInteractionsCmd

// @f4 0x141d77ba0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkCharProxyManager_HandleBumpedCharacterCmd {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkCharProxyManager_HandleBumpedCharacterCmd(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkCharProxyManager_HandleBumpedCharacterCmd

// @f4 0x141d77be0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkCharRigidBodyManager_HandleBumpedCharacterCmd

// @f4 0x141d77c20  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_SetCharRBLinVelCmd {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_SetCharRBLinVelCmd(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_SetCharRBLinVelCmd

// @f4 0x141d77c60  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds {
struct ArrayElement60 { uint8_t bytes[0x60]; };
struct ArrayHeader { ArrayElement60* data; uint32_t capacity; uint32_t pad0; uint32_t size; uint32_t pad1; };
void BSTArrayBase_dtor(void* lock);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* lock);
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(ArrayElement60* element);
// src: reasoned name
void BSTArray_dtor_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds(ArrayHeader* array) {
    if (array->data != 0) {
        if (array->size != 0) {
            size_t count = array->size;
            ArrayElement60* element = array->data;
            do { bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(element); ++element; --count; } while (count != 0);
        }
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        array->size = 0;
    }
    BSTArrayBase_dtor(&array->size);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds

// @f4 0x141d77cd0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds {
void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(uint64_t);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTAlignedHeapArrayAllocatorBase_dtor(uint64_t);

void BSTArray_dtor_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds(int64_t *self)

{
  int64_t value1;
  uint64_t value2;

  value1 = *self;
  if (value1 != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      value2 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor((uint64_t)(value1));
        value1 = value1 + 0x48;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(self));
    *(uint32_t *)(self + 2) = 0;
  }
  BSTArrayBase_dtor((uint64_t)(self + 2));
  BSTAlignedHeapArrayAllocatorBase_dtor((uint64_t)(self));
  return;
}
}   // namespace ns_BSTArray_dtor_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds

// @f4 0x141d77d40  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_ThreadLocalCommands {
extern void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_ThreadLocalCommands(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                DeferredPhysicsWorld_ThreadLocalCommands_dtor(data);
                data += 0xa8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace ns_BSTArray_dtor_ThreadLocalCommands

// @f4 0x141d77db0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_TriggerVolumeEventCmd {
void BSTArrayBase_dtor(void* base);
void BSTAlignedHeapArrayAllocatorBase_dtor(void* allocator);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* allocator);

// src: REASONED; Releases the array storage and bases.
void BSTArray_dtor_TriggerVolumeEventCmd(void* array) {
    auto bytes = static_cast<unsigned char*>(array);
    if (*static_cast<void**>(array)) {
        BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
    BSTArrayBase_dtor(bytes + 0x10);
    BSTAlignedHeapArrayAllocatorBase_dtor(array);
}
}   // namespace ns_BSTArray_dtor_TriggerVolumeEventCmd

// @f4 0x141d77df0  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_NiPointer_bhkNPCollisionObject {
struct Array
{
	BSTArrayHeapAllocator kAlloc;
	BSTArrayBase kBase;
};

void BSTArray_DestructItems_NiPointer_bhkNPCollisionObject(Array* apThis, uint32_t auiStart, uint32_t auiCount);
void BSTArrayBase_dtor(BSTArrayBase* apThis);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apThis);

void BSTArray_dtor_NiPointer_bhkNPCollisionObject(Array* apThis)
{
	if (apThis->kAlloc.data)
	{
		BSTArray_DestructItems_NiPointer_bhkNPCollisionObject(apThis, 0, apThis->kBase.size);
		apThis->kAlloc.Deallocate();
		apThis->kBase.size = 0;
	}
	BSTArrayBase_dtor(&apThis->kBase);
	BSTArrayHeapAllocator_dtor(&apThis->kAlloc);
}
}   // namespace ns_BSTArray_dtor_NiPointer_bhkNPCollisionObject

// @f4 0x141d77e30  bscore/BSTArray.inl:155
namespace ns_BSTArray_dtor_hkRefPtr {
void BSTArray_Clear_hkRefPtr(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_hkRefPtr(void* apArg1)
{
    BSTArray_Clear_hkRefPtr(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace ns_BSTArray_dtor_hkRefPtr

// @f4 0x141d77fe0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_bhkCharProxyController {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_bhkCharProxyController(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkCharProxyController

// @f4 0x141d780a0  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_bhkCharRigidBodyController {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController(Entry* entry, void** owner);
extern char MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_bhkCharRigidBodyController(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace ns_BSTScatterTableBase_dtor_bhkCharRigidBodyController

// @f4 0x141d78160  bscore/BSTScatterTable.h:1024
namespace ns_BSTScatterTableBase_dtor_hknpBSWorld {
struct Entry {
    uint64_t field_00;
    void* resource;
};

struct Container {
    uint32_t field_00;
    Counts counts;
    uint32_t field_0c;
    uint8_t field_10[16];
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_hknpBSWorld(Entry* entry, Entry* source);
void MemoryManager_UpdateInitState(void* heap, void* guard);
void MemoryManager_Deallocate(void* heap, void* memory, bool flag);
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

// Releases every entry's resource, frees the entry block and clears the counts.
void BSTScatterTableBase_dtor_hknpBSWorld(Container* container)
{
    Entry* entries = container->entries;
    if (entries) {
        Entry* entry = entries;
        uint32_t remaining = container->counts.count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->resource) {
                    BSTScatterTableKernel_NoOpFunctor_hknpBSWorld(entry, entry);
                    entry->resource = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        void* block = container->entries;
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, false);
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->entries = 0;
        container->field_0c = 0;
    } else {
        container->counts.count = 0;
        container->counts.field_08 = 0;
        container->field_0c = 0;
    }
}
}   // namespace ns_BSTScatterTableBase_dtor_hknpBSWorld

// @f4 0x141d78370
namespace ns_DeferredPhysicsWorld_Command_dtor {
// src: reasoned (Havok hkReferencedObject: the low 16 bits of the word count references, the high 16 bits hold the
// memory size, 0 for objects that are not reference counted)
class hkReferencedObject {
public:
    virtual ~hkReferencedObject();
    virtual void unk08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();

    void addReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue + 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
        }
    }

    void removeReference()
    {
        if (memSize != 0) {
            long oldValue, newValue;
            do {
                oldValue = memSizeAndRefCount;
                newValue = oldValue ^ ((oldValue ^ (oldValue - 1)) & 0xffff);
            } while (_InterlockedCompareExchange(&memSizeAndRefCount, newValue, oldValue) != oldValue);
            if ((uint16_t)newValue == 0)
                deleteThisReferencedObject();
        }
    }

    union {
        volatile long memSizeAndRefCount;
        struct {
            uint16_t refCount;
            uint16_t memSize;
        };
    };
};

// An object holding an hkRefPtr<T> at +0x20.  src: reasoned
struct HavokReferenceOwner {
    void ClearReference();

    uint8_t unk000[0x20];
    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
void HavokReferenceOwner::ClearReference()
{
    if (object)
        object->removeReference();
    object = 0;
}
}   // namespace ns_DeferredPhysicsWorld_Command_dtor

// @f4 0x141d78460  bshavok/bhkMemory.h:197
namespace ns_bhkBlockStreamAllocator_2048_dtor {
// The stream allocator: a vtable, two heap blocks and a pad.  src: reasoned name
struct StreamAllocator {
    void** vtbl;     // +0x00
    char pad08[8];
    void* block10;   // +0x10
    void* block18;   // +0x18
};

// The allocator vtable and the base-object vtable.  src: RTTI
extern "C" void* bhkBlockStreamAllocator_2048_vftable[];
extern "C" void* hkBaseObject_vftable[];

// The per-thread allocator slot used to free the blocks.  src: reasoned name
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void* TlsGetValue(uint32_t index);

// Returns one block to the allocator.  src: reasoned name
extern "C" void hkMemoryRouter_alignedFree(void* context, void* block);

// Releases the two blocks and drops to the base vtable.  src: reasoned name
void bhkBlockStreamAllocator_2048_dtor(StreamAllocator* self)
{
    void* first = self->block10;
    self->vtbl = bhkBlockStreamAllocator_2048_vftable;

    void* thread = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(*reinterpret_cast<void**>(static_cast<char*>(thread) + 0x58), first);

    void* second = self->block18;
    thread = TlsGetValue(hkMemoryRouter_s_memoryRouter);
    hkMemoryRouter_alignedFree(*reinterpret_cast<void**>(static_cast<char*>(thread) + 0x58), second);

    self->vtbl = hkBaseObject_vftable;
}
}   // namespace ns_bhkBlockStreamAllocator_2048_dtor

// @f4 0x141d784d0  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_dtor_hknpCharacterProxy {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_dtor_hknpCharacterProxy(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_dtor_hknpCharacterProxy

// @f4 0x141d78530  Havok/common/base/container/array/hkarray.inl:533
namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_dtor {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclFullClothJob_hkContainerHeapAllocator_dtor(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_dtor

// @f4 0x141d785e0  Havok/common/base/types/hkrefptr.inl:61
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hclBSClothParameterizedWindAction_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}

// @f4 0x141d78640  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hclBSWorld_dtor {
extern "C" long _InterlockedCompareExchange(long volatile* destination, long exchange, long comparand);

// src: reasoned name. Intrusively reference-counted node: a 16-bit count packed next to a
// 16-bit flag word, destroyed through its fourth virtual function when the count reaches zero.
class hclBSWorld {
public:
    virtual void Fn0();
    virtual void Fn1();
    virtual void getClassType();
    virtual void DeleteThis();

    union {
        volatile long m_refCountWord;
        struct {
            uint16_t m_refCount;
            uint16_t m_flags;
        } m_parts;
    };
};

// src: reasoned name. Owner of one reference; clearing it drops the object it held.
class RefCountedHandle {
public:
    void hkRefPtr_hclBSWorld_dtor();

    hclBSWorld* m_ptr;
};

void RefCountedHandle::hkRefPtr_hclBSWorld_dtor()
{
    hclBSWorld* old = m_ptr;
    if (old != 0 && old->m_parts.m_flags != 0) {
        long oldValue;
        long newValue;
        do {
            oldValue = old->m_refCountWord;
            newValue = (oldValue & 0xFFFF0000) | ((oldValue - 1) & 0xFFFF);
        } while (_InterlockedCompareExchange(&old->m_refCountWord, newValue, oldValue) != oldValue);
        if ((uint16_t)newValue == 0)
            old->DeleteThis();
    }
    m_ptr = 0;
}
}   // namespace ns_hkRefPtr_hclBSWorld_dtor

// @f4 0x141d786a0  Havok/common/base/types/hkrefptr.inl:61
namespace ns_hkRefPtr_hknpScaledConvexShape_dtor {
// Drops one owner from the object held in the slot, frees it through its vtable when the last owner
// goes, then clears the slot.
void hkRefPtr_hknpScaledConvexShape_dtor(SharedObject** slot)
{
    SharedObject* previous = *slot;
    if (previous && previous->owners) {
        long old;
        long updated;
        do {
            old = previous->bits;
            updated = (((old - 1) ^ old) & 0xFFFF) ^ old;
        } while (_InterlockedCompareExchange(&previous->bits, updated, old) != old);
        if ((unsigned short)updated == 0)
            previous->vtable[3](previous);
    }
    *slot = nullptr;
}
}   // namespace ns_hkRefPtr_hknpScaledConvexShape_dtor

// @f4 0x141d78710
namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_dtor {
class hkMemoryAllocator {
public:
    virtual void unk00();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void bufFree(void* block, uint32_t bytes);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct DeferredHkObjectInteractionsCmd {
    uint32_t field00;
    uint32_t unk04;
    void* ObjectInteractionsA_m_data;
    uint32_t ObjectInteractionsA_m_size;
    int32_t ObjectInteractionsA_m_capacityAndFlags;
};

void bhkCharProxyManager_DeferredHkObjectInteractionsCmd_dtor(DeferredHkObjectInteractionsCmd* buffer)
{
    int32_t count = buffer->ObjectInteractionsA_m_capacityAndFlags;
    buffer->ObjectInteractionsA_m_size = 0;
    if (count >= 0)
    {
        uint32_t bytes = static_cast<uint32_t>(count & 0x3fffffff) * 48;
        hkMemoryAllocator* allocator = &hkContainerHeapAllocator_s_alloc;
        allocator->bufFree(buffer->ObjectInteractionsA_m_data, bytes);
    }
    buffer->ObjectInteractionsA_m_data = 0;
    buffer->ObjectInteractionsA_m_capacityAndFlags = static_cast<int32_t>(0x80000000u);
}
}   // namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_dtor

// @f4 0x141d787c0
namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor {
struct ThreadLocalCharRBDeferredCmds;

struct Member48_Object
{
	char data[0x10];
};

struct Member58_Object
{
	char data[0x8];
};

struct ThreadLocalCharRBDeferredCmds
{
	unsigned __int64 HandleBumpedCharacterCmdA_pBuffer;
	char pad08[0x8];
	unsigned int HandleBumpedCharacterCmdA_iSize;
	char pad14[0x4];
	unsigned __int64 AddDynamicBodyContactCmdA_pBuffer;
	char pad20[0x8];
	unsigned int AddDynamicBodyContactCmdA_iSize;
	char pad2c[0x4];
	unsigned __int64 TriggerVolumeEventCmdA_pBuffer;
	char pad38[0x8];
	unsigned int TriggerVolumeEventCmdA_iSize;
	char pad44[0x4];
	Member48_Object DeferredHkObjectInteractionsCmdA;
	Member58_Object k58;
};

void BSTArray_Clear_DeferredHkObjectInteractionsCmd(void*, unsigned char);
void BSTArrayBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_dtor(void*);
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);

void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(ThreadLocalCharRBDeferredCmds* apThis)
{
	BSTArray_Clear_DeferredHkObjectInteractionsCmd(&apThis->DeferredHkObjectInteractionsCmdA, 1);
	BSTArrayBase_dtor(&apThis->k58);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->DeferredHkObjectInteractionsCmdA);
	if (apThis->TriggerVolumeEventCmdA_pBuffer)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->TriggerVolumeEventCmdA_pBuffer);
	apThis->TriggerVolumeEventCmdA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->TriggerVolumeEventCmdA_iSize);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->TriggerVolumeEventCmdA_pBuffer);
	if (apThis->AddDynamicBodyContactCmdA_pBuffer)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(&apThis->AddDynamicBodyContactCmdA_pBuffer);
	apThis->AddDynamicBodyContactCmdA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->AddDynamicBodyContactCmdA_iSize);
	BSTAlignedHeapArrayAllocatorBase_dtor(&apThis->AddDynamicBodyContactCmdA_pBuffer);
	if (apThis->HandleBumpedCharacterCmdA_pBuffer)
	{
	BSTAlignedHeapArrayAllocatorBase_Deallocate(apThis);
	apThis->HandleBumpedCharacterCmdA_iSize = 0;
	}
	BSTArrayBase_dtor(&apThis->HandleBumpedCharacterCmdA_iSize);
	BSTAlignedHeapArrayAllocatorBase_dtor(apThis);
}
}   // namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor

// @f4 0x141d78900
namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_dtor {
// Stand-ins: allocator (Deallocate = BSTAlignedHeapArrayAllocatorBase_Deallocate, dtor = BSTAlignedHeapArrayAllocatorBase_dtor) and size base (dtor = BSTArrayBase_dtor).
class Allocator_BSTAlignedHeapArrayAllocatorBase_dtor
{
public:
    ~Allocator_BSTAlignedHeapArrayAllocatorBase_dtor() throw();
    void BSTAlignedHeapArrayAllocatorBase_Deallocate() throw();

    void* data;
    uint32_t capacity;
};

struct Base_BSTArrayBase_dtor : public BSTArrayBase
{
    ~Base_BSTArrayBase_dtor() throw();
};

template <class T>
class Array : public Allocator_BSTAlignedHeapArrayAllocatorBase_dtor, public Base_BSTArrayBase_dtor
{
public:
    ~Array() throw()
    {
        if (data)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate();
            size = 0;
        }
    }
};

// The array at +0x60 is cleared (BSTArray_Clear_hknpBSScaleConvexShapeCommand) before its own destruction.
template <class T>
class ClearedArray : public Allocator_BSTAlignedHeapArrayAllocatorBase_dtor, public Base_BSTArrayBase_dtor
{
public:
    void BSTArray_Clear_hknpBSScaleConvexShapeCommand(bool flag) throw();

    ~ClearedArray() throw() { BSTArray_Clear_hknpBSScaleConvexShapeCommand(true); }
};

class Member_BSTScatterTableBase_dtor_hknpBSWorld
{
public:
    ~Member_BSTScatterTableBase_dtor_hknpBSWorld() throw();

    char pad[0x40];
};

class Owner
{
public:
    ~Owner() throw();

    Array<void*> a0;                 // 0x00
    Array<void*> a1;                 // 0x18
    Array<void*> a2;                 // 0x30
    Array<void*> a3;                 // 0x48
    ClearedArray<void*> a4;          // 0x60
    char pad78[8];
    Member_BSTScatterTableBase_dtor_hknpBSWorld m;                    // 0x80
};

Owner::~Owner() throw()
{
}
}   // namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_dtor

// @f4 0x141d78a00
namespace ns_DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_dtor {
// The vtable slots this function uses.  src: reasoned name
struct hknpScaledConvexShape;

struct RefThingVtable
{
    void* m_pUnused[3];
    void (*m_pDeleteThis)(hknpScaledConvexShape* aSelf);
};

// The reference-counted thing the owner holds.  src: reasoned name
struct hknpScaledConvexShape
{
    RefThingVtable* m_pVtable;      // +0x00
    volatile long m_uiRefAndFlags;  // +0x08 (low 16 bits are the count)
};

// The owner of the reference.  src: reasoned name
struct hknpBSScaleConvexShapeCommand
{
    char pad0[0x20];
    hknpScaledConvexShape* spScaledConvexShape;  // +0x20
};

// Lowers the low 16-bit count and returns the new whole word.
// src: reasoned name
static __forceinline long DecRef16(volatile long* aValue)
{
    long oldValue;
    long newValue;
    do {
        oldValue = *aValue;
        newValue = (oldValue - 1) ^ oldValue;
        newValue = (newValue & 0xFFFF) ^ oldValue;
    } while (_InterlockedCompareExchange(aValue, newValue, oldValue) != oldValue);
    return newValue;
}

// Drops the held reference, deleting the thing when its count reaches zero.
// src: reasoned name
void DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_dtor(hknpBSScaleConvexShapeCommand* self)
{
    hknpScaledConvexShape* thing = self->spScaledConvexShape;
    if (thing && *(unsigned short*)((char*)thing + 0x0A) != 0)
    {
        long value = DecRef16(&thing->m_uiRefAndFlags);
        if ((value & 0xFFFF) == 0)
            thing->m_pVtable->m_pDeleteThis(thing);
    }
    self->spScaledConvexShape = NULL;
}
}   // namespace ns_DeferredPhysicsWorld_hknpBSScaleConvexShapeCommand_dtor

// @f4 0x141d78a90  bshavok/bhkWorld.h:163
namespace ns_hknpBSWorld_dtor {
class hkMemoryAllocator
{
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void Free(void* data, int size);
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

class hknpBSWorldBase_hknpWorld_dtor
{
public:
    virtual ~hknpBSWorldBase_hknpWorld_dtor() throw();
    char pad08[0x6e8 - 8];
};

struct Member_BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy
{
    ~Member_BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy() throw();
    char data[0x30];
};

enum { DONT_DEALLOCATE_FLAG = 0x80000000 };

struct Array
{
    ~Array() throw()
    {
        if (!(flags & DONT_DEALLOCATE_FLAG))
        {
            hkMemoryAllocator& heap = hkContainerHeapAllocator_s_alloc;
            heap.Free(data, count * 8 + 8);
        }
    }
    void* data;         // 0x718
    int flags;          // 0x720
    int count;          // 0x724
};

class hknpBSWorld : public hknpBSWorldBase_hknpWorld_dtor
{
public:
    virtual ~hknpBSWorld() throw();

    Member_BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy member;    // 0x6e8
    Array array;
};

hknpBSWorld::~hknpBSWorld() throw()
{
}
}   // namespace ns_hknpBSWorld_dtor

// @f4 0x141d78b60  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_operator_new {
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




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_operator_new

// @f4 0x141d78b90  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_operator_new_hknpWorld {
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




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_GlobalSlot_operator_new_hknpWorld()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_new_hknpWorld

// @f4 0x141d78bc0  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_operator_new {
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




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_operator_new()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_operator_new

// @f4 0x141d78bf0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_bhkTrapListener {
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




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_bhkTrapListener()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_bhkTrapListener

// @f4 0x141d78c20  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpSolverData_hknpBSWorld {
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




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpSolverData_hknpBSWorld()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpSolverData_hknpBSWorld

// @f4 0x141d78c50  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal3_MemberSlot_operator_new_hknpConstraintCinfo {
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




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal3_MemberSlot_operator_new_hknpConstraintCinfo()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal3_MemberSlot_operator_new_hknpConstraintCinfo

// @f4 0x141d78c80  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hkHandle_hknpBSWorld {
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




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hkHandle_hknpBSWorld()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hkHandle_hknpBSWorld

// @f4 0x141d78cb0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_new_hknpBodyId_hknpBSWorld {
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




// operator new of a Havok class with a fixed size (HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR), out of line
void* hkSignal2_MemberSlot_operator_new_hknpBodyId_hknpBSWorld()
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(0x20);
}
}   // namespace ns_hkSignal2_MemberSlot_operator_new_hknpBodyId_hknpBSWorld

// @f4 0x141d78cf0  Havok/cloth/cloth/action/simplewind/hclSimpleWindAction.h:24
namespace ns_hclSimpleWindAction_operator_new_bhkWorld {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclSimpleWindAction_operator_new_bhkWorld(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclSimpleWindAction_operator_new_bhkWorld

// @f4 0x141d78d20  Havok/cloth/cloth/world/hclWorld.h:28
namespace ns_hclWorld_operator_new {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hclWorld_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hclWorld_operator_new

// @f4 0x141d78d50  Havok/common/base/container/blockstream/allocator/hkBlockStreamAllocator.h:18
namespace ns_hkBlockStreamAllocator_operator_new {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkBlockStreamAllocator_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkBlockStreamAllocator_operator_new

// @f4 0x141d78d90  Havok/common/base/thread/task/hkTaskQueue.h:120
namespace ns_hkTaskQueue_operator_new {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkTaskQueue_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkTaskQueue_operator_new

// @f4 0x141d78dc0  Havok/behavior/physicsbridge/hkbnpPhysicsInterface.h:54
namespace ns_hkbnpPhysicsInterface_operator_new {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hkbnpPhysicsInterface_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hkbnpPhysicsInterface_operator_new

// @f4 0x141d78df0  bshavok/hknpBSBroadPhaseConfig.h:75
namespace ns_hknpBSBroadPhaseConfig_operator_new {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSBroadPhaseConfig_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSBroadPhaseConfig_operator_new

// @f4 0x141d78e30  bshavok/bhkWorld.h:158
namespace ns_hknpBSWorld_operator_new {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpBSWorld_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpBSWorld_operator_new

// @f4 0x141d78e80  Havok/physics/physics/extensions/physicssystem/hknpPhysicsSystem.h:125
namespace ns_hknpPhysicsSystem_operator_new {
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




// operator new of a Havok class: a heap block of nbytes (hkMemoryRouter.h), out of line
void* hknpPhysicsSystem_operator_new(hk_size_t nbytes)
{
    return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes));
}
}   // namespace ns_hknpPhysicsSystem_operator_new

// @f4 0x141d78eb0  bshavok/bhkWorld.cpp:2992
namespace ns_DeferredPhysicsWorld_Command_operator_delete {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DeferredPhysicsWorld_Command_operator_delete(void* ptr)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, ptr, true);
}
}   // namespace ns_DeferredPhysicsWorld_Command_operator_delete

// @f4 0x141d78ef0  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_operator_delete_hknpBodyManager {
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
void hkSignal2_GlobalSlot_operator_delete_hknpBodyManager(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_delete_hknpBodyManager

// @f4 0x141d78f30  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_operator_delete_hknpConstraintManager {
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
void hkSignal2_GlobalSlot_operator_delete_hknpConstraintManager(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_delete_hknpConstraintManager

// @f4 0x141d78f70  Havok/common/base/types/hkSignalSlots.hxx:37
namespace ns_hkSignal2_GlobalSlot_operator_delete_hknpMotionManager {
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
void hkSignal2_GlobalSlot_operator_delete_hknpMotionManager(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_GlobalSlot_operator_delete_hknpMotionManager

// @f4 0x141d78fb0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_bhkTrapListener {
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
void hkSignal2_MemberSlot_operator_delete_bhkTrapListener(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_bhkTrapListener

// @f4 0x141d78ff0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpSolverData_hknpBSWorld {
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
void hkSignal2_MemberSlot_operator_delete_hknpSolverData_hknpBSWorld(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpSolverData_hknpBSWorld

// @f4 0x141d79030  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal3_MemberSlot_operator_delete_hknpConstraintCinfo {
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
void hkSignal3_MemberSlot_operator_delete_hknpConstraintCinfo(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal3_MemberSlot_operator_delete_hknpConstraintCinfo

// @f4 0x141d79070  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hkHandle_hknpBSWorld {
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
void hkSignal2_MemberSlot_operator_delete_hkHandle_hknpBSWorld(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hkHandle_hknpBSWorld

// @f4 0x141d790b0  Havok/common/base/types/hkSignalSlots.hxx:51
namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBodyId_hknpBSWorld {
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
void hkSignal2_MemberSlot_operator_delete_hknpBodyId_hknpBSWorld(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x20);
    }
}
}   // namespace ns_hkSignal2_MemberSlot_operator_delete_hknpBodyId_hknpBSWorld

// @f4 0x141d79100  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hknpBodyManager {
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
void hkSignal2_Slot_operator_delete_hknpBodyManager(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hknpBodyManager

// @f4 0x141d79140  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hknpConstraintManager {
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
void hkSignal2_Slot_operator_delete_hknpConstraintManager(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hknpConstraintManager

// @f4 0x141d79180  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal2_Slot_operator_delete_hknpMotionManager {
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
void hkSignal2_Slot_operator_delete_hknpMotionManager(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal2_Slot_operator_delete_hknpMotionManager

// @f4 0x141d791c0  Havok/common/base/types/hkSignalSlots.hxx:19
namespace ns_hkSignal3_Slot_operator_delete_hknpConstraintCinfo {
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
void hkSignal3_Slot_operator_delete_hknpConstraintCinfo(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x18);
    }
}
}   // namespace ns_hkSignal3_Slot_operator_delete_hknpConstraintCinfo

// @f4 0x141d79200  bshavok/bhkWorld.h:334
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void bhkWorld_operator_delete(void* block)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, block, true);
}

// @f4 0x141d79240  Havok/cloth/cloth/world/hclWorld.h:28
namespace ns_hclWorld_operator_delete {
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
void hclWorld_operator_delete(void* p, hk_size_t nbytes)
{
    hkReferencedObject::operator delete(p, nbytes);
}
}   // namespace ns_hclWorld_operator_delete

// @f4 0x141d79290  bshavok/hknpBSShapeCodec.h:35
namespace ns_hknpBSShapeCodec_operator_delete {
// Header Havok puts in front of every reference-counted allocation; the allocator remembers the
// block size there.
// src: PDB 1.10.155 hkReferencedObject
struct hkReferencedObject
{
    unsigned char padding[0xa];
    unsigned short m_memSizeAndFlags;
};


// The per-thread router; only its heap allocator is used here.
// src: PDB 1.10.155 hkMemoryRouter
struct hkMemoryRouter
{
    unsigned char stack[0x50];
    hkMemoryAllocator* m_temp;
    hkMemoryAllocator* m_heap;
};

extern "C"
{
    extern unsigned hkMemoryRouter_s_memoryRouter;
    __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);
}

// src: PDB 1.10.155 hknpBSShapeCodec::operator delete
void __fastcall hknpBSShapeCodec_operator_delete(hkReferencedObject* p, unsigned __int64 nbytes)
{
    unsigned int size = (unsigned int)nbytes;
    if (p->m_memSizeAndFlags != (unsigned short)0xffff)
        size = p->m_memSizeAndFlags;

    hkMemoryRouter* router = (hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    router->m_heap->blockFree(p, (int)size);
}
}   // namespace ns_hknpBSShapeCodec_operator_delete

// @f4 0x141d792e0  bshavok/bhkWorld.h:158
namespace ns_hknpBSWorld_operator_delete {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long a_index);

// hknpBSWorld_operator_delete: frees a block through the current thread's allocator, using the block's
// recorded size unless it is unknown (0xFFFF), in which case the caller's size is used.

struct hkMemoryAllocator
{
    virtual void Unk_00();
    virtual void blockAlloc();
    virtual void Free(void* a_block, unsigned int a_size);
};

struct ThreadMemoryContext
{
    unsigned char pad00[0x58];
    hkMemoryAllocator* allocator;
};

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct SizedBlock
{
    void hknpBSWorld_operator_delete(unsigned long long a_size);

    unsigned char pad00[0xa];
    unsigned short recordedSize;
};

void SizedBlock::hknpBSWorld_operator_delete(unsigned long long nbytes)
{
    if (recordedSize != 0xffff) {
        nbytes = recordedSize;
    }
    ThreadMemoryContext* context = static_cast<ThreadMemoryContext*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    context->allocator->Free(this, static_cast<unsigned int>(nbytes));
}
}   // namespace ns_hknpBSWorld_operator_delete

// @f4 0x141d79330  bshavok/hknpBackfaceCollisionModifier.h:39
namespace ns_hknpBackfaceCollisionModifier_operator_delete {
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
void hknpBackfaceCollisionModifier_operator_delete(void* p)
{
    if (p)
    {
        hkMemoryRouter::getInstance().heap().blockFree(p, 0x10);
    }
}
}   // namespace ns_hknpBackfaceCollisionModifier_operator_delete

// @f4 0x141d79370  bscore/bsautolock.h:118
namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_operator_assign {
extern "C" void BSReadWriteLock_LockForRead(void* self);
extern "C" void BSReadWriteLock_UnlockRead(void* self);

struct Cls {
    void* ptr;
};

extern "C" Cls* BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_operator_assign(Cls* self, void* arRhs)
{
    if (arRhs != self->ptr) {
        BSReadWriteLock_LockForRead(arRhs);
        if (self->ptr != nullptr) {
            BSReadWriteLock_UnlockRead(self->ptr);
        }
        self->ptr = arRhs;
    }
    return self;
}
}   // namespace ns_BSAutoLock_BSReadWriteLock_BSAutoLockReadLockPolicy_operator_assign

// @f4 0x141d79420  Havok/physics/physics/dynamics/body/hknpBodyQuality.inl:11
namespace ns_hknpBodyQuality_operator_eq {
int hkString_memCmp(const void* a, const void* b, unsigned long long size);

// src: reasoned; true when the 16-byte values compare equal through hkString_memCmp. Name unknown.
bool hknpBodyQuality_operator_eq(const void* a, const void* other)
{
    return hkString_memCmp(a, other, 0x10) == 0;
}
}   // namespace ns_hknpBodyQuality_operator_eq

// @f4 0x141d79700  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_7f50d2d3_operator_call {


class LockedObject : public hkReferencedObject {
public:
    uint8_t unk10[0x6c8];
    BSReadWriteLock lock;
};

// Unlocks the object and drops a reference; always continues.
uint32_t BSTSetBase_SetForEachConstShimFunctor_lambda_7f50d2d3_operator_call(void* unused, LockedObject** akKey) {
    LockedObject* locked = *akKey;
    locked->lock.UnlockWrite();
    locked->removeReference();
    return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_7f50d2d3_operator_call

// @f4 0x141d79750  bscore/bstset.h:155
namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_dfcf8f7c_operator_call {
struct Arg1;

struct Arg1
{
	unsigned __int64 u0;
};

void BSReadWriteLock_LockForWrite(unsigned __int64);

unsigned int BSTSetBase_SetForEachConstShimFunctor_lambda_dfcf8f7c_operator_call(void*, Arg1* akKey)
{
	BSReadWriteLock_LockForWrite(akKey->u0 + 0x6d8);
	return BSContainer::Continue;
}
}   // namespace ns_BSTSetBase_SetForEachConstShimFunctor_lambda_dfcf8f7c_operator_call

// @f4 0x141d79770
namespace ns_BSTArray_scalar_deleting_dtor_bhkNPCollisionObject {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTArray_scalar_deleting_dtor_bhkNPCollisionObject(void* apArg1, int apArg2)
{
    BSTArray_NiPointer_bhkNPCollisionObject_BSTArrayHeapAllocator_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_BSTArray_scalar_deleting_dtor_bhkNPCollisionObject

// @f4 0x141d797d0
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkCharProxyController {
// The global heap and its singleton state (2 = initialised).
extern char MemoryManager_Instance_cbuffer[];
extern int MemoryManager_Instance_uiinitFence;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object* BSTScatterTableEntry_scalar_deleting_dtor_bhkCharProxyController(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object* Object::BSTScatterTableEntry_scalar_deleting_dtor_bhkCharProxyController(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, this, false);
    }
    return this;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkCharProxyController

// @f4 0x141d79820
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkCharRigidBodyController {
extern int MemoryManager_Instance_uiinitFence;
extern uint64_t MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_dtor_bhkCharRigidBodyController(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, object, 0);
    }
    return object;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_bhkCharRigidBodyController

// @f4 0x141d79870
namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hknpBSWorld {
extern "C" {
extern uint32_t MemoryManager_Instance_uiinitFence;
extern uint8_t MemoryManager_Instance_cbuffer[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (MemoryManager_Instance_uiinitFence != 2) {
        MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    }
    MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_dtor_hknpBSWorld(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace ns_BSTScatterTableEntry_scalar_deleting_dtor_hknpBSWorld

// @f4 0x141d798c0
namespace ns_DeferredPhysicsWorld_Command_scalar_deleting_dtor {
union PackedReferenceCounts
{
    long value;
    struct
    {
        unsigned int references : 16;
        unsigned int flags : 16;
    } parts;
};

struct PackedReferenceObject
{
    void** vtable;
    PackedReferenceCounts counts;
};

extern unsigned int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer;
extern void MemoryManager_UpdateInitState(void* allocator, unsigned int* state);
extern void MemoryManager_Deallocate(void* allocator, void* object, bool aligned);

// src: reasoned name; releases a packed reference and optionally frees its aligned owner.
void* DestroyPackedReferenceOwner(void* owner, unsigned int flags)
{
    PackedReferenceObject** slot = reinterpret_cast<PackedReferenceObject**>(
        static_cast<char*>(owner) + 0x20);
    PackedReferenceObject* object = *slot;
    if (object && object->counts.parts.flags) {

        PackedReferenceCounts expected;
        PackedReferenceCounts desired;
        do {
            expected.value = object->counts.value;
            desired = expected;
            --desired.parts.references;
        } while (_InterlockedCompareExchange(&object->counts.value,
                    desired.value, expected.value) != expected.value);
        if (!desired.parts.references) {
            typedef void (*Release)(PackedReferenceObject*);
            ((Release)object->vtable[3])(object);
        }
    }
    *slot = 0;
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, owner, true);
    }
    return owner;
}
}   // namespace ns_DeferredPhysicsWorld_Command_scalar_deleting_dtor

// @f4 0x141d79960
namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpBodyManager {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpBodyManagerGlobalSlotVoidCdeclHknpWorldHknpBodyManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpBodyManagerGlobalSlotVoidCdeclHknpWorldHknpBodyManager(void* object, uint32_t flags) {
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
}   // namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpBodyManager

// @f4 0x141d799a0
namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpConstraintManager {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpConstraintManagerGlobalSlotVoidCdeclHknpWorldHknpConstraintManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpConstraintManagerGlobalSlotVoidCdeclHknpWorldHknpConstraintManager(void* object, uint32_t flags) {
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
}   // namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpConstraintManager

// @f4 0x141d799e0
namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpMotionManager {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpMotionManagerGlobalSlotVoidCdeclHknpWorldHknpMotionManager; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpMotionManagerGlobalSlotVoidCdeclHknpWorldHknpMotionManager(void* object, uint32_t flags) {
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
}   // namespace ns_hkSignal2_GlobalSlot_scalar_deleting_dtor_hknpMotionManager

// @f4 0x141d79a20
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkTrapListener {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfbhkTrapListener; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfbhkTrapListener(void* object, uint32_t flags) {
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
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_bhkTrapListener

// @f4 0x141d79a60
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpSolverData_hknpBSWorld {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI MemberSlotOfhknpBSWorld; REASONED destroys the object and conditionally releases its storage.
void* DeleteMemberSlotOfhknpBSWorld(void* object, uint32_t flags) {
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
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpSolverData_hknpBSWorld

// @f4 0x141d79aa0
namespace ns_hkSignal3_MemberSlot_scalar_deleting_dtor_hknpConstraintCinfo {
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
void* hkSignal3_MemberSlot_scalar_deleting_dtor(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal3_MemberSlot_scalar_deleting_dtor_hknpConstraintCinfo

// @f4 0x141d79ae0
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hkHandle_hknpBSWorld {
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
void* hkSignal2_MemberSlot_scalar_deleting_dtor_hknpWorld_hkHandle_2_hknpConstraintIdDiscriminant_hknpBSWorld(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hkHandle_hknpBSWorld

// @f4 0x141d79b20
namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_hknpBSWorld {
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
void* hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_hknpBSWorld(hkSlot* self, unsigned int flags)
{
    self->hkSlot::~hkSlot();
    if (flags & 1)
    {
        hkMemoryRouter::getInstance().heap().blockFree(self, 0x20);
    }
    return self;
}
}   // namespace ns_hkSignal2_MemberSlot_scalar_deleting_dtor_hknpBodyId_hknpBSWorld

// @f4 0x141d79b60
namespace ns_bhkBlockStreamAllocator_2048_scalar_deleting_dtor {
struct Object;
struct Result0;
struct Result2;
struct Result4;
class hkMemoryAllocator;

struct Object
{
	void** pVtable;
	char pad08[0x2];
	unsigned short ua;
	char pad0c[0x4];
	unsigned __int64 u10;
	unsigned __int64 u18;
};

struct Result0
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result2
{
	char pad00[0x58];
	unsigned __int64 u58;
};

struct Result4
{
	char pad00[0x58];
	hkMemoryAllocator* p58;
};

class hkMemoryAllocator
{

public:
	virtual void V0();
	virtual void blockAlloc();
	virtual void blockFree(Object*, unsigned int);
};

extern unsigned int hkMemoryRouter_s_memoryRouter;
extern void* bhkBlockStreamAllocator_2048_vftable[];
extern void* hkBaseObject_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
void hkMemoryRouter_alignedFree(unsigned __int64, unsigned __int64);

Object* bhkBlockStreamAllocator_2048_scalar_deleting_dtor(Object* apThis, unsigned int auiArg1)
{
	unsigned __int64 u102 = apThis->u10;
	apThis->pVtable = bhkBlockStreamAllocator_2048_vftable;
	Result0* r0 = (Result0*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_alignedFree(r0->u58, u102);
	unsigned __int64 u182 = apThis->u18;
	Result2* r2 = (Result2*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	hkMemoryRouter_alignedFree(r2->u58, u182);
	apThis->pVtable = hkBaseObject_vftable;
	if (((unsigned char)((unsigned int)auiArg1) & 1))
	{
	unsigned short v2 = apThis->ua;
	unsigned int v3;
	v3 = 0x38;
	if ((unsigned short)v2 != 0xffff)
	{
	v3 = (unsigned short)v2;
	}
	Result4* r4 = (Result4*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
	r4->p58->blockFree(apThis, v3);
	}
	return apThis;
}
}   // namespace ns_bhkBlockStreamAllocator_2048_scalar_deleting_dtor

// @f4 0x141d79c10
namespace ns_hkRefPtr_hclBSClothParameterizedWindAction_scalar_deleting_dtor {

// An hkRefPtr<T> (one reference-counted Havok object pointer).  src: reasoned
struct LocalHkRefPtr {
    LocalHkRefPtr& Clear();

    hkReferencedObject* object;
};

// src: reasoned name (drops the reference and clears the pointer)
LocalHkRefPtr& LocalHkRefPtr::Clear()
{
    if (object)
        object->removeReference();
    object = 0;
    return *this;
}
}   // namespace ns_hkRefPtr_hclBSClothParameterizedWindAction_scalar_deleting_dtor

// @f4 0x141d79c80
namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_dtor {
// Reference: saved FNV hkpcharacterproxy.cpp owned-array teardown; target stride48, global allocator, and independent outer MemoryManager release.
struct Entry {unsigned __int64 field0,field8,field10,field18,field20,field28;};
struct Allocator {virtual void slot0();virtual void slot1();virtual void slot2();virtual void slot3();virtual void Free(void*,unsigned);};extern Allocator hkContainerHeapAllocator_s_alloc;
struct Array {Entry* data;int count;unsigned capacity;void Clear(Allocator* allocator){unsigned cap=capacity;count=0;if((cap&0x80000000)==0)allocator->Free(data,(cap&0x3fffffff)*sizeof(Entry));data=0;capacity=0x80000000;}};
struct MemoryManager {void MemoryManager_UpdateInitState(int*);void Deallocate(void*,bool);};extern MemoryManager MemoryManager_Instance_cbuffer;extern int MemoryManager_Instance_uiinitFence;
struct DeferredHkObjectInteractionsCmd {void* field0;Array entries;DeferredHkObjectInteractionsCmd* bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_dtor(unsigned);};
DeferredHkObjectInteractionsCmd* DeferredHkObjectInteractionsCmd::bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_dtor(unsigned flags){entries.Clear(&hkContainerHeapAllocator_s_alloc);if(flags&1){if(MemoryManager_Instance_uiinitFence!=2)MemoryManager_Instance_cbuffer.MemoryManager_UpdateInitState(&MemoryManager_Instance_uiinitFence);MemoryManager_Instance_cbuffer.Deallocate(this,false);}return this;}
}   // namespace ns_bhkCharProxyManager_DeferredHkObjectInteractionsCmd_scalar_deleting_dtor

// @f4 0x141d79d10
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpBodyManager {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpBodyManagerSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpBodyManagerSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpBodyManager

// @f4 0x141d79d50
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpConstraintManager {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long index);
extern uint32_t hkMemoryRouter_s_memoryRouter;

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* BlockAlloc(int32_t bytes);
    virtual void BlockFree(void* block, int32_t bytes);
};

struct StackAllocator
{
    void* dispatch;
    void* implementation;
    int32_t slabSize;
    void* cursor;
    void* limit;
    void* firstNonLifoEnd;
    void* cachedEmptySlab;
    hkMemoryAllocator* slabAllocator;
    hkMemoryAllocator* largeAllocator;
    hkMemoryAllocator* internalAllocator;
};

struct MemoryRouter
{
    StackAllocator stack;
    hkMemoryAllocator* temporary;
    hkMemoryAllocator* heap;
};

class hkSlot
{
public:
    virtual ~hkSlot() throw() {}

    hkSlot* next;
    void* callbackOwner;
    hkSlot* hkSignal2_Slot_scalar_deleting_dtor_hknpConstraintManager(uint32_t deleteFlags);
};

hkSlot* hkSlot::hkSignal2_Slot_scalar_deleting_dtor_hknpConstraintManager(uint32_t deleteFlags)
{
    this->hkSlot::~hkSlot();
    if (deleteFlags & 1)
    {
        MemoryRouter* router = static_cast<MemoryRouter*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        router->heap->BlockFree(this, sizeof(hkSlot));
    }
    return this;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpConstraintManager

// @f4 0x141d79d90
namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpMotionManager {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal2HknpWorldHknpMotionManagerSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal2HknpWorldHknpMotionManagerSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal2_Slot_scalar_deleting_dtor_hknpMotionManager

// @f4 0x141d79dd0
namespace ns_hkSignal3_Slot_scalar_deleting_dtor_hknpConstraintCinfo {
extern const void* const hkSlot_vftable[];
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI HkSignal3HknpWorldHknpConstraintCinfoConstHkHandleUnsignedInt2_HknpConstraintIdDiscriminantSlot; REASONED destroys the object and conditionally releases its storage.
void* DeleteHkSignal3HknpWorldHknpConstraintCinfoConstHkHandleUnsignedInt2_HknpConstraintIdDiscriminantSlot(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = hkSlot_vftable;
    if (flags & 1) {
        const uint32_t size = 24;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hkSignal3_Slot_scalar_deleting_dtor_hknpConstraintCinfo

// @f4 0x141d79e10
namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor

// @f4 0x141d79e70
namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(void*, int);

void* bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_scalar_deleting_dtor

// @f4 0x141d79ed0
namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void*, int);

void* DeferredPhysicsWorld_ThreadLocalCommands_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    DeferredPhysicsWorld_ThreadLocalCommands_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_DeferredPhysicsWorld_ThreadLocalCommands_scalar_deleting_dtor

// @f4 0x141d79f30
namespace ns_bhkCharProxyManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharProxyManager_dtor(void*, int);

void* bhkCharProxyManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharProxyManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_bhkCharProxyManager_scalar_deleting_dtor

// @f4 0x141d79f90
namespace ns_bhkCharRigidBodyManager_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void bhkCharRigidBodyManager_dtor(void*, int);

void* bhkCharRigidBodyManager_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkCharRigidBodyManager_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 0);
    }
    return apArg1;
}
}   // namespace ns_bhkCharRigidBodyManager_scalar_deleting_dtor

// @f4 0x141d79ff0
namespace ns_bhkMultithreadedSystem_scalar_deleting_dtor {
// Data and callees, by address.
extern char MemoryManager_Instance_cbuffer;
extern int MemoryManager_Instance_uiinitFence;

void bhkMultithreadedSystem_dtor(void* self);
void MemoryManager_UpdateInitState(void* pool, void* initState);
void MemoryManager_Deallocate(void* pool, void* block, int zero);

// Runs the object's teardown; when bit 0 of flags is set, releases the block through the shared pool.
// Returns the object pointer.
void* bhkMultithreadedSystem_scalar_deleting_dtor(void* self, uint32_t flags) {
    bhkMultithreadedSystem_dtor(self);
    if (flags & 1) {
        if (MemoryManager_Instance_uiinitFence != 2) {
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, self, 0);
    }
    return self;
}
}   // namespace ns_bhkMultithreadedSystem_scalar_deleting_dtor

// @f4 0x141d7a050
namespace ns_bhkWorld_scalar_deleting_dtor {
extern int MemoryManager_Instance_uiinitFence;
extern unsigned char MemoryManager_Instance_cbuffer[];
void MemoryManager_Deallocate(void*, void*, unsigned char);
void MemoryManager_UpdateInitState(void*, void*);
void bhkWorld_dtor(void*, int);

void* bhkWorld_scalar_deleting_dtor(void* apArg1, int apArg2)
{
    bhkWorld_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (MemoryManager_Instance_uiinitFence != 2)
        {
            MemoryManager_UpdateInitState(MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        }
        MemoryManager_Deallocate(MemoryManager_Instance_cbuffer, apArg1, 1);
    }
    return apArg1;
}
}   // namespace ns_bhkWorld_scalar_deleting_dtor

// @f4 0x141d7a0b0
namespace ns_hclBSWorld_scalar_deleting_dtor {
void hclWorld_dtor(void* object);
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long);
extern unsigned long hkMemoryRouter_s_memoryRouter;
typedef void (*FreePhysicsStorage)(void*, void*, uint32_t);

// src: RTTI hclBSWorld; REASONED destroys the object and conditionally releases its storage.
void* DeletehclBSWorld(void* object, uint32_t flags) {
    hclWorld_dtor(object);
    if (flags & 1) {
        uint16_t storedSize = *reinterpret_cast<uint16_t*>(static_cast<unsigned char*>(object) + 0xA);
        const uint32_t size = storedSize == 0xFFFF ? 168 : storedSize;
        auto context = static_cast<unsigned char*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        void* allocator = *reinterpret_cast<void**>(context + 0x58);
        auto methods = *static_cast<FreePhysicsStorage**>(allocator);
        methods[2](allocator, object, size);
    }
    return object;
}
}   // namespace ns_hclBSWorld_scalar_deleting_dtor

// @f4 0x141d7a110
namespace ns_hknpBSShapeCodec_scalar_deleting_dtor {
// src: PC_PDB_2019 0x141d7a110
// hknpBSShapeCodec is the shape tag codec the Havok world installs: a reference counted
// hknpShapeTagCodec that is also a static singleton. Its deleting destructor releases the
// singleton and, when the delete flag is set, returns the storage to Havok's thread-local
// memory router, using the allocation size recorded in the object header (0xFFFF means the
// object was allocated as a plain block of its own size).

extern unsigned int hkMemoryRouter_s_memoryRouter;   // hkMemoryRouter's thread-local slot index
extern void* BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec;          // hknpBSShapeCodec* pinstanceS
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long tlsSlot);




class hknpShapeTagCodec : public hkBaseObject
{
public:
    virtual ~hknpShapeTagCodec() { }

    unsigned short m_refCount;    // +0x08
    unsigned short m_memSize;     // +0x0a
    unsigned int m_unk0c;         // +0x0c
    unsigned char m_type;         // +0x10
};

template <class T>
class BSTSingletonSDM
{
};

class hknpBSShapeCodec : public hknpShapeTagCodec, public BSTSingletonSDM<hknpBSShapeCodec>
{
public:
    virtual ~hknpBSShapeCodec()
    {
        BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec = 0;
    }

    unsigned int m_unk18;   // +0x18, the class occupies 0x20 bytes

    static void operator delete(void* p, unsigned __int64 nbytes)
    {
        unsigned int numBytes = (unsigned int)nbytes;
        unsigned short recorded = ((hknpBSShapeCodec*)p)->m_memSize;
        if (recorded != 0xFFFF)
            numBytes = recorded;
        hkMemoryRouter::getInstance().heap().blockFree(p, numBytes);
    }
};

// The codec's storage; destroying it releases the singleton.
hknpBSShapeCodec g_shapeCodec;
}   // namespace ns_hknpBSShapeCodec_scalar_deleting_dtor

// @f4 0x141d7a180
namespace ns_hknpBSWorld_scalar_deleting_dtor {
struct hknpBSWorld;
struct hkMemoryAllocator;
struct Object3;
struct Object4;

struct hknpBSWorld
{
    void* m0; // +0x0
    uint8_t pad8[2];
    unsigned short ma; // +0xa
    uint8_t padc[0x6dc];
    unsigned char m6e8; // +0x6e8
    uint8_t pad6e9[0x2f];
    void* ConstrainedBodyFromBody_m_elem; // +0x718
    int ConstrainedBodyFromBody_m_numElems; // +0x720
    int ConstrainedBodyFromBody_m_hashMod; // +0x724
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void* blockFree(void*, int);
};

struct Object3
{
    uint8_t pad0[0x58];
    Object4* m58; // +0x58
};

struct Object4
{
    virtual void vf1() throw();
    virtual void blockAlloc();
    virtual void* blockFree(void*, int);
};

extern int32_t hkMemoryRouter_s_memoryRouter;
extern unsigned char hknpBSWorld_vftable[];
extern bool hkContainerHeapAllocator_s_alloc[];
void* BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(void*);
void* hknpWorld_dtor(void*);
extern "C" __declspec(dllimport) Object3* __stdcall TlsGetValue(int);

void* hknpBSWorld_scalar_deleting_dtor(hknpBSWorld* apArg1, unsigned int apArg2)
{
    apArg1->m0 = hknpBSWorld_vftable;
    if (0 == ((&apArg1->ConstrainedBodyFromBody_m_numElems)[0] & 0x80000000))
    {
        auto t1 = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        auto t2 = apArg1->ConstrainedBodyFromBody_m_elem;
        (t1)->blockFree(t2, apArg1->ConstrainedBodyFromBody_m_hashMod * 8 + 8);
    }
    BSTScatterTableBase_dtor_hknpBodyId_BSTSetKeyValuePolicy(&apArg1->m6e8);
    hknpWorld_dtor(apArg1);
    int value7 = apArg2;
    if ((apArg2 & 1) != 0)
    {
        int value4 = 0x730;
        if (apArg1->ma != 0xffff)
        {
            value4 = apArg1->ma;
        }
        Object3* __restrict result4 = TlsGetValue(hkMemoryRouter_s_memoryRouter);
        result4->m58->blockFree(apArg1, value4);
        value7 = value4;
    }
    return apArg1;
}
}   // namespace ns_hknpBSWorld_scalar_deleting_dtor

// @f4 0x141d7a230
namespace ns_hknpBackfaceCollisionModifier_scalar_deleting_dtor {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint8_t hknpModifier_vftable[];
extern uint64_t BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier;
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);

uint64_t * hknpBackfaceCollisionModifier_scalar_deleting_dtor(uint64_t *argument1,uint64_t argument2)
{
  int64_t value1;

  BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier = 0;
  *argument1 = reinterpret_cast<uint64_t>(hknpModifier_vftable);
  if ((argument2 & 1) != 0) {
    value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
    ((Callback3V)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 0x10)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(argument1), (uint64_t)(0x10));
  }
  return argument1;
}
}   // namespace ns_hknpBackfaceCollisionModifier_scalar_deleting_dtor

// @f4 0x141d7a280  bscore/BSTArray.inl:602
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Add {
// The element type: the array holds pointers to keywords.
struct Keyword;

// The array object: the heap block and its capacity, followed by the element count.
struct KeywordPointerArray
{
    BSTArrayHeapAllocator storage;  // 0x00
    BSTArrayBase base;              // 0x10
};

// Appends one keyword pointer, growing the array first when it is full, and returns its index.
uint32_t BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Add(KeywordPointerArray* array, Keyword* const& amValue)
{
    const uint32_t capacity = array->storage.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->storage);
    const uint32_t index = array->base.AddUninitialized(allocator, capacity, 8);
    new (static_cast<Keyword**>(array->storage.data) + index) Keyword*(amValue);
    return index;
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Add

// @f4 0x141d7a360  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_hknpSetBodyMassCommand {
extern "C" void* BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
extern "C" uint32_t BSTArrayBase_AddUninitialized(BSTArrayBase* self, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

struct Cls {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    BSTArrayBase base;
};

extern "C" void BSTArray_Add_DeferredPhysicsWorld(Cls* self, const __m128* amValue)
{
    struct {
        void* vtable;
        Cls* allocator;
    } functor;
    functor.vtable = &BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable;
    functor.allocator = self;
    uint32_t index = BSTArrayBase_AddUninitialized(&self->base, *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(&functor), self->capacity, 0x20);
    __m128* dest = reinterpret_cast<__m128*>(reinterpret_cast<uint8_t*>(self->data) + (static_cast<uint64_t>(index) << 5));
    if (dest != nullptr) {
        __m128 a = amValue[0];
        dest[0] = a;
        __m128 b = amValue[1];
        dest[1] = b;
    }
}
}   // namespace ns_BSTArray_Add_hknpSetBodyMassCommand

// @f4 0x141d7a3c0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_hknpSetBodyPositionCommand {
class hknpBSWorld;

struct __declspec(align(16)) hknpSetBodyPositionCommand {
    uint32_t m0;
    uint32_t m1;
    uint32_t m_bodyId_m_value;
    uint32_t m_activationBehavior;
    __m128 m4;
};

namespace DeferredPhysicsWorld {
template <class T>
struct Command {
    T NPCommand;
    hknpBSWorld* pPhysicsWorld;
};
}

template <int N>
struct BSTAlignedHeapArrayAllocator {
    class Allocator {
    public:
        void* data;
        uint32_t capacity;
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();
        Allocator* allocator;
    };
};

typedef DeferredPhysicsWorld::Command<hknpSetBodyPositionCommand> Cmd;
typedef BSTAlignedHeapArrayAllocator<16>::Allocator Alloc;
typedef BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor Functor;

// BSTArray layout: the allocator is the primary base at offset 0; BSTArrayBase is the
// secondary base at offset 16 (the vptr and data pointer occupy the first 16 bytes).
struct MyArray : Alloc, BSTArrayBase {
    uint32_t Add(Cmd&& amValue);
};

// src: PC_PDB_2019 0x141d7a3c0
uint32_t MyArray::Add(Cmd&& amValue)
{
    Functor functor(this);
    uint32_t index = this->BSTArrayBase::AddUninitialized(functor, capacity, sizeof(Cmd));
    Cmd* item = (Cmd*)data + index;
    if (item) {
        memcpy(&item->NPCommand.m0, &amValue.NPCommand.m0, 16);
        item->NPCommand.m4 = amValue.NPCommand.m4;
        item->pPhysicsWorld = amValue.pPhysicsWorld;
    }
    return index;
}
}   // namespace ns_BSTArray_Add_hknpSetBodyPositionCommand

// @f4 0x141d7a440  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_hknpSetBodyTransformCommand {
class hknpApiCommand : public hkCommand { public: hknpBodyId m_bodyId; };


namespace hknpActivationBehavior { enum Enum { ACTIVATE=0 }; }
struct hknpSetBodyTransformCommand : hknpApiCommand {
    hknpActivationBehavior::Enum m_activationBehavior;
    hkTransformf m_transform;
};
class hknpBSWorld;
class DeferredPhysicsWorld { public: template<class T> struct Command { T NPCommand; hknpBSWorld* pPhysicsWorld; }; };
template<int Alignment> class BSTAlignedHeapArrayAllocator {
public:
    class Allocator;
    class AllocatorFunctor : public BSTArrayBase::IAllocatorFunctor {
    public:
        AllocatorFunctor(Allocator* value):allocator(value){}
        bool Allocate(unsigned int count,unsigned int itemSize);
        bool Reallocate(unsigned int minCount,unsigned int frontCount,unsigned int shiftCount,unsigned int backCount,unsigned int itemSize);
        void Deallocate();
        Allocator* allocator;
    };
};
template<int Alignment> class BSTAlignedHeapArrayAllocator<Alignment>::Allocator {
public: void* data; unsigned int capacity;
};
template<class T,class Allocator> class BSTArray : public Allocator, public BSTArrayBase { public: unsigned int Add(T&& amValue); };
// src: PC_PDB_2019 0x141d7a440
template<> unsigned int BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>,BSTAlignedHeapArrayAllocator<16>::Allocator>::Add(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>&& amValue) {
    BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor allocator(this);
    const unsigned int index=AddUninitialized(allocator,capacity,sizeof(DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>));
    new (static_cast<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>*>(data)+index)
        DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>(static_cast<DeferredPhysicsWorld::Command<hknpSetBodyTransformCommand>&&>(amValue));
    return index;
}


}   // namespace ns_BSTArray_Add_hknpSetBodyTransformCommand

// @f4 0x141d7a4e0  bscore/BSTArray.inl:602
namespace ns_BSTArray_Add_hknpSetBodyVelocityCommand {
template <uint32_t Alignment>
class BSTAlignedHeapArrayAllocator
{
public:
    class Allocator
    {
    public:
        void* data;             // 0x00
        uint32_t capacity;      // 0x08
    };

    struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor
    {
        AllocatorFunctor(Allocator* allocator) : allocator(allocator) {}
        bool Allocate(uint32_t count, uint32_t itemSize);
        bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
        void Deallocate();

        Allocator* allocator;
    };
};


class hknpBSWorld;

struct hknpSetBodyVelocityCommand
{
    hknpSetBodyVelocityCommand(const hknpSetBodyVelocityCommand& o) throw()
        : m_a(o.m_a), m_b(o.m_b), m_bodyId_m_value(o.m_bodyId_m_value), m_linearVelocity(o.m_linearVelocity), m_angularVelocity(o.m_angularVelocity) {}
    uint32_t m_a;                   // 0x00
    uint32_t m_b;                   // 0x04
    uint32_t m_bodyId_m_value;                   // 0x08
    hkVector4f m_linearVelocity;    // 0x10
    hkVector4f m_angularVelocity;   // 0x20
};

namespace DeferredPhysicsWorld
{
    template <class T>
    struct Command
    {
        Command(const Command& o) throw() : NPCommand(o.NPCommand), pPhysicsWorld(o.pPhysicsWorld) {}
        T NPCommand;                // 0x00
        hknpBSWorld* pPhysicsWorld; // 0x30
    };
}

template <class T, class A>
class BSTArray : public A
{
public:
    uint32_t Add(T&& amValue);
    BSTArrayBase base;      // 0x10
};

// src: PC_PDB_2019 0x141d7a4e0
template <class T, class A>
uint32_t BSTArray<T, A>::Add(T&& amValue)
{
    typename BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(this);
    uint32_t index = base.AddUninitialized(functor, this->capacity, sizeof(T));
    T* p = &static_cast<T*>(this->data)[index];
    new (p) T(amValue);
    return index;
}

template class BSTArray<DeferredPhysicsWorld::Command<hknpSetBodyVelocityCommand>, BSTAlignedHeapArrayAllocator<16>::Allocator>;
}   // namespace ns_BSTArray_Add_hknpSetBodyVelocityCommand

// @f4 0x141d7a570  bscore/bstlocklessqueue.h:218
namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Add {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeTail;
    uint32_t pad02;
    uint64_t gap3_00;
    uint64_t gap3_01;
    uint64_t gap3_02;
    uint64_t gap3_03;
    uint64_t gap3_04;
    uint64_t gap3_05;
    uint64_t gap3_06;
    uint64_t gap3_07;
    uint64_t gap3_08;
    uint64_t gap3_09;
    uint64_t gap3_10;
    uint64_t gap3_11;
    uint64_t gap3_12;
    uint64_t gap3_13;
    uint64_t gap3_14;
    volatile long writeHead;

    void BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Add(void* item);
};

// Pushes an item into a lock-free ring buffer and advances the write tail.
// src: reasoned name
void LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Add(void* apElement) {
    long head;
    for (head = writeHead; ; head = writeHead) {
        if (((readTail ^ (head + 1)) & 0xfff) == 0) {
            Sleep(0);
        } else if (_InterlockedCompareExchange(&writeHead, head + 1, head) == head) {
            break;
        }
    }
    items[head & 0xfff] = apElement;
    long tail = writeTail;
    if (items[tail & 0xfff]) {
        do {
            if (writeTail == writeHead) {
                break;
            }
            if (_InterlockedCompareExchange(&writeTail, tail + 1, tail) != tail) {
                break;
            }
            tail = writeTail;
        } while (items[tail & 0xfff]);
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Add

// @f4 0x141d7a650  bscore/BSTArray.inl:731
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_AddUninitialized {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BhkIWorldStepListenerPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BhkIWorldStepListener*));
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_AddUninitialized

// @f4 0x141d7a690  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_hknpBSScaleConvexShapeCommand {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace ns_BSTArray_AddUninitialized_hknpBSScaleConvexShapeCommand

// @f4 0x141d7a6d0  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_hknpSetBodyMassCommand {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize20(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x20);
}
}   // namespace ns_BSTArray_AddUninitialized_hknpSetBodyMassCommand

// @f4 0x141d7a710  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_hknpSetBodyPositionCommand {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize30(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x30);
}
}   // namespace ns_BSTArray_AddUninitialized_hknpSetBodyPositionCommand

// @f4 0x141d7a750  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_hknpSetBodyTransformCommand {
// Heap block of a BSTArray aligned to N bytes.  src: RTTI
template <uint32_t N>
class BSTAlignedHeapArrayAllocator
{
public:
	struct AllocatorFunctor : BSTArrayBase::IAllocatorFunctor  // src: RTTI
	{
		AllocatorFunctor(BSTAlignedHeapArrayAllocator* a_allocator) : allocator(a_allocator) {}
		bool Allocate(uint32_t count, uint32_t itemSize);
		bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
		void Deallocate();

		BSTAlignedHeapArrayAllocator* allocator;
	};

	void*    data;      // 00
	uint32_t capacity;  // 08
};

// src: reasoned - BSTArray of 0x60-byte elements (16-byte aligned heap): append one uninitialized element.
struct AlignedElementArray
{
	uint32_t BSTArray_AddUninitialized_DeferredPhysicsWorld();

	BSTAlignedHeapArrayAllocator<16> allocator;  // 00
	BSTArrayBase                     base;       // 10
};

uint32_t AlignedElementArray::BSTArray_AddUninitialized_DeferredPhysicsWorld()
{
	uint32_t capacity = allocator.capacity;
	BSTAlignedHeapArrayAllocator<16>::AllocatorFunctor functor(&allocator);
	return base.AddUninitialized(functor, capacity, 0x60);
}
}   // namespace ns_BSTArray_AddUninitialized_hknpSetBodyTransformCommand

// @f4 0x141d7a790  bscore/BSTArray.inl:731
namespace ns_BSTArray_AddUninitialized_hknpSetBodyVelocityCommand {
extern const void* const BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendAlignedEntryOfSize40(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields + 8);
    const void* callback[] = {BSTAlignedHeapArrayAllocator_AllocatorFunctor_vftable, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x10)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x40);
}
}   // namespace ns_BSTArray_AddUninitialized_hknpSetBodyVelocityCommand

// @f4 0x141d7a810  bscore/BSTScatterTable.h:1665
class MemoryManager;
class ArrayAllocator;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_hknpBSWorld(ArrayAllocator*, uint32_t count)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, count * elementSize, 0, false);
}

// @f4 0x141d7a970  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_Clear {
struct BhkCharProxyController;  // bhkCharProxyController

// BSTArray<bhkCharProxyController*, BSTArrayHeapAllocator>
struct BhkCharProxyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharProxyControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_bhkCharProxyController_BSTArrayHeapAllocator_Clear

// @f4 0x141d7a9a0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_Clear {
struct BhkCharRigidBodyController;  // bhkCharRigidBodyController

// BSTArray<bhkCharRigidBodyController*, BSTArrayHeapAllocator>
struct BhkCharRigidBodyControllerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkCharRigidBodyControllerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_bhkCharRigidBodyController_BSTArrayHeapAllocator_Clear

// @f4 0x141d7a9d0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Clear {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BhkIWorldStepListenerPtrArray::Clear(bool abFreeMemory)
{
    if (data) {
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Clear

// @f4 0x141d7aa00  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_hknpBSScaleConvexShapeCommand {
typedef uint64_t code_t(...);

void BSTAlignedHeapArrayAllocatorBase_Deallocate(uint64_t);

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

void BSTArray_Clear_hknpBSScaleConvexShapeCommand(int64_t *self,char abFreeMemory)
{

  int64_t *pl2;
  int64_t *pl3;
  uint64_t u4;

  if (*self != 0) {
    if (*(uint32_t *)(self + 2) != 0) {
      pl3 = (int64_t *)(*self + 0x20);
      u4 = (uint64_t)*(uint32_t *)(self + 2);
      do {
        pl2 = (int64_t *)*pl3;
        if ((pl2 != (int64_t *)0x0)) {
          HkRemoveReference(pl2);
        }
        *pl3 = 0;
        pl3 = pl3 + 8;
        u4 = u4 - 1;
      } while (u4 != 0);
    }
    if (abFreeMemory != '\0') {
      BSTAlignedHeapArrayAllocatorBase_Deallocate((uint64_t)(self));
    }
    *(uint32_t *)(self + 2) = 0;
  }
  return;
}
}   // namespace ns_BSTArray_Clear_hknpBSScaleConvexShapeCommand

// @f4 0x141d7aab0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_hknpSetBodyMassCommand {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_hknpSetBodyMassCommand(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_hknpSetBodyMassCommand

// @f4 0x141d7aae0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_hknpSetBodyPositionCommand {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_hknpSetBodyPositionCommand(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_hknpSetBodyPositionCommand

// @f4 0x141d7ab10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_hknpSetBodyTransformCommand {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_hknpSetBodyTransformCommand(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_hknpSetBodyTransformCommand

// @f4 0x141d7ab40  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_hknpSetBodyVelocityCommand {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_hknpSetBodyVelocityCommand(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_hknpSetBodyVelocityCommand

// @f4 0x141d7ab70  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AddConstraintImmediateCmd {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_AddConstraintImmediateCmd(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AddConstraintImmediateCmd

// @f4 0x141d7aba0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_AddDynamicBodyContactCmd {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_AddDynamicBodyContactCmd(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_AddDynamicBodyContactCmd

// @f4 0x141d7abd0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_DeferredHkObjectInteractionsCmd {
struct Object;
struct Object2;
struct Object3;
struct hkMemoryAllocator;

struct Object
{
    Object2* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object2
{
    uint8_t pad0[0x14];
    unsigned char m14; // +0x14
};

struct Object3
{
    void* m0; // +0x0
    int m8; // +0x8
    int mc; // +0xc
};

struct hkMemoryAllocator
{
    virtual void vf0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void* bufFree(void*, int);
};

extern unsigned char hkContainerHeapAllocator_s_alloc[];
void* BSTAlignedHeapArrayAllocatorBase_Deallocate(Object*);

void BSTArray_Clear_DeferredHkObjectInteractionsCmd(Object* apArg1, unsigned char abFreeMemory)
{
    Object3* value9 = (Object3*)apArg1->m0;
    if (apArg1->m0 != 0)
    {
        Object3* value7 = (Object3*)apArg1->m0;
        if (apArg1->m10 != 0)
        {
            void* value = &apArg1->m0->m14;
            int value2 = apArg1->m10;
            Object3* cur = (Object3*)value;
            unsigned __int64 cur2 = (unsigned int)value2;
            do
            {
                int value5 = ((Object3*)((uint8_t*)cur - 0xc))->mc;
                ((Object3*)((uint8_t*)cur - 0xc))->m8 = 0;
                if (value5 >= 0)
                {
                    ((hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc)->bufFree(((Object3*)((uint8_t*)cur - 0xc))->m0, ((value5 & 0x3fffffff) + (value5 & 0x3fffffff) * 2) * 0x10);
                }
                ((Object3*)((uint8_t*)cur - 0xc))->m0 = 0;
                ((Object3*)((uint8_t*)cur - 0xc))->mc = 0x80000000;
                cur = (Object3*)((uint8_t*)cur + 0x18);
                cur2 = cur2 - 1;
            } while ((cur2) != 0);
            value7 = cur;
        }
        if (abFreeMemory != 0)
        {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(apArg1);
        }
        apArg1->m10 = 0;
        value9 = value7;
    }
}
}   // namespace ns_BSTArray_Clear_DeferredHkObjectInteractionsCmd

// @f4 0x141d7ac80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkCharProxyManager_HandleBumpedCharacterCmd {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkCharProxyManager_HandleBumpedCharacterCmd(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkCharProxyManager_HandleBumpedCharacterCmd

// @f4 0x141d7acb0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkCharRigidBodyManager_HandleBumpedCharacterCmd {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_bhkCharRigidBodyManager_HandleBumpedCharacterCmd(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkCharRigidBodyManager_HandleBumpedCharacterCmd

// @f4 0x141d7ace0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_SetCharRBLinVelCmd {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_SetCharRBLinVelCmd(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_SetCharRBLinVelCmd

// @f4 0x141d7ad10  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds {
extern "C" void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(void*);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
    uint64_t v9;
    uint64_t v10;
    uint64_t v11;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds

// @f4 0x141d7ad80  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds {
extern "C" void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(void*);
extern "C" void BSTAlignedHeapArrayAllocatorBase_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t v8;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds(Arr* arr, bool abFreeMemory) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds

// @f4 0x141d7adf0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_ThreadLocalCommands {
// DeferredPhysicsWorld::ThreadLocalCommands (168 bytes)
struct DeferredPhysicsWorld_ThreadLocalCommands {
    // DeferredPhysicsWorld::ThreadLocalCommands::~ThreadLocalCommands  // src: modding community (Buffout 4 PDB)
    void DeferredPhysicsWorld_ThreadLocalCommands_dtor();

    uint8_t bytes[168];
};

// BSTArray<DeferredPhysicsWorld::ThreadLocalCommands, BSTArrayHeapAllocator>
struct DeferredPhysicsWorld_ThreadLocalCommandsArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array: destroys every item; frees the block too when freeMemory is set.
void DeferredPhysicsWorld_ThreadLocalCommandsArray::Clear(bool abFreeMemory)
{
    if (data) {
        DeferredPhysicsWorld_ThreadLocalCommands* items = static_cast<DeferredPhysicsWorld_ThreadLocalCommands*>(data);
        uint32_t count = size;
        for (uint32_t i = 0; i < count; i++) {
            items[i].DeferredPhysicsWorld_ThreadLocalCommands_dtor();
        }
        if (abFreeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_ThreadLocalCommands

// @f4 0x141d7ae60  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_TriggerVolumeEventCmd {
void BSTAlignedHeapArrayAllocatorBase_Deallocate(void* array);

// src: REASONED; Clears the array and optionally frees its storage.
void BSTArray_Clear_TriggerVolumeEventCmd(void* array, bool abFreeMemory) {
    if (*static_cast<void**>(array)) {
        if (abFreeMemory) {
            BSTAlignedHeapArrayAllocatorBase_Deallocate(array);
        }
        auto bytes = static_cast<unsigned char*>(array);
        reinterpret_cast<BSTArrayBase*>(bytes + 0x10)->size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_TriggerVolumeEventCmd

// @f4 0x141d7ae90  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_NiPointer_bhkNPCollisionObject {
struct Entry;

struct EntryArray
{
    Entry* entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t size;

    void BSTArray_Clear_NiPointer_bhkNPCollisionObject(bool releaseStorage);
};

void BSTArray_DestructItems_NiPointer_bhkNPCollisionObject(EntryArray* array, uint32_t first, uint32_t count);
void BSTArrayHeapAllocator_Deallocate(Entry** entries);

void EntryArray::BSTArray_Clear_NiPointer_bhkNPCollisionObject(bool abFreeMemory)
{
    if (entries)
    {
        BSTArray_DestructItems_NiPointer_bhkNPCollisionObject(this, 0, size);
        if (abFreeMemory)
            BSTArrayHeapAllocator_Deallocate(&entries);
        size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_NiPointer_bhkNPCollisionObject

// @f4 0x141d7aed0  bscore/BSTArray.inl:1188
namespace ns_BSTArray_Clear_hkRefPtr {
// An object whose low 16 bits at +08 hold the reference count.
class hkReferencedObject {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void getClassType();
    virtual void DeleteThis();

    void DecRef()
    {
        uint32_t oldValue;
        uint32_t newValue;
        do {
            oldValue = refCount;
            newValue = ((oldValue - 1) ^ oldValue) & 0xFFFF ^ oldValue;
        } while ((uint32_t)_InterlockedCompareExchange((long*)&refCount, (long)newValue, (long)oldValue) != oldValue);
        if ((newValue & 0xFFFF) == 0) {
            DeleteThis();
        }
    }

    uint32_t refCount;
};

struct RefCountedArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void BSTArray_Clear_hkRefPtr(RefCountedArray* array, bool abFreeMemory)
{
    hkReferencedObject** item = static_cast<hkReferencedObject**>(array->allocator.data);
    if (item) {
        uint32_t size = array->base.size;
        for (uint32_t i = 0; i < size; ++i) {
            hkReferencedObject* object = *item;
            if (object && (uint16_t)(object->refCount >> 16) != 0) {
                object->DecRef();
            }
            *item = 0;
            ++item;
        }
        if (abFreeMemory) {
            array->allocator.Deallocate();
        }
        array->base.size = 0;
    }
}
}   // namespace ns_BSTArray_Clear_hkRefPtr

// @f4 0x141d7afa0  bscore/bstlocklessqueue.h:202
namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear {
// BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear: clears the object's 0x8000-byte table and empties its four 128-byte buckets.
// src: reasoned (name unknown)

struct Object {
    void BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear();

    uint64_t       table[0x1000];  // 0
    Bucket buckets[4];    // 8000
};

void Object::BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear()
{
    memset(table, 0, sizeof(table));
    buckets[0].count = 0;
    buckets[2].count = 0;
    buckets[1].count = 0;
    buckets[3].count = 0;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Clear

// @f4 0x141d7aff0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_DeferredPhysicsWorld {
extern char BSTScatterTableKernel_deadbeef_hknpBSWorld[];
void BSTAlignedHeapArrayAllocatorBase_ctor(void* allocator) throw();
void BSTArrayBase_ctor(BSTArrayBase* base) throw();

struct SubArrayAllocator
{
    void* data;
    uint32_t capacity;
};

struct SubArray
{
    SubArray()
    {
        BSTAlignedHeapArrayAllocatorBase_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
    SubArrayAllocator allocator;
    BSTArrayBase base;
};

struct Entry
{
    Entry() : count(0), flags(0), reserved(0), owner(BSTScatterTableKernel_deadbeef_hknpBSWorld), extra(0) {}
    SubArray array0;
    SubArray array1;
    SubArray array2;
    SubArray array3;
    SubArray array4;
    char pad78[0xc];
    uint32_t count;
    uint32_t flags;
    uint32_t reserved;
    void* owner;
    char pad98[8];
    void* extra;
};

struct EntryArray
{
    Entry* data;
};

// Constructs count entries in place, starting at index.
void BSTArray_ConstructDefaultItems_DeferredPhysicsWorld(EntryArray* array, uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry* entry = &array->data[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; ++i) {
        new (entry) Entry;
        ++entry;
    }
}
}   // namespace ns_BSTArray_ConstructDefaultItems_DeferredPhysicsWorld

// @f4 0x141d7b0d0  bscore/BSTArray.inl:1313
namespace ns_BSTArray_ConstructDefaultItems_bhkNPCollisionObject {
struct ArraySlot24 { char bytes[0x18]; };
void BSTArrayHeapAllocator_ctor(void* p); void BSTArrayBase_ctor(void* p);
struct ArraySlotArray { ArraySlot24* data; void ConstructRange(uint32_t index, uint32_t count); };
void ArraySlotArray::ConstructRange(uint32_t aiStartIndex, uint32_t aiCount) { ArraySlot24* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) { ArraySlot24* e = &p[i]; if (e) { BSTArrayHeapAllocator_ctor(e); BSTArrayBase_ctor(e->bytes + 0x10); } } }
}   // namespace ns_BSTArray_ConstructDefaultItems_bhkNPCollisionObject

// @f4 0x141d7b1f0  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkCharProxyController {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_bhkCharProxyController(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkCharProxyController

// @f4 0x141d7b230  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkCharRigidBodyController {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_bhkCharRigidBodyController(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_bhkCharRigidBodyController

// @f4 0x141d7b270  bscore/BSTScatterTable.h:1666
namespace ns_BSTScatterTableHeapAllocator_Deallocate_hknpBSWorld {
class MemoryManager;

extern MemoryManager MemoryManager_Instance_cbuffer;
extern uint32_t MemoryManager_Instance_uiinitFence;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_hknpBSWorld(void*, void* apBlock)
{
    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);

    MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, apBlock, false);
}
}   // namespace ns_BSTScatterTableHeapAllocator_Deallocate_hknpBSWorld

// @f4 0x141d7b370  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_Command {

// An hkRefPtr<T>; its destructor releases and clears the pointer.  src: reasoned (Havok hkRefPtr)
struct LocalHkRefPtr {
    // Drops the reference.
    ~LocalHkRefPtr()
    {
        if (object)
            object->removeReference();
        object = 0;
    }
    hkReferencedObject* object;
};

// An array element holding a reference-counted Havok object.  src: reasoned (size and offset from the loop)
struct HavokReferenceElement {
    uint8_t unk00[0x20];
    LocalHkRefPtr object;
    uint8_t unk28[0x18];
};

// An hkArray of those elements: only its data pointer is used here.  src: reasoned
struct HavokReferenceElementArray {
    HavokReferenceElement* data;
};

// src: reasoned name (destroys count elements from start)
void DestructHavokElements(HavokReferenceElementArray* array, unsigned int aiStartIndex, unsigned int aiCount)
{
    HavokReferenceElement* elements = array->data + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; i++)
        elements[i].~HavokReferenceElement();
}
}   // namespace ns_BSTArray_DestructItems_Command

// @f4 0x141d7b450  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_DeferredHkObjectInteractionsCmd {
class hkMemoryAllocator {
public:
    virtual void Slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void Free(void*, int) throw();
};

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct Item48 { char data[0x30]; };

struct Entry18
{
    uint64_t id;
    Item48* data;
    int size;
    uint32_t capacityAndFlags;

    void ClearAndDeallocate()
    {
        size = 0;
        if ((capacityAndFlags & 0x80000000) == 0)
        {
            hkMemoryAllocator& allocator = hkContainerHeapAllocator_s_alloc;
            allocator.Free(data, (capacityAndFlags & 0x3fffffff) * sizeof(Item48));
        }
        data = 0;
        capacityAndFlags = 0x80000000;
    }
};

struct Holder
{
    Entry18* entries;
    void BSTArray_DestructItems_DeferredHkObjectInteractionsCmd(uint32_t start, uint32_t count);
};

void Holder::BSTArray_DestructItems_DeferredHkObjectInteractionsCmd(uint32_t aiStartIndex, uint32_t aiCount)
{
    Entry18* e = entries + aiStartIndex;
    for (uint32_t i = 0; i < aiCount; ++i)
        e[i].ClearAndDeallocate();
}
}   // namespace ns_BSTArray_DestructItems_DeferredHkObjectInteractionsCmd

// @f4 0x141d7b510  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds {
struct Element96 { char bytes[0x60]; };
void bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(Element96* e);
struct Element96Array { Element96* data; void DestroyRange(uint32_t index, uint32_t count); };
void Element96Array::DestroyRange(uint32_t aiStartIndex, uint32_t aiCount) { Element96* p = data + aiStartIndex; for (uint32_t i = 0; i < aiCount; i++) bhkCharProxyManager_ThreadLocalCharRBDeferredCmds_dtor(&p[i]); }
}   // namespace ns_BSTArray_DestructItems_bhkCharProxyManager_ThreadLocalCharRBDeferredCmds

// @f4 0x141d7b550  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_bhkCharRigidBodyManager {
// The same machine code as BSTArray<BSPathingNode,BSTArrayHeapAllocator>::DestructItems(uint,uint) (0x1407a4250); the declarations below are named after that copy's types.

// BSPathingNode (72 bytes)
struct BSPathingNode {
    // BSPathingNode::~BSPathingNode  // src: modding community (Buffout 4 PDB)
    void bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();

    uint8_t bytes[72];
};

// BSTArray<BSPathingNode, BSTArrayHeapAllocator>
struct BSPathingNodeArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_DestructItems_bhkCharRigidBodyManager(uint32_t start, uint32_t count);  // BSTArray::DestructItems  // src: modding community (Buffout 4 PDB)
};

// Runs the destructor of count items from start (the block stays).
void BSPathingNodeArray::BSTArray_DestructItems_bhkCharRigidBodyManager(uint32_t aiStartIndex, uint32_t aiCount)
{
    BSPathingNode* item = &static_cast<BSPathingNode*>(data)[aiStartIndex];
    for (uint32_t i = 0; i < aiCount; i++) {
        item->bhkCharRigidBodyManager_ThreadLocalCharRBDeferredCmds_dtor();
        ++item;
    }
}
}   // namespace ns_BSTArray_DestructItems_bhkCharRigidBodyManager

// @f4 0x141d7b590  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_ThreadLocalCommands {
void DeferredPhysicsWorld_ThreadLocalCommands_dtor(void* element);

struct ElementArrayOwner
{
    uint8_t* elements;
};

void BSTArray_DestructItems_DeferredPhysicsWorld(ElementArrayOwner* owner, uint32_t aiStartIndex, uint32_t aiCount)
{
    uint8_t* element = owner->elements + (uint64_t)aiStartIndex * 0xa8;
    for (uint32_t i = 0; i < aiCount; ++i)
    {
        DeferredPhysicsWorld_ThreadLocalCommands_dtor(element);
        element += 0xa8;
    }
}
}   // namespace ns_BSTArray_DestructItems_ThreadLocalCommands

// @f4 0x141d7b5e0  bscore/BSTArray.inl:1452
namespace ns_BSTArray_DestructItems_bhkWorld {
struct bhkNPCollisionObject;

// src: PDB 1.10.155
template <class T>
struct NiPointer { T* ptr; };

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

struct bhkNPCollisionObject {
    virtual void unknownVirtual();
    virtual void decRef();
    volatile long refCount;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// src: PC_PDB_2019 0x141d7b5e0
void BSTArray<BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator>, BSTArrayHeapAllocator>::DestructItems(unsigned int aiStartIndex, unsigned int aiCount)
{
    typedef BSTArray<NiPointer<bhkNPCollisionObject>, BSTArrayHeapAllocator> ItemArray;
    ItemArray* item = reinterpret_cast<ItemArray*>((char*)this->data + (size_t)aiStartIndex * 24);
    if (aiCount != 0)
    {
        unsigned __int64 remaining = aiCount;
        do
        {
            NiPointer<bhkNPCollisionObject>* items = (NiPointer<bhkNPCollisionObject>*)item->data;
            if (items != nullptr)
            {
                unsigned int count = item->size;
                if (count != 0)
                {
                    unsigned __int64 n = count;
                    do
                    {
                        bhkNPCollisionObject* object = items->ptr;
                        if (object != nullptr)
                        {
                            uint32_t newRefCount = _InterlockedDecrement(&object->refCount);
                            if (newRefCount == 0)
                                object->decRef();
                        }
                        ++items;
                    } while (--n != 0);
                }
                item->Deallocate();
                item->size = 0;
            }
            BSTArrayBase_dtor(item);
            BSTArrayHeapAllocator_dtor(item);
            ++item;
        } while (--remaining != 0);
    }
}
}   // namespace ns_BSTArray_DestructItems_bhkWorld

// @f4 0x141d7b690  bscore/BSTArray.inl:1452

// An hkArray of hkRefPtr<T>: only its data pointer is used here.  src: reasoned
struct hkRefPtrArray {
    hkReferencedObject** data;
};

// src: reasoned name (drops the references of count pointers from start and clears them)
void ClearReferences(hkRefPtrArray* array, unsigned int start, unsigned int count)
{
    hkReferencedObject** pointers = array->data + start;
    for (unsigned int i = 0; i < count; i++) {
        if (pointers[i])
            pointers[i]->removeReference();
        pointers[i] = 0;
    }
}

// @f4 0x141d7b760  bscore/BSTScatterTable.h:236
namespace ns_BSTScatterTableKernel_GetNewEntry_hknpBSWorld {
struct hknpBSWorld; // src: PDB 1.10.155

// Scatter-table entry: the stored world pointer plus the link to the next
// entry in its bucket. src: PDB 1.10.155
// (BSTScatterTableEntry<hknpBSWorld *,hknpBSWorld *,BSTSetKeyValuePolicy>)
struct BSTScatterTableEntry
{
    hknpBSWorld* Item;              // offset 0
    BSTScatterTableEntry* pNext;    // offset 8
};

// Scatter-table kernel: free-list state of the table.
// src: PDB 1.10.155
// (BSTScatterTableKernel<BSTScatterTableTraits<hknpBSWorld *,...>,8>)
struct BSTScatterTableKernel
{
    char reserved;                  // offset 0
    unsigned int uiSize;            // offset 4
    unsigned int uiFree;            // offset 8
    unsigned int uiLastFree;        // offset 0xC
    BSTScatterTableEntry* pTerminator; // offset 0x10

    BSTScatterTableEntry* GetNewEntry(BSTScatterTableEntry* apTable);
};

// Returns an unused entry from the table's free list, or null when none is
// free. src: PDB 1.10.155 (BSTScatterTableKernel<...>::GetNewEntry)
BSTScatterTableEntry* BSTScatterTableKernel::GetNewEntry(BSTScatterTableEntry* apTable)
{
    unsigned int freeCount = uiFree;
    BSTScatterTableEntry* result = nullptr;
    if (freeCount != 0)
    {
        unsigned int mask = uiSize - 1;
        do
        {
            uiLastFree = mask & (uiLastFree - 1);
            BSTScatterTableEntry* entry = &apTable[uiLastFree];
            if (entry->pNext == nullptr)
                result = entry;
        } while (result == nullptr);
        uiFree = freeCount - 1;
    }
    return result;
}
}   // namespace ns_BSTScatterTableKernel_GetNewEntry_hknpBSWorld

// @f4 0x141d7b7b0  bscore/bstlocklessqueue.h:211
namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_hkBlockStreamBase {
// src: REASONED returns the forward distance between two masked ring indices.
int MeasureRingDistance4096At8000And8100(const int* fields) {
    const int to = fields[8256];
    const int from = fields[8192];
    if ((to & 4095) >= (from & 4095)) {
        return (to & 4095) - (from & 4095);
    }
    return (to & 4095) - (from & 4095) + 4096;
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_GetNumElements_hkBlockStreamBase

// @f4 0x141d7b7e0  bscore/BSTScatterTable.h:171
namespace ns_BSTScatterTableKernel_GetOccupied_hknpBSWorld {
// BSTScatterTableKernel_GetOccupied_hknpBSWorld: the first entry in [a_begin, a_end) whose pointer at +0x08 is set (a_end when none is).
// src: reasoned (name unknown); the skip test as a call keeps the loop top-tested (chaosen3)
struct Entry {
    uint64_t unk00;  // 00
    void*    value;  // 08
};

// An entry is skipped while it is inside the range and its pointer is empty.
static bool IsEmpty(const Entry* a_it, const Entry* a_end)
{
    return a_it < a_end && a_it->value == 0;
}

Entry* BSTScatterTableKernel_GetOccupied_hknpBSWorld(Entry* apStart, Entry* apEnd)
{
    while (IsEmpty(apStart, apEnd)) {
        ++apStart;
    }
    return apStart;
}
}   // namespace ns_BSTScatterTableKernel_GetOccupied_hknpBSWorld

// @f4 0x141d7b800  bshavok/bhkWorld.h:331
namespace ns_bhkWorld_GetRTTI {
class NiRTTI;
class bhkWorld;
extern const NiRTTI bhkWorld_ms_RTTI;

// src: RTTI identifies the receiver of bhkWorld_GetRTTI_2. The modding community identifies slot 2 as GetRTTI.
const NiRTTI* bhkWorld_GetRTTI(const bhkWorld*)
{
    return &bhkWorld_ms_RTTI;
}
}   // namespace ns_bhkWorld_GetRTTI

// @f4 0x141d7b810  bshavok/bhkWorld.h:436
extern void* bhkWorld_pRecFunctionA[];

void* bhkWorld_GetRecFunction(int32_t index)
{
    return bhkWorld_pRecFunctionA[index];
}

// @f4 0x141d7b820  bshavok/bhkWorld.h:358
// lea rax, [rcx + 0x50]. // src: reasoned name

void* bhkWorld_GethkOrigin(void* self)
{
    return (char*)self + 0x50;
}

// @f4 0x141d7b830  bscore/BSTScatterTable.h:1634
namespace ns_BSTScatterTableDefaultHashPolicy_hknpBSWorld_Hash {
void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_hknpBSWorld_Hash(void* unused, const uint64_t* aKey)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_uint64(&hash, *aKey, 0);
    return hash;
}
}   // namespace ns_BSTScatterTableDefaultHashPolicy_hknpBSWorld_Hash

// @f4 0x141d7b880  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_bhkBipedOrientationController {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_bhkBipedOrientationController[];
extern void* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;
void* bhkBipedOrientationController_ctor(void*);

void BSTSingletonSDM_InitSDM_bhkBipedOrientationController()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController == 0)
    {
        BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = bhkBipedOrientationController_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_bhkBipedOrientationController);
    }
}
}   // namespace ns_BSTSingletonSDM_InitSDM_bhkBipedOrientationController

// @f4 0x141d7b8b0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_InitSDM {
extern unsigned char BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
void* bhkCollisionFilter_ctor(void*);

void BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_InitSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter == 0)
    {
        BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = bhkCollisionFilter_ctor(BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_InitSDM

// @f4 0x141d7b8e0  bscore/bstsingleton.h:184
namespace ns_BSTSingletonSDM_InitSDM_bhkMultithreadedSystem {
// Looks up and caches the shared entry from the registry the first time it is needed.

struct Registry
{
	void* bhkMultithreadedSystem_ctor();
};

extern Registry BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer;
extern void* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;  // cached entry

void BSTSingletonSDM_InitSDM_bhkMultithreadedSystem()
{
	if (!BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem)
		BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem = BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer.bhkMultithreadedSystem_ctor();
}
}   // namespace ns_BSTSingletonSDM_InitSDM_bhkMultithreadedSystem

// @f4 0x141d7b980  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_bhkBipedOrientationController {
extern unsigned char BSTSingletonSDMOpStaticBuffer_cBuffer_bhkBipedOrientationController[];
extern void* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;
void* bhkBipedOrientationController_ctor(void*);

void BSTSingletonSDMBase_InitSDM_bhkBipedOrientationController()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController == 0)
    {
        BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = bhkBipedOrientationController_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_bhkBipedOrientationController);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_bhkBipedOrientationController

// @f4 0x141d7b9b0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_bhkCollisionFilter {
extern unsigned char BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer[];
extern void* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter;
void* bhkCollisionFilter_ctor(void*);

void BSTSingletonSDMBase_InitSDM_bhkCollisionFilter()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter == 0)
    {
        BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter = bhkCollisionFilter_ctor(BSTSingletonSDMOpStaticBuffer_bhkCollisionFilter_QBuffer_cBuffer);
    }
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_bhkCollisionFilter

// @f4 0x141d7b9e0  bscore/bstsingleton.h:101
namespace ns_BSTSingletonSDMBase_InitSDM_bhkMultithreadedSystem {
extern void* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
extern uint8_t BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer[];
void* bhkMultithreadedSystem_ctor(void* source);

// src: reasoned name (creates the cached global object on first use)
void BSTSingletonSDMBase_InitSDM_bhkMultithreadedSystem()
{
    if (!BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem)
        BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem = bhkMultithreadedSystem_ctor(BSTSingletonSDMOpStaticBuffer_bhkMultithreadedSystem_QBuffer_cBuffer);
}
}   // namespace ns_BSTSingletonSDMBase_InitSDM_bhkMultithreadedSystem

// @f4 0x141d7baa0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_bhkBipedOrientationController {
// Object held by the global pointer BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController; its first virtual slot releases it.
class bhkBipedOrientationController
{
public:
    virtual void Release(bool freeMemory);
};

extern bhkBipedOrientationController* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;

void BSTSingletonSDM_KillSDM_bhkBipedOrientationController(void)
{
    bhkBipedOrientationController* object = BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController;
    if (object != NULL) {
        object->Release(false);
        BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController = NULL;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_bhkBipedOrientationController

// @f4 0x141d7bad0  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_KillSDM {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class bhkCollisionFilter {
public:
    virtual ~bhkCollisionFilter();
};

extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer>
struct BhkCollisionFilterSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter_global) {
        BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter_global->~bhkCollisionFilter();
        BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_bhkCollisionFilter_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141d7bb00  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_bhkMultithreadedSystem {
extern void* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
void bhkMultithreadedSystem_dtor(void*);

void BSTSingletonSDM_KillSDM_bhkMultithreadedSystem()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem != 0)
    {
        bhkMultithreadedSystem_dtor(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem);
        BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem = 0;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_bhkMultithreadedSystem

// @f4 0x141d7bb30  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_hknpBSShapeCodec_BSTSingletonSDMOpStaticBuffer_KillSDM {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class hknpBSShapeCodec {
public:
    virtual ~hknpBSShapeCodec();
};

extern hknpBSShapeCodec* BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer>
struct HknpBSShapeCodecSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec) {
        BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec->~hknpBSShapeCodec();
        BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_hknpBSShapeCodec_BSTSingletonSDMOpStaticBuffer_KillSDM

// @f4 0x141d7bb60  bscore/bstsingleton.h:197
namespace ns_BSTSingletonSDM_KillSDM_hknpBackfaceCollisionModifier {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class hknpBackfaceCollisionModifier {
public:
    virtual ~hknpBackfaceCollisionModifier();
};

extern hknpBackfaceCollisionModifier* BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer>
struct HknpBackfaceCollisionModifierSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDM::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier) {
        BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier->~hknpBackfaceCollisionModifier();
        BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDM_KillSDM_hknpBackfaceCollisionModifier

// @f4 0x141d7bb90  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_bhkBipedOrientationController {
// bhkBipedOrientationController: the singleton object (destroyed through its virtual destructor).
class bhkBipedOrientationController {
public:
    virtual ~bhkBipedOrientationController();
};

extern bhkBipedOrientationController* BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkBipedOrientationController,BSTSingletonSDMOpStaticBuffer<bhkBipedOrientationController>>>
struct BhkBipedOrientationControllerSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkBipedOrientationControllerSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController_global) {
        BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController_global->~bhkBipedOrientationController();
        BSTSingletonSDMBase_pinstanceS_bhkBipedOrientationController_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_bhkBipedOrientationController

// @f4 0x141d7bbc0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_bhkCollisionFilter {
// bhkCollisionFilter: the singleton object (destroyed through its virtual destructor).
class bhkCollisionFilter {
public:
    virtual ~bhkCollisionFilter();
};

extern bhkCollisionFilter* BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter_global;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<bhkCollisionFilter,BSTSingletonSDMOpStaticBuffer<bhkCollisionFilter>>>
struct BhkCollisionFilterSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BhkCollisionFilterSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter_global) {
        BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter_global->~bhkCollisionFilter();
        BSTSingletonSDMBase_pinstanceS_bhkCollisionFilter_global = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_bhkCollisionFilter

// @f4 0x141d7bbf0  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_bhkMultithreadedSystem {
extern void* BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem;
void bhkMultithreadedSystem_dtor(void*);

void BSTSingletonSDMBase_KillSDM_bhkMultithreadedSystem()
{
    if (BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem != 0)
    {
        bhkMultithreadedSystem_dtor(BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem);
        BSTSingletonSDMBase_pinstanceS_bhkMultithreadedSystem = 0;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_bhkMultithreadedSystem

// @f4 0x141d7bc20  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_hknpBSShapeCodec {
// hknpBSShapeCodec: the singleton object (destroyed through its virtual destructor).
class hknpBSShapeCodec {
public:
    virtual ~hknpBSShapeCodec();
};

extern hknpBSShapeCodec* BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBSShapeCodec,BSTSingletonSDMOpStaticBuffer<hknpBSShapeCodec>>>
struct HknpBSShapeCodecSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBSShapeCodecSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec) {
        BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec->~hknpBSShapeCodec();
        BSTSingletonSDMBase_pinstanceS_hknpBSShapeCodec = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_hknpBSShapeCodec

// @f4 0x141d7bc50  bscore/bstsingleton.h:128
namespace ns_BSTSingletonSDMBase_KillSDM_hknpBackfaceCollisionModifier {
// hknpBackfaceCollisionModifier: the singleton object (destroyed through its virtual destructor).
class hknpBackfaceCollisionModifier {
public:
    virtual ~hknpBackfaceCollisionModifier();
};

extern hknpBackfaceCollisionModifier* BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<hknpBackfaceCollisionModifier,BSTSingletonSDMOpStaticBuffer<hknpBackfaceCollisionModifier>>>
struct HknpBackfaceCollisionModifierSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void HknpBackfaceCollisionModifierSDMBase::KillSDM()
{
    if (BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier) {
        BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier->~hknpBackfaceCollisionModifier();
        BSTSingletonSDMBase_pinstanceS_hknpBackfaceCollisionModifier = nullptr;
    }
}
}   // namespace ns_BSTSingletonSDMBase_KillSDM_hknpBackfaceCollisionModifier

// @f4 0x141d7bc80  bscore/BSTArray.inl:1478
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_MoveItems {
struct BhkIWorldStepListener;  // bhkIWorldStepListener

// BSTArray<bhkIWorldStepListener*, BSTArrayHeapAllocator>
struct BhkIWorldStepListenerPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void MoveItems(uint32_t destIndex, uint32_t srcIndex, uint32_t count);  // BSTArray::MoveItems  // src: modding community (Buffout 4 PDB)
};

// Moves count items from srcIndex to destIndex inside the block.
void BhkIWorldStepListenerPtrArray::MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
{
    BSTArrayBase::MoveItems(data, aiDestIndex, aiSrcIndex, aiCount, sizeof(BhkIWorldStepListener*));
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_MoveItems

// @f4 0x141d7bcb0  bscore/bstlocklessqueue.h:289
namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Next {
struct LockFreeQueue {
    void* items[0x1000];
    volatile long readHead;
    uint32_t pad00;
    uint64_t gap1_00;
    uint64_t gap1_01;
    uint64_t gap1_02;
    uint64_t gap1_03;
    uint64_t gap1_04;
    uint64_t gap1_05;
    uint64_t gap1_06;
    uint64_t gap1_07;
    uint64_t gap1_08;
    uint64_t gap1_09;
    uint64_t gap1_10;
    uint64_t gap1_11;
    uint64_t gap1_12;
    uint64_t gap1_13;
    uint64_t gap1_14;
    volatile long readTail;
    uint32_t pad01;
    uint64_t gap2_00;
    uint64_t gap2_01;
    uint64_t gap2_02;
    uint64_t gap2_03;
    uint64_t gap2_04;
    uint64_t gap2_05;
    uint64_t gap2_06;
    uint64_t gap2_07;
    uint64_t gap2_08;
    uint64_t gap2_09;
    uint64_t gap2_10;
    uint64_t gap2_11;
    uint64_t gap2_12;
    uint64_t gap2_13;
    uint64_t gap2_14;
    volatile long writeHead;

    void* BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Next();
};

// Pops the next item from a lock-free ring buffer and advances the read tail.
// src: reasoned name
void* LockFreeQueue::BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Next() {
    for (;;) {
        long head = readHead;
        if (head == writeHead) {
            return nullptr;
        }
        if (_InterlockedCompareExchange(&readHead, head + 1, head) == head) {
            void* item = items[head & 0xfff];
            items[head & 0xfff] = nullptr;
            long tail = readTail;
            if (!items[readTail & 0xfff]) {
                do {
                    if (readTail == readHead) {
                        break;
                    }
                    if (_InterlockedCompareExchange(&readTail, tail + 1, tail) != tail) {
                        break;
                    }
                    tail = readTail;
                } while (!items[readTail & 0xfff]);
            }
            return item;
        }
    }
}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_Next

// @f4 0x141d7bd70  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkCharProxyController

// @f4 0x141d7bd80  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_bhkCharRigidBodyController

// @f4 0x141d7bd90  bscore/BSTScatterTable.h:148
namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBSWorld {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_hknpBSWorld()
{
}
}   // namespace ns_BSTScatterTableKernel_NoOpFunctor_hknpBSWorld

// @f4 0x141d7bda0  bshavok/bhkWorld.cpp:254
namespace ns_bhkTaskSchedule_OnTaskFinish {
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* hSemaphore, long lReleaseCount, long* lpPreviousCount);

extern void* bhkTaskSchedule_TasksAvailSema;     // bhkTaskSchedule::TasksAvailSema

namespace {

class bhkTaskSchedule
{
public:
    struct TaskDesc
    {
        char pad00[0x14];
        uint16_t firstLink;     // 0x14
    };

    struct Node
    {
        char pad00[0xc];
        long pendingCount;              // 0x0c
        uint32_t readyCount;            // 0x10
        char pad14[0x18 - 0x14];
    };

    struct Link
    {
        uint16_t node;
        uint16_t next;
    };

    void OnTaskFinish(const TaskDesc& arTask);

    char pad00[8];
    Node* nodes;                // 0x08
    Link* links;                // 0x10
    char pad18[0x24 - 0x18];
    uint32_t workerCount;       // 0x24
};

// src: PC_PDB_2019 0x141d7bda0
void bhkTaskSchedule::OnTaskFinish(const TaskDesc& arTask)
{
    uint32_t released = 0;
    for (uint16_t link = arTask.firstLink; link != 0xffff; link = links[link].next)
    {
        Node& node = nodes[links[link].node];
        if (_InterlockedDecrement((long*)&node.pendingCount) == 0)
            released += node.readyCount;
    }
    if (workerCount != 0 && released != 0)
        ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, released, 0);
}

}
}   // namespace ns_bhkTaskSchedule_OnTaskFinish

// @f4 0x141d7be20  bshavok/bhkWorld.cpp:368
namespace ns_bhkTaskSchedule_Process {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObject(void* handle, unsigned long milliseconds);
extern "C" __declspec(dllimport) int __stdcall ReleaseSemaphore(void* semaphore, long releaseCount, long* previousCount);

extern __declspec(thread) uint32_t etMemContextS;
extern void* bhkTaskSchedule_TasksAvailSema;

struct hkTask
{
    virtual ~hkTask();
    virtual void Unk01();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void Run();
};

struct TaskDesc
{
    hkTask* pTask;
    volatile long remaining;
    volatile long dependencies;
    uint32_t TotalRuns;
    uint16_t ChildLink;
};

struct bhkTaskSchedule
{
    uint64_t MemoryRoot;
    TaskDesc* pTaskA;
    void* pLinksA;
    uint32_t count;
    volatile long pending;
    uint32_t TotalRuns;
    uint32_t ThreadCount;

    void bhkTaskSchedule_OnTaskFinish(TaskDesc* node);
    void bhkTaskSchedule_Process();
};

// Runs ready nodes until every node has finished or nothing is pending.
void bhkTaskSchedule::bhkTaskSchedule_Process()
{
    uint32_t done = 0;
    SavedContext saved = { etMemContextS };
    etMemContextS = 0x33;
    while (done < count)
    {
        if (pending == 0)
            break;
        WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0xFFFFFFFF);
        for (uint32_t i = done; i < count && pending != 0; ++i)
        {
            TaskDesc* node = &pTaskA[i];
            if (node->remaining > 0)
            {
                if (node->dependencies == 0)
                {
                    long left = _InterlockedDecrement(&node->remaining);
                    if (left >= 0)
                    {
                        _mm_mfence();
                        node->pTask->Run();
                        if (left == 0)
                        {
                            if (_InterlockedDecrement(&pending) != 0)
                            {
                                bhkTaskSchedule_OnTaskFinish(node);
                                if (i == done)
                                    ++done;
                            }
                            else
                            {
                                done = count;
                                if (ThreadCount)
                                    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, ThreadCount - 1, 0);
                            }
                        }
                        i = count;
                    }
                    else if (i == done)
                        ++done;
                }
            }
            else if (i == done)
                ++done;
        }
    }
    etMemContextS = saved.value;
}
}   // namespace ns_bhkTaskSchedule_Process

// @f4 0x141d7c210  bscore/BSTScatterTable.h:916
namespace ns_BSTScatterTableBase_Rehash_hknpBSWorld {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int MemoryManager_Instance_uiinitFence;
extern char MemoryManager_Instance_cbuffer;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_uint64(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_BSTScatterTableBase_Rehash_hknpBSWorld
{
    unsigned __int64 key;
    Entry_BSTScatterTableBase_Rehash_hknpBSWorld* next;
};

struct Table_BSTScatterTableBase_Rehash_hknpBSWorld
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_BSTScatterTableBase_Rehash_hknpBSWorld* entries;
};

void BSTScatterTableKernel_SetAt_hknpBSWorld(Table_BSTScatterTableBase_Rehash_hknpBSWorld* table, Entry_BSTScatterTableBase_Rehash_hknpBSWorld* entries, unsigned int hash, Entry_BSTScatterTableBase_Rehash_hknpBSWorld* source);

void BSTScatterTableBase_Rehash_hknpBSWorld(Table_BSTScatterTableBase_Rehash_hknpBSWorld* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_BSTScatterTableBase_Rehash_hknpBSWorld* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (MemoryManager_Instance_uiinitFence != 2)
        MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
    Entry_BSTScatterTableBase_Rehash_hknpBSWorld* entries = (Entry_BSTScatterTableBase_Rehash_hknpBSWorld*)MemoryManager_Allocate(&MemoryManager_Instance_cbuffer, (size_t)newCapacity * sizeof(Entry_BSTScatterTableBase_Rehash_hknpBSWorld), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_BSTScatterTableBase_Rehash_hknpBSWorld* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_uint64(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_hknpBSWorld(table, table->entries, hash, e);
            }
            ++e;
        }
        if (MemoryManager_Instance_uiinitFence != 2)
            MemoryManager_UpdateInitState(&MemoryManager_Instance_cbuffer, &MemoryManager_Instance_uiinitFence);
        MemoryManager_Deallocate(&MemoryManager_Instance_cbuffer, oldEntries, false);
    }
}
}   // namespace ns_BSTScatterTableBase_Rehash_hknpBSWorld

// @f4 0x141d7c320  bscore/BSTArray.inl:1040
namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Remove {
void BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Remove(void* storage, uint32_t aiIndex, uint32_t aiHowMany)
{
    struct ArrayStorage {
        BSTArrayHeapAllocator allocator;
        BSTArrayBase elements;
    };
    ArrayStorage* array = static_cast<ArrayStorage*>(storage);

    if (aiHowMany == array->elements.size) {
        if (array->allocator.data)
            array->elements.size = 0;
    } else {
        array->elements.MoveItems(array->allocator.data, aiIndex, aiIndex + aiHowMany,
                                  array->elements.size - aiIndex - aiHowMany, 8);
        array->elements.size -= aiHowMany;
    }
}
}   // namespace ns_BSTArray_bhkIWorldStepListener_BSTArrayHeapAllocator_Remove

// @f4 0x141d7c380  bscore/BSTScatterTable.h:370
namespace ns_BSTScatterTableKernel_SetAt_hknpBSWorld {
struct SetEntry
{
    uint64_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC_uint64(uint32_t* result, uint64_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_hknpBSWorld(SetTable* table, SetEntry* entries, uint32_t auiHashValue, const SetEntry* apEntry)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(auiHashValue) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC_uint64(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), apEntry, sizeof(*apEntry));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), apEntry, sizeof(*apEntry));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace ns_BSTScatterTableKernel_SetAt_hknpBSWorld

// @f4 0x141d7c520  bscore/BSTScatterTable.h:1120
namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld {
// Folds an eight-byte value into a CRC-32 hash, writing the result.
void BSCRC32_GenerateCRC_uint64(unsigned int* a_result, unsigned __int64 a_value, unsigned int a_seed);


// A scatter (open hash) table keyed by an eight-byte value, its entries at +0x20.
struct ScatterTable
{
	unsigned int m_unk00;                  // 00
	unsigned int m_capacity;               // 04
	unsigned int m_free;                   // 08
	unsigned int m_good;                   // 0C
	ScatterEntry* m_sentinel;    // 10
	void* m_unk18;                         // 18
	ScatterEntry* m_entries;     // 20

	// Places the key in the entries: 0 when the table is full (the table is grown and the call repeated), 1 when
	// inserted, otherwise already present. The value and the flag are not read by this table kind.
	int BSTScatterTableKernel_SetAtIfNotPresent_hknpBSWorld(ScatterEntry* a_entries, unsigned int a_hash, const unsigned __int64& a_key,
		void* a_value, bool* a_inserted);
	void BSTScatterTableBase_Rehash_hknpBSWorld();  // grows the table

	bool BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld(const unsigned __int64& a_key, void* a_value);
};

// The key's CRC-32 hash.
inline unsigned int HashKey(const unsigned __int64& a_key)
{
	unsigned int hash;
	BSCRC32_GenerateCRC_uint64(&hash, a_key, 0);
	return hash;
}

// Inserts the key with its value, growing the table while it is full; true when the key was new.
bool ScatterTable::BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld(const unsigned __int64& aKey, void* aValue)
{
	unsigned int hash = HashKey(aKey);
	bool functor;
	int result;
	while ((result = BSTScatterTableKernel_SetAtIfNotPresent_hknpBSWorld(m_entries, hash, aKey, aValue, &functor)) == 0)
		BSTScatterTableBase_Rehash_hknpBSWorld();
	return result == 1;
}
}   // namespace ns_BSTScatterTableBase_SetAtIfNotPresentImpl_hknpBSWorld

// @f4 0x141d7c620  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_DeferredPhysicsWorld {
class Owner {
public:
    ~Owner();
    uint8_t body[0xa8];
};

struct OwnerArray_BSTArray_SetSize_DeferredPhysicsWorld {
    BSTArrayHeapAllocator allocator;    // +0x00 data, +0x08 capacity
    BSTArrayBase count;                 // +0x10
};

bool BSTArrayHeapAllocator_Allocate(OwnerArray_BSTArray_SetSize_DeferredPhysicsWorld* array, uint32_t newSize, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(OwnerArray_BSTArray_SetSize_DeferredPhysicsWorld* array, uint32_t newSize, uint32_t oldSize, uint32_t front, uint32_t shift, uint32_t itemSize);
void BSTArray_ConstructDefaultItems_DeferredPhysicsWorld(OwnerArray_BSTArray_SetSize_DeferredPhysicsWorld* array, uint32_t first, uint32_t count);
void BSTArray_DestructItems_DeferredPhysicsWorld(OwnerArray_BSTArray_SetSize_DeferredPhysicsWorld* array, uint32_t first, uint32_t count);

bool BSTArray_SetSize_DeferredPhysicsWorld(OwnerArray_BSTArray_SetSize_DeferredPhysicsWorld* array, uint32_t aiNewSize)
{
    bool ok = true;
    if (aiNewSize == 0) {
        Owner* e = static_cast<Owner*>(array->allocator.data);
        if (e) {
            uint32_t count = array->count.size;
            if (count) {
                size_t n = count;
                do {
                    e->~Owner();
                    ++e;
                    --n;
                } while (n);
            }
            array->count.size = 0;
        }
    } else {
        uint32_t size = array->count.size;
        if (aiNewSize == size) {
            ok = true;
        } else {
            uint32_t capacity = array->allocator.capacity;
            if (aiNewSize > capacity) {
                if (capacity == 0)
                    ok = BSTArrayHeapAllocator_Allocate(array, aiNewSize, 0xa8);
                else
                    ok = BSTArrayHeapAllocator_Reallocate(array, aiNewSize, size, 0, 0, 0xa8);
                if (ok)
                    BSTArray_ConstructDefaultItems_DeferredPhysicsWorld(array, array->count.size, aiNewSize - array->count.size);
            } else if (aiNewSize < size) {
                BSTArray_DestructItems_DeferredPhysicsWorld(array, aiNewSize, size - aiNewSize);
            } else {
                BSTArray_ConstructDefaultItems_DeferredPhysicsWorld(array, array->count.size, aiNewSize - array->count.size);
            }
        }
    }
    if (ok)
        array->count.size = aiNewSize;
    return ok;
}
}   // namespace ns_BSTArray_SetSize_DeferredPhysicsWorld

// @f4 0x141d7c710  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_bhkNPCollisionObject {
struct Array {
    void* data; unsigned int capacity; char pad[4]; unsigned int size;
    bool BSTArrayHeapAllocator_Allocate(unsigned int count, unsigned int itemSize);
    bool BSTArrayHeapAllocator_Reallocate(unsigned int count, unsigned int oldSize, unsigned int a, unsigned int b, unsigned int itemSize);
    void BSTArray_ConstructDefaultItems_bhkNPCollisionObject(unsigned int start, unsigned int count);
    void BSTArray_DestructItems_NiPointer_bhkNPCollisionObject(unsigned int start, unsigned int count);
    bool BSTArray_SetSize_bhkNPCollisionObject(unsigned int newSize);
};
bool Array::BSTArray_SetSize_bhkNPCollisionObject(unsigned int aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (data) {
            BSTArray_DestructItems_NiPointer_bhkNPCollisionObject(aiNewSize, size);
            size = aiNewSize;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > capacity) {
        if (capacity == 0) ok = BSTArrayHeapAllocator_Allocate(aiNewSize, 0x18);
        else ok = BSTArrayHeapAllocator_Reallocate(aiNewSize, size, 0, 0, 0x18);
        if (!ok) goto done;
        BSTArray_ConstructDefaultItems_bhkNPCollisionObject(size, aiNewSize - size);
    } else if (aiNewSize < size) {
        BSTArray_DestructItems_NiPointer_bhkNPCollisionObject(aiNewSize, size - aiNewSize);
    } else {
        BSTArray_ConstructDefaultItems_bhkNPCollisionObject(size, aiNewSize - size);
    }
    size = aiNewSize;
done:
    return ok;
}
}   // namespace ns_BSTArray_SetSize_bhkNPCollisionObject

// @f4 0x141d7c7d0  bscore/BSTArray.inl:380
namespace ns_BSTArray_SetSize_hkRefPtr {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void operator_delete_array(void* ptr);
}

extern "C" void BSTArray_DestructItems_hkRefPtr(void* arr, uint32_t startIndex, uint32_t count);

class HeapAlloc : public BSTArrayHeapAllocator {
public:
    void* GetData() { return data; }
    uint32_t GetCapacity() const { return capacity; }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Allocate(this, count, itemSize);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTArrayHeapAllocator_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize);
    }
};


struct hkReferencedObject {
    virtual void v0();
    virtual void v1();
    virtual void getClassType();
    virtual void removeReferenceLockUnchecked();
    union {
        struct {
            uint16_t memSizeAndFlags;
            uint16_t refCount;
        };
        long m_memSizeAndRefCount;
    };
    void removeReference() {
        if (refCount != 0) {
            long cur, next;
            do {
                cur = m_memSizeAndRefCount;
                next = (cur & ~0xffff) | ((cur - 1) & 0xffff);
            } while (_InterlockedCompareExchange(&m_memSizeAndRefCount, next, cur) != cur);
            if ((next & 0xffff) == 0) {
                removeReferenceLockUnchecked();
            }
        }
    }
};

struct Elem {
    hkReferencedObject* ptr;
    Elem() : ptr(0) {}
    ~Elem() {
        if (ptr) {
            ptr->removeReference();
        }
        ptr = 0;
    }
};

class BSTArraySetSize : public HeapAlloc, public BSTArrayBase {
public:

    void ConstructDefaultItemsInline(uint32_t startIndex, uint32_t count) {
        Elem* p = static_cast<Elem*>(GetData()) + startIndex;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem();
            ++p;
        }
    }
    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x141d7c7d0
bool BSTArraySetSize::SetSize(uint32_t aiNewSize) {
    bool ok = true;
    if (aiNewSize == 0) {
        if (GetData()) {
            Elem* p = static_cast<Elem*>(GetData());
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem();
                ++p;
            }
            size = 0;
        }
    } else if (aiNewSize == size) {
        ok = true;
    } else if (aiNewSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(aiNewSize, sizeof(Elem));
        } else {
            ok = Reallocate(aiNewSize, size, 0, 0, sizeof(Elem));
        }
        if (ok) {
            ConstructDefaultItemsInline(size, aiNewSize - size);
        }
    } else if (aiNewSize < size) {
        BSTArray_DestructItems_hkRefPtr(this, aiNewSize, size - aiNewSize);
    } else {
        ConstructDefaultItemsInline(size, aiNewSize - size);
    }
    if (ok) {
        size = aiNewSize;
    }
    return ok;
}
}   // namespace ns_BSTArray_SetSize_hkRefPtr

// @f4 0x141d7c960  bshavok/bhkWorld.cpp:355
namespace ns_bhkTaskSchedule_SetupThreads {
struct bhkTaskSchedule
{
    uint8_t unknown000[0x24];
    uint32_t ThreadCount;
    uint32_t InitialRunnable;
    void SetupThreads(uint32_t value);
};

extern HANDLE bhkTaskSchedule_TasksAvailSema;

void bhkTaskSchedule::SetupThreads(uint32_t aThreadCount)
{
    ThreadCount = aThreadCount;
    if (aThreadCount == 0)
        return;
    while (WaitForSingleObject(bhkTaskSchedule_TasksAvailSema, 0) != 0x102)
        ;
    ReleaseSemaphore(bhkTaskSchedule_TasksAvailSema, InitialRunnable, NULL);
}
}   // namespace ns_bhkTaskSchedule_SetupThreads

// @f4 0x141d7c9c0  bscore/bstlocklessqueue.h:254
namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_TryAdd {
// src: PC_PDB_2019 0x141d7c9c0
namespace hkBlockStreamBase { struct Block { char data[0x1000]; }; }

namespace BSTLocklessQueue {

template <class T, unsigned int N, unsigned int F> class PtrMultiProdCons
{
public:
    T* m_apData[N];                    // +0x0000
    char pad8000[0x80];
    volatile long m_uiHead;            // +0x8000 + 0x80
    char pad04[0x7c];
    volatile long m_uiCommit;          // +0x8100
    char pad84[0x7c];
    volatile long m_uiTail;            // +0x8180
    char pad184[0x7c];
    bool TryAdd(T* apElement);
};

template <>
bool PtrMultiProdCons<hkBlockStreamBase::Block, 4096, 0>::TryAdd(hkBlockStreamBase::Block* apElement)
{
    unsigned int uiTail = m_uiTail;
    unsigned int uiNext = uiTail + 1;
    while (((m_uiHead ^ uiNext) & 0xfff) != 0)
    {
        if ((unsigned int)_InterlockedCompareExchange(&m_uiTail, uiNext, uiTail) == uiTail)
        {
            m_apData[uiTail & 0xfff] = apElement;
            unsigned int uiCommit = m_uiCommit;
            while (m_apData[uiCommit & 0xfff])
            {
                if (m_uiCommit == m_uiTail)
                    break;
                if ((unsigned int)_InterlockedCompareExchange(&m_uiCommit, uiCommit + 1, uiCommit) != uiCommit)
                    break;
                uiCommit = m_uiCommit;
            }
            return true;
        }
        uiTail = m_uiTail;
        uiNext = uiTail + 1;
    }
    return false;
}

}
}   // namespace ns_BSTLocklessQueue_PtrMultiProdCons_hkBlockStreamBase_Block_4096_0_TryAdd

// @f4 0x141d7ca70  bshavok/bhkMultithreadedSystem.h:56
namespace ns_bhkMultithreadedSystem_WaitJobsComplete {
extern "C" __declspec(dllimport) unsigned long __stdcall WaitForSingleObjectEx(void* handle, unsigned long milliseconds, int alertable);

struct bhkMultithreadedSystem {
    char unk00[0x38];
    void* JobsComplete;  // 38
    unsigned long WaitJobsComplete() const;
};

// src: Windows import (WaitForSingleObjectEx); waits forever on the handle, not alertable. Name unknown.
unsigned long bhkMultithreadedSystem::WaitJobsComplete() const
{
    return WaitForSingleObjectEx(JobsComplete, 0xffffffff, 0);
}
}   // namespace ns_bhkMultithreadedSystem_WaitJobsComplete

// @f4 0x141d7ca90  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_clearAndDeallocate {
struct ObjectInteraction { unsigned int values[12]; };
struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    ObjectInteraction* data;
    int count;
    int capacity;
    void hkArrayBase_hknpCharacterProxy_ObjectInteraction_clearAndDeallocate(hkMemoryAllocator& allocator);
};

// src: New Vegas Havok array release reference.
void Array::hkArrayBase_hknpCharacterProxy_ObjectInteraction_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(ObjectInteraction));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hknpCharacterProxy_ObjectInteraction_clearAndDeallocate

// @f4 0x141d7cae0  Havok/common/base/container/array/hkarray.inl:169
namespace ns_hkArrayBase_hclFullClothJob_clearAndDeallocate {
struct hclFullClothJob { __m128 normal, velocity; float friction, upFriction, downFriction, dynamic; int priority; };

struct hkMemoryAllocator
{
    virtual void slot0();
    virtual void blockAlloc();
    virtual void blockFree();
    virtual void bufAlloc();
    virtual void ReturnMemory(void*, int);
};
struct Array
{
    hclFullClothJob* data;
    int count;
    int capacity;
    void hkArrayBase_hclFullClothJob_clearAndDeallocate(hkMemoryAllocator& allocator);
};
// src: New Vegas Havok array clear and deallocate reference.
void Array::hkArrayBase_hclFullClothJob_clearAndDeallocate(hkMemoryAllocator& alloc)
{
    count = 0;
    if ((capacity & 0x80000000) == 0)
        alloc.ReturnMemory(data, (capacity & 0x3fffffff) * sizeof(hclFullClothJob));
    data = 0;
    capacity = 0x80000000;
}
}   // namespace ns_hkArrayBase_hclFullClothJob_clearAndDeallocate

// @f4 0x141d7cb40  Havok/common/base/types/hkSignalSlots.hxx:124
namespace ns_hkSignal1_hknpBodyQualityId_fire {
struct Arg { uint8_t v; };

struct SignalSlot {
    union {
        uintptr_t next;
        uint8_t flags;
    };

    virtual ~SignalSlot() {}
    virtual void pad1() = 0;
    virtual void Call(Arg arg) = 0;
};

struct Signal {
    uintptr_t slots;

    void Fire(Arg arg);
};

// Fires a Havok signal, invoking active slots and unlinking/deleting marked ones.
// src: PC_PDB_2019 0x141d7cb40
void Signal::Fire(Arg p0) {
    slots &= ~2ull;
    slots |= 1ull;
    uintptr_t* prev = &slots;
    SignalSlot* cur = reinterpret_cast<SignalSlot*>(slots & ~3ull);
    while (cur) {
        SignalSlot* next = reinterpret_cast<SignalSlot*>(cur->next & ~3ull);
        if (cur->flags & 3) {
            delete cur;
            *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
        } else {
            cur->Call(p0);
            if (cur->flags & 3) {
                delete cur;
                *prev = (static_cast<uint32_t>(*prev) & 3u) | reinterpret_cast<uintptr_t>(next);
            } else {
                prev = &cur->next;
            }
        }
        cur = next;
    }
    slots &= ~3ull;
}
}   // namespace ns_hkSignal1_hknpBodyQualityId_fire

// @f4 0x141d7cc00  Havok/common/base/container/array/hkarray.inl:76
extern "C" void hkArrayUtil_reserve(int32_t* res, void* alloc, void* arr, int numElem, int elemSize);

struct hkArray16 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

int32_t* hkArrayBase_hclFullClothJob_reserve(hkArray16* self, int32_t* res, void* alloc, int numElem) {
    int cap = self->m_capacityAndFlags & 0x3fffffff;
    if (cap < numElem) {
        int cap2 = cap + cap;
        hkArrayUtil_reserve(res, alloc, self, (numElem < cap2) ? cap2 : numElem, 0x40);
        return res;
    }
    *res = 0;
    return res;
}

// @f4 0x141d7d160  Havok/common/base/types/hkSignalSlots.hxx:40
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_call {
struct Callback {
    void* unk00;   // 00
    void* unk08;   // 08
    void* unk10;   // 10
    void* (*function)(void* a, void* b);  // 18
};

// src: reasoned; calls the stored function with the two arguments. Name unknown.
void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_call(const Callback* callback, void* p0, void* p1)
{
    return callback->function(p0, p1);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_call

// @f4 0x141d7d170  Havok/common/base/types/hkSignalSlots.hxx:40
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_call {
struct Callback {
    void* unk00;   // 00
    void* unk08;   // 08
    void* unk10;   // 10
    void* (*function)(void* a, void* b);  // 18
};

// src: reasoned; calls the stored function with the two arguments (a second callback type). Name unknown.
void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_call(const Callback* callback, void* p0, void* p1)
{
    return callback->function(p0, p1);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpConstraintManager_call

// @f4 0x141d7d180  Havok/common/base/types/hkSignalSlots.hxx:40
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call {
// Reasoned: a stored callback (function pointer at 0x18).
struct hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call_Callback
{
    uint8_t unk00[0x18];
    void* (*function)(void* a, void* b); // 0x18

    void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call(void* a, void* b) const;
};

void* hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call_Callback::hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call(void* p0, void* p1) const
{
    return function(p0, p1);
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_call

// @f4 0x141d7d190  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_bhkTrapListener {
// call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.




// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t m_value;
};

class __single_inheritance bhkTrapListener;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<bhkTrapListener, void (bhkTrapListener::*)(hknpWorld*, hknpBodyId)>::call(hknpWorld* p0, hknpBodyId p1);
}   // namespace ns_hkSignal2_MemberSlot_call_bhkTrapListener

// @f4 0x141d7d1b0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpSolverData_hknpBSWorld {
struct Object
{
    void hkSignal2_MemberSlot_call_hknpSolverData_hknpBSWorld();

    uint8_t unk00[0x10];
    void* context; // 0x10
    void (*callback)(void* context); // 0x18
};

// Calls the callback with the context.
void Object::hkSignal2_MemberSlot_call_hknpSolverData_hknpBSWorld()
{
    callback(context);
}
}   // namespace ns_hkSignal2_MemberSlot_call_hknpSolverData_hknpBSWorld

// @f4 0x141d7d1c0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal3_MemberSlot_call_hknpConstraintCinfo {
class hknpWorld;
class hknpConstraintCinfo;


typedef hkHandle<uint32_t, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

// The Bethesda physics world that listens to constraint signals.
class hknpBSWorld
{
public:
    uint8_t data[8];
};

// A signal slot that calls a member function on an object (hkSignal3::MemberSlot).
struct ConstraintMemberSlot
{
    typedef void (hknpBSWorld::*Method)(hknpWorld*, const hknpConstraintCinfo*, hknpConstraintId);

    void* vtable;
    void* next;           // 0x08
    hknpBSWorld* object;  // 0x10
    Method method;        // 0x18

    void hkSignal3_MemberSlot_call_hknpConstraintCinfo(hknpWorld* world, const hknpConstraintCinfo* cinfo, hknpConstraintId id);
};

// Forwards the signal to the bound member function.
void ConstraintMemberSlot::hkSignal3_MemberSlot_call_hknpConstraintCinfo(hknpWorld* p0, const hknpConstraintCinfo* p1, hknpConstraintId p2)
{
    (object->*method)(p0, p1, p2);
}
}   // namespace ns_hkSignal3_MemberSlot_call_hknpConstraintCinfo

// @f4 0x141d7d1e0  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hkHandle_hknpBSWorld {
// call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.




// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI


typedef hkHandle<unsigned int, 0x7FFFFFFF, hknpConstraintIdDiscriminant> hknpConstraintId;

class __single_inheritance hknpBSWorld;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpConstraintId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld*, hknpConstraintId)>::call(hknpWorld* p0, hknpConstraintId p1);
}   // namespace ns_hkSignal2_MemberSlot_call_hkHandle_hknpBSWorld

// @f4 0x141d7d200  Havok/common/base/types/hkSignalSlots.hxx:58
namespace ns_hkSignal2_MemberSlot_call_hknpBodyId_hknpBSWorld {
// call: a Havok signal's member slot passes the fired arguments on to its subscriber: it calls the subscribed
// method on the subscribed object (the slot's call, vtable slot 2, named by its placeholder here).
// Written after the Havok 2014.1.0 SDK headers (hkSignalSlots.h and .hxx, hkPtrAndInt.h); private stand-ins of
// those classes until include/ has them. The signal, slot, subscriber and argument types are named by the RTTI of
// this slot's vtable.




// src: Havok 2014.1.0 SDK, Common/Base/Types/hkSignalSlots.hxx (the two-argument signal)
template <typename P0, typename P1>
struct hkSignal2 : hkSignal
{
    struct Slot : hkSlot
    {
        virtual ~Slot() {}
    };

    template <typename TYPE, typename METHOD>
    struct MemberSlot : Slot
    {
        // call: calls the subscribed method on the subscribed object.
        void call(P0 p0, P1 p1) { (reinterpret_cast<TYPE*>(Slot::m_object)->*m_method)(p0, p1); }

        METHOD m_method;
    };
};

// src: RTTI (type names, from the slot vtable of this signal)
class hknpWorld;  // src: RTTI

// src: RTTI (type name); a private stand-in, its contents are not used here
struct hknpBodyId
{
    uint32_t m_value;
};

class __single_inheritance hknpBSWorld;  // src: RTTI

template void hkSignal2<hknpWorld*, hknpBodyId>::MemberSlot<hknpBSWorld, void (hknpBSWorld::*)(hknpWorld*, hknpBodyId)>::call(hknpWorld* p0, hknpBodyId p1);
}   // namespace ns_hkSignal2_MemberSlot_call_hknpBodyId_hknpBSWorld

// @f4 0x141d7d270  Havok/common/base/thread/task/hkTaskGraph.inl:48
namespace ns_hkTaskGraph_clear {





// src: Havok (hkArrayUtil)
namespace hkArrayUtil
{
    template <class T>
    __forceinline void destruct(T* t, int numElements)   // HK_FORCE_INLINE in Havok
    {
        for (int i = numElements - 1; i >= 0; --i)
            t[i].~T();
    }
}


// src: PC_PDB_2019 (hkTaskGraph)
class hkTaskGraph
{
public:
    // src: Havok (hkTaskGraph::TaskInfo)
    struct TaskInfo
    {
        hkRefPtr<hkTask> m_task;   // 00
        void* m_userData;          // 08
    };

    // src: Havok (hkTaskGraph::Dependency)
    struct Dependency
    {
        unsigned short m_parentId;
        unsigned short m_childId;
    };

    void clear();

    hkArray<TaskInfo, hkContainerHeapAllocator> m_tasks;                // 00
    hkArray<Dependency, hkContainerHeapAllocator> m_dependencies;       // 10
};

// src: PC_PDB_2019 0x141d7d270
void hkTaskGraph::clear()
{
    m_tasks.clear();
    m_dependencies.clear();
}
}   // namespace ns_hkTaskGraph_clear

// @f4 0x141d7d310  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_clearAndDeallocate_ObjectInteraction {
extern "C" extern const void* hkContainerHeapAllocator_s_alloc[];

struct hkArray48 {
    void* m_data;
    int32_t m_size;
    int32_t m_capacityAndFlags;
};

void hkArray_clearAndDeallocate_ObjectInteraction(hkArray48* self) {
    self->m_size = 0;
    if (self->m_capacityAndFlags >= 0) {
        hkMemoryAllocator* alloc = (hkMemoryAllocator*)hkContainerHeapAllocator_s_alloc;
        alloc->bufFree(self->m_data, (self->m_capacityAndFlags & 0x3fffffff) * 48);
    }
    self->m_data = 0;
    self->m_capacityAndFlags = 0x80000000;
}
}   // namespace ns_hkArray_clearAndDeallocate_ObjectInteraction

// @f4 0x141d7d370  Havok/common/base/container/array/hkarray.h:343
namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_clearAndDeallocate {
struct PhysicsArrayStorage {
    void* data;
    int32_t size;
    int32_t capacityAndFlags;
};
typedef void (*ReleasePhysicsBlock)(void*, void*, uint32_t);
extern ReleasePhysicsBlock* hkContainerHeapAllocator_s_alloc;

// src: REASONED; Frees owned physics array storage and resets the header.
void hkArray_hclFullClothJob_hkContainerHeapAllocator_clearAndDeallocate(PhysicsArrayStorage* array) {
    const int32_t capacityAndFlags = array->capacityAndFlags;
    array->size = 0;
    if (capacityAndFlags >= 0) {
        hkContainerHeapAllocator_s_alloc[4](&hkContainerHeapAllocator_s_alloc, array->data, (capacityAndFlags & 0x3fffffffu) * 64);
    }
    array->data = nullptr;
    array->capacityAndFlags = INT32_MIN;
}
}   // namespace ns_hkArray_hclFullClothJob_hkContainerHeapAllocator_clearAndDeallocate

// @f4 0x141d7d7f0  bshavok/bhkMemory.h:315
namespace ns_bhkBlockStreamAllocator_2048_getBytesUsed {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
};
int bhkBlockStreamAllocator_2048_getBytesUsed(const UnknownRecord* record)
{
    return record->unk2c;
}
}   // namespace ns_bhkBlockStreamAllocator_2048_getBytesUsed

// @f4 0x141d7d850  Havok/common/base/container/array/hkarray.inl:47
namespace ns_hkArrayBase_hclFullClothJob_getCapacity {
struct Object {
    uint8_t pad0[0xc];
    uint32_t field;
};

uint32_t hkArrayBase_hclFullClothJob_getCapacity(Object* obj)
{
    return obj->field & 0x3fffffff;
}
}   // namespace ns_hkArrayBase_hclFullClothJob_getCapacity

// @f4 0x141d7d860  Havok/cloth/cloth/cloth/hclClothData.inl:87
namespace ns_hclClothData_getClothState {
class hclClothState;
// Reasoned: pointer i of the array at 0x58.
struct hclClothData
{
    void* hclClothData_getClothState(int32_t index) const;

    uint8_t unk00[0x58];
    void**  m_clothStateDatas_m_data; // 0x58
};

void* hclClothData::hclClothData_getClothState(int32_t index) const
{
    return m_clothStateDatas_m_data[index];
}
}   // namespace ns_hclClothData_getClothState

// @f4 0x141d7d870  Havok/cloth/cloth/cloth/hclClothInstance.inl:10
struct hclClothInstance
{
    int unk00;
    int unk04;
    int m_memSizeAndRefCount;
    int unk0c;
    int unk10;
    int unk14;
    int m_currentState;
    int getCurrentState() const;
};
int hclClothInstance::getCurrentState() const
{
    return m_currentState;
}

// @f4 0x141d7d880  bshavok/bhkMemory.h:318
namespace ns_bhkBlockStreamAllocator_2048_getMaxBytesUsed {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
};
int bhkBlockStreamAllocator_2048_getMaxBytesUsed(const UnknownRecord* record)
{
    return record->unk30;
}
}   // namespace ns_bhkBlockStreamAllocator_2048_getMaxBytesUsed

// @f4 0x141d7d890  bshavok/bhkMemory.h:406
namespace ns_bhkBlockStreamAllocator_2048_getMemoryStatistics {
namespace hkMemoryAllocator
{
struct MemoryStatistics
{
    long long m_allocated;
    long long m_inUse;
    long long m_peakInUse;
    long long m_available;
    long long m_totalAvailable;
    long long m_largestBlock;
};
}

class hkBlockStreamAllocator
{
public:
    virtual ~hkBlockStreamAllocator();
    virtual void vf08();
    virtual void getClassType();
    virtual void deleteThisReferencedObject();
    virtual void blockAllocBatch();
    virtual void blockFreeBatch();
    virtual void getBytesUsed();
    virtual void getMaxBytesUsed();
    virtual int getBlockCount() const;
};

template <int BLOCK_SIZE>
class bhkBlockStreamAllocator : public hkBlockStreamAllocator
{
public:
    void getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const;

private:
    uint8_t pad10[0x24];
    volatile int iAllocatedBytes;
    volatile int iMaxAllocatedBytes;
    volatile int iNonRootsOnQueue;
};

template <int BLOCK_SIZE>
void bhkBlockStreamAllocator<BLOCK_SIZE>::getMemoryStatistics(hkMemoryAllocator::MemoryStatistics& statsOut) const
{
    statsOut.m_allocated = getBlockCount();
    statsOut.m_inUse = iAllocatedBytes;
    statsOut.m_peakInUse = iMaxAllocatedBytes;
    statsOut.m_available = getBlockCount() - iAllocatedBytes;
    statsOut.m_totalAvailable = getBlockCount();
    statsOut.m_largestBlock = 0x1000;
}

// src: PC_PDB_2019 0x141d7d890
void bhkBlockStreamAllocator_2048_getMemoryStatistics(bhkBlockStreamAllocator<2048>* obj, hkMemoryAllocator::MemoryStatistics& statsOut)
{
    obj->getMemoryStatistics(statsOut);
}
}   // namespace ns_bhkBlockStreamAllocator_2048_getMemoryStatistics

// @f4 0x141d7d900  Havok/common/base/container/pointermultimap/hkMultiMap.h:248
namespace ns_hkMultiMap_getNext_uint {
class Dummy;


template <class KEY, class VAL, class OPS, class ALLOCATOR>
class hkMultiMap
{
public:
    Dummy* getNext(Dummy* iterator, KEY key) const;

private:
    struct MapElement
    {
        KEY key;
        VAL value;
    };

    MapElement* m_elem;
    int m_numElems;
    int m_hashMod;
};

// src: PC_PDB_2019 0x141d7d900
template <>
Dummy* hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::getNext(
    Dummy* it, unsigned int key) const
{
    int index = static_cast<int>(reinterpret_cast<intptr_t>(it)) + 1;
    for (;;) {
        for (; index <= m_hashMod; ++index) {
            const unsigned int entryKey = m_elem[index].key;
            if (entryKey == static_cast<unsigned int>(-1)) {
                return reinterpret_cast<Dummy*>(static_cast<intptr_t>(m_hashMod + 1));
            }
            if (entryKey == key) {
                return reinterpret_cast<Dummy*>(static_cast<intptr_t>(index));
            }
        }
        index = 0;
    }
}
}   // namespace ns_hkMultiMap_getNext_uint

// @f4 0x141d7da20  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:184
namespace ns_hkMultiMap_insert_uint {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(int newcap);

public:
    // Adds key/val (duplicate keys are kept).
    // src: PC_PDB_2019 0x141d7da20
    void insert(KEY key, VAL val)
    {
        {
            int numElems = m_numElems & static_cast<int>(NUM_ELEMS_MASK);
            if ((numElems + numElems) > m_hashMod)
            {
                resizeTable(m_hashMod + m_hashMod + 2);
            }
        }

        hkUint32 i;
        for (i = OPS::hash(key, m_hashMod); OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
        }

        m_numElems += 1;
        m_elem[i].key = key;
        m_elem[i].val = val;
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};


template void hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::insert(unsigned int key, unsigned int val);
}   // namespace ns_hkMultiMap_insert_uint

// @f4 0x141d7daf0  Havok/common/base/types/hkSignalSlots.hxx:41
namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_matchMethod {
int hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_matchMethod(void* a, void* methodData, int methodLength)
{
    if (methodLength == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)methodData == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpBodyManager_matchMethod

// @f4 0x141d7db10  Havok/common/base/types/hkSignalSlots.hxx:41
int hkSignal2_GlobalSlot_matchMethod(void* a, void* b, int c)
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

// @f4 0x141d7db30  Havok/common/base/types/hkSignalSlots.hxx:41
int hkSignal2_GlobalSlot_void_cdecl_hknpWorld_hknpMotionManager_matchMethod(void* a, void* b, int c)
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

// @f4 0x141d7db50  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_bhkTrapListener(void* a, void* b, int c)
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

// @f4 0x141d7db70  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal2_MemberSlot_matchMethod_hknpSolverData_hknpBSWorld {
int hkSignal2_MemberSlot_matchMethod_hknpSolverData_hknpBSWorld(void* a, void* methodData, int methodLength)
{
    if (methodLength == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)methodData == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hknpSolverData_hknpBSWorld

// @f4 0x141d7db90  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal3_MemberSlot_matchMethod_hknpConstraintCinfo {
int hkSignal3_MemberSlot_matchMethod_hknpConstraintCinfo(void* a, void* methodData, int methodLength)
{
    if (methodLength == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)methodData == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal3_MemberSlot_matchMethod_hknpConstraintCinfo

// @f4 0x141d7dbb0  Havok/common/base/types/hkSignalSlots.hxx:61
namespace ns_hkSignal2_MemberSlot_matchMethod_hkHandle_hknpBSWorld {
int hkSignal2_MemberSlot_matchMethod_hkHandle_hknpBSWorld(void* a, void* methodData, int methodLength)
{
    if (methodLength == 8)
    {
        void* value = *(void**)((uint8_t*)a + 0x18);
        if (*(void**)methodData == value)
        {
            return 1;
        }
    }
    return 0;
}
}   // namespace ns_hkSignal2_MemberSlot_matchMethod_hkHandle_hknpBSWorld

// @f4 0x141d7dbd0  Havok/common/base/types/hkSignalSlots.hxx:61
int hkSignal2_MemberSlot_matchMethod_hknpBodyId_hknpBSWorld(void* a, void* b, int c)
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

// @f4 0x141d7dbf0  bshavok/bhkWorld.h:872
namespace ns_bhkTrapListener_onBodyAddedSignal {
// An interface with a function in its fifth virtual slot.
struct bhkTrapListener
{
	virtual void Update();
	virtual void contactPointAddedCallback();
	virtual void contactPointRemovedCallback();
	virtual void onBodyRemovedSignalImpl();
	virtual void onBodyAddedSignalImpl();  // 20
};

// A handle passed by value whose destructor does nothing in this build; the callee owns its copy.
struct Handle
{
	void* m_object;  // 00

	~Handle() {}
};

// Calls the object's fifth virtual function; the handle argument is unused.
void bhkTrapListener_onBodyAddedSignal(bhkTrapListener* a_object, Handle apWorld)
{
	a_object->onBodyAddedSignalImpl();
}
}   // namespace ns_bhkTrapListener_onBodyAddedSignal

// @f4 0x141d7dc00  bshavok/bhkWorld.h:871
namespace ns_bhkTrapListener_onBodyRemovedSignal {
// An interface with a function in its fifth virtual slot.
struct bhkTrapListener
{
	virtual void Update();
	virtual void contactPointAddedCallback();
	virtual void contactPointRemovedCallback();
	virtual void onBodyRemovedSignalImpl();
	virtual void onBodyAddedSignalImpl();  // 20
};

// A handle passed by value whose destructor does nothing in this build; the callee owns its copy.
struct Handle
{
	void* m_object;  // 00

	~Handle() {}
};

// Calls the object's fourth virtual function; the handle argument is unused.
void bhkTrapListener_onBodyRemovedSignal(bhkTrapListener* a_object, Handle apWorld)
{
	a_object->onBodyRemovedSignalImpl();
}
}   // namespace ns_bhkTrapListener_onBodyRemovedSignal

// @f4 0x141d7dc10  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:416
namespace ns_hkMultiMap_remove_uint_hkMultiMapOperations {


// One (key, value) slot of the multi map.  // src: PDB 1.10.155
struct hkMultiMapPair
{
    unsigned int key;
    unsigned int val;
};

// Hash table header of hkMultiMap<unsigned int, unsigned int, ...>.  // src: PDB 1.10.155
struct hkMultiMapUint
{
    hkMultiMapPair* m_elem;
    int m_numElems;
    int m_hashMod;
};

class Dummy;
typedef Dummy* Iterator;

// Removes the pair stored at the given iterator.  // src: PDB 1.10.155
extern "C" void hkMultiMap_remove_uint_Dummy(hkMultiMapUint* self, Iterator it);

// Returns the iterator of the pair, or the end iterator when absent.  // src: PDB 1.10.155
static Iterator findKeyWithValue(const hkMultiMapUint* self, unsigned int key, unsigned int val)
{
    for (unsigned int i = (key >> 4) * 2654435761U & self->m_hashMod;
         self->m_elem[i].key != (unsigned int)-1;
         i = (i + 1) & self->m_hashMod)
    {
        const hkMultiMapPair& pair = self->m_elem[i];
        if (pair.key == key && pair.val == val)
        {
            return (Iterator)(unsigned __int64)i;
        }
    }
    return (Iterator)(__int64)(self->m_hashMod + 1);
}

// Removes the pair with this key and value, reporting the outcome.  // src: PDB 1.10.155
// hkMultiMap<unsigned int, unsigned int>::remove(key, val)       // src: PDB 1.10.155
hkResult* hkMultiMap_remove_uint_hkMultiMapOperations(hkMultiMapUint* self, hkResult* result, unsigned int key, unsigned int val)
{
    Iterator it = findKeyWithValue(self, key, val);

    if ((int)(__int64)it <= self->m_hashMod)
    {
        hkMultiMap_remove_uint_Dummy(self, it);
        result->m_enum = HK_SUCCESS;
    }
    else
    {
        result->m_enum = HK_FAILURE;
    }
    return result;
}
}   // namespace ns_hkMultiMap_remove_uint_hkMultiMapOperations

// @f4 0x141d7dcb0  Havok/common/base/container/pointermultimap/hkMultiMap.cxx:337
namespace ns_hkMultiMap_remove_uint_Dummy {
typedef uint32_t hkUint32;
typedef uint64_t hkUlong;
typedef int hkBool32;

class Dummy;




namespace hkMath
{
    template<typename T>
    inline T max2(T x, T y)
    {
        return (x > y) ? x : y;
    }
}


template<typename KEY, typename VAL, typename OPS, typename Allocator>
class hkMultiMap
{
public:
    struct Pair
    {
        KEY key;
        VAL val;
    };

    typedef class Dummy* Iterator;

    enum
    {
        DONT_DEALLOCATE_FLAG = 0x80000000,
        s_minimumCapacity = 8
    };

    enum
    {
        NUM_ELEMS_MASK = 0x7FFFFFFF
    };

protected:
    hkResult resizeTable(hkMemoryAllocator& alloc, int newcap);

public:
    // Removes the entry at it, shifting later entries of the same run back to close the gap.
    // src: PC_PDB_2019 0x141d7dcb0
    void remove(Iterator it)
    {
        hkUint32 i = static_cast<hkUint32>(reinterpret_cast<hkUlong>(it));

        --m_numElems;
        OPS::invalidate(m_elem[i].key);

        // find lowest free slot
        hkUint32 lo = (i + m_hashMod) & m_hashMod;
        while (OPS::isValid(m_elem[lo].key))
        {
            lo = (lo + m_hashMod) & m_hashMod;
        }
        lo = (lo + 1) & m_hashMod;

        // the slot which has become empty
        hkUint32 empty = i;

        // shift up, closing any gaps we find
        for (i = (i + 1) & m_hashMod; OPS::isValid(m_elem[i].key); i = (i + 1) & m_hashMod)
        {
            hkUint32 hash = OPS::hash(m_elem[i].key, m_hashMod);
            if ((i >= lo) && (hash > empty))
            {
                continue;
            }
            else if ((i < empty) && (hash > empty || hash <= i))
            {
                continue;
            }
            else if (hash > empty && hash < lo)
            {
                continue;
            }
            m_elem[empty].key = m_elem[i].key;
            m_elem[empty].val = m_elem[i].val;
            OPS::invalidate(m_elem[i].key);
            empty = i;
        }
    }

    Pair* m_elem;
    int   m_numElems;
    int   m_hashMod;
};


template void hkMultiMap<unsigned int, unsigned int, hkMultiMapOperations<unsigned int>, hkContainerHeapAllocator>::remove(Dummy* it);
}   // namespace ns_hkMultiMap_remove_uint_Dummy
