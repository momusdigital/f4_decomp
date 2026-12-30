// Functions of Havok/animation/physicsbridge/ragdoll/controller/hknpRagdollController in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include <xmmintrin.h>
#include <intrin.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "shared/hkTypeIsClass.h"
#include "shared/hkTypeIsPod.h"
#include "havok_base.h"
#include "shared/hknpConstraintIdDiscriminant.h"
#include "shared/hknpBodyIdDiscriminant.h"
#include "hknpCollisionTypes.h"
#include "types/hknpRagdoll.h"

// @f4 0x141a74ba0  Havok/animation/physicsbridge/ragdoll/controller/hknpRagdollController.cpp:38
#pragma push_macro("HK_FORCE_INLINE")
namespace ns_hknpRagdollController_dtor {
// Havok's forced inlining.  src: modding community (Havok headers)
#define HK_FORCE_INLINE __forceinline

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

// Havok's allocator interface.  src: modding community (Buffout 4 PDB)
class hkMemoryAllocator {
public:
    // Slot order: src: reasoned (blockAlloc is slot 1)
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* block, int numBytes);
    virtual void* bufAlloc(int& reqNumBytesInOut);
    virtual void bufFree(void* buffer, int numBytes);
};
// hkContainerHeapAllocator::s_alloc  // src: reasoned (the allocator hkArray grows through)
extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
// The thread-local slot of the thread's memory router.  src: reasoned
extern unsigned long hkMemoryRouter_s_memoryRouter;
// Stack blocks for n elements, in 128-byte steps.  src: modding community (Havok headers)
template <class T>
HK_FORCE_INLINE T* hkAllocateStack(int n)
{
    return (hkMemoryRouter::getInstance().stack().fastBlockAlloc((n * (int)sizeof(T) + 127) & ~127));
}
template <class T>
HK_FORCE_INLINE void hkDeallocateStack(T* p, int n)
{
    hkMemoryRouter::getInstance().stack().fastBlockFree(p, (n * (int)sizeof(T) + 127) & ~127);
}




template <class T> struct hkIsPodType { typedef hkTypeIsClass type; };

template <typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkIsPodType<hkHandle<TYPE, INVALID_VALUE, DISCRIMINANT> > { typedef hkTypeIsPod type; };

// src: modding community (Havok headers)
typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;



// Drives a ragdoll's bodies toward a pose.  src: PC_PDB_2019 0x141a74ba0 (class, field names and types)
class hknpRagdollController : public hkReferencedObject {
public:
    // src: PC_PDB_2019 (bound name)
    virtual ~hknpRagdollController();

    hknpRagdoll* m_ragdoll;                                  // +10
    float m_strength;                                        // +18
    hkArray<hkQsTransformf> m_desiredPose;                   // +20
    hkArray<float> m_boneStrengths;                          // +30
};

// Releases the ragdoll; the arrays free their memory.  src: PC_PDB_2019 0x141a74ba0
hknpRagdollController::~hknpRagdollController()
{
    m_ragdoll->removeReference();
    m_ragdoll = 0;
}
}   // namespace ns_hknpRagdollController_dtor
#pragma pop_macro("HK_FORCE_INLINE")

// @f4 0x141a74e20  Havok/animation/physicsbridge/ragdoll/controller/hknpRagdollController.cpp:14
namespace ns_hknpRagdollController_ctor {
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

struct hknpBodyCinfo
{
    char m_unk00[0x30];
    hkVector4 m_position;
    hkQuaternion m_orientation;
    char m_unk50[0x10];
};

class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    char m_unk10[0x40 - 0x10];
    hkArray<hknpBodyCinfo> m_bodyCinfos;
};

class hknpPhysicsSystem : public hkReferencedObject
{
public:
    hkRefPtr<const hknpPhysicsSystemData> m_data;
    char m_unk18[0x40 - 0x18];
};

class hknpRagdoll : public hknpPhysicsSystem
{
public:
    const hkaSkeleton* getSkeleton() const { return m_skeleton; }

    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int> m_boneToBodyMap;
};

// src: PC_PDB_2019 0x141a74e20
class hknpRagdollController : public hkReferencedObject
{
protected:
    hknpRagdollController(hknpRagdoll* ragdollInstance, bool initializeBuffers);

    hknpRagdoll* m_ragdoll;
    hkReal m_strength;
    hkArray<hkQsTransform> m_desiredPose;
    hkArray<hkReal> m_boneStrengths;
};

hknpRagdollController::hknpRagdollController(hknpRagdoll* ragdollInstance, bool initializeBuffers)
    : m_ragdoll(ragdollInstance)
{
    m_ragdoll->addReference();
    m_strength = 1.0f;
    if (initializeBuffers)
    {
        const int numBones = m_ragdoll->getSkeleton()->m_bones.getSize();
        hkArray<hkQsTransform> pose(numBones);
        const hkArray<hknpBodyCinfo>& bodyCinfos = m_ragdoll->m_data->m_bodyCinfos;
        for (int i = 0; i < bodyCinfos.getSize(); i++)
        {
            pose[i].set(bodyCinfos[i].m_position, bodyCinfos[i].m_orientation, hkVector4::getConstant<HK_QUADREAL_1>());
        }
        m_desiredPose.append(pose.begin(), numBones);
        m_boneStrengths.setSize(numBones);
        for (int i = 0; i < numBones; i++)
            m_boneStrengths[i] = 1.0f;
    }
}
}   // namespace ns_hknpRagdollController_ctor
