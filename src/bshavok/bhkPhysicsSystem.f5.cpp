// Functions of bshavok/bhkPhysicsSystem in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "hknpCollisionTypes.h"
#include "types/hkLocalFrame.h"
#include "types/NiCloningProcess.h"
#include "types/hknpConstraintCinfo.h"

// @f4 0x141d851d0  bshavok/bhkPhysicsSystem.cpp:717

// src: Havok 2014.1.0 SDK, hkaBone.h
class hkaBone
{
public:
    __forceinline void* __cdecl operator new(hk_size_t nbytes)
    {
        void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(hkaBone));
        return obj;
    }
    __forceinline void __cdecl operator delete(void* p, hk_size_t __formal)
    {
        if (p)
        {
            hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hkaBone));
        }
    }

    __forceinline hkaBone() : m_lockTranslation(false) {}
    __forceinline hkaBone(const hkaBone& other) { *this = other; }
    hkaBone& operator=(const hkaBone& other)
    {
        if (this == &other)
            return *this;
        m_name = other.m_name;
        m_lockTranslation = other.m_lockTranslation;
        return *this;
    }

    hkStringPtr m_name;
    bool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    struct LocalFrameOnBone
    {
        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(LocalFrameOnBone));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t nbytes)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(LocalFrameOnBone));
            }
        }

        hkRefPtr<hkLocalFrame> m_localFrame;
        short m_boneIndex;

        // compiler-generated in the PDB: written out member by member
        LocalFrameOnBone& operator=(const LocalFrameOnBone& other)
        {
            m_localFrame = other.m_localFrame;
            m_boneIndex = other.m_boneIndex;
            return *this;
        }
    };

    // src: Havok 2014.1.0 SDK, hkaSkeleton.h
    struct Partition
    {
        __forceinline void* __cdecl operator new(hk_size_t nbytes)
        {
            void* obj = hkMemoryRouter::getInstance().heap().blockAlloc(sizeof(Partition));
            return obj;
        }
        __forceinline void __cdecl operator delete(void* p, hk_size_t __formal)
        {
            if (p)
            {
                hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(Partition));
            }
        }

        Partition(const Partition& partition)
            : m_name(partition.m_name), m_startBoneIndex(partition.m_startBoneIndex), m_numBones(partition.m_numBones) {}

        hkStringPtr m_name;
        short m_startBoneIndex;
        short m_numBones;
    };

    // src: Havok 2014.1.0 SDK, hkaSkeleton.inl
    __forceinline hkaSkeleton(const hkaSkeleton& skel) : hkReferencedObject(skel)
    {
        m_name = skel.m_name;
        m_parentIndices = skel.m_parentIndices;
        m_bones = skel.m_bones;
        m_referencePose = skel.m_referencePose;
        m_referenceFloats = skel.m_referenceFloats;
        m_floatSlots = skel.m_floatSlots;
        m_localFrames = skel.m_localFrames;
        m_partitions = skel.m_partitions;
    }

    hkStringPtr m_name;
    hkArray<short, hkContainerHeapAllocator> m_parentIndices;
    hkArray<hkaBone, hkContainerHeapAllocator> m_bones;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_referencePose;
    hkArray<float, hkContainerHeapAllocator> m_referenceFloats;
    hkArray<hkStringPtr, hkContainerHeapAllocator> m_floatSlots;
    hkArray<LocalFrameOnBone, hkContainerHeapAllocator> m_localFrames;
    hkArray<Partition, hkContainerHeapAllocator> m_partitions;
};

class hknpMotionCinfo;
class hknpBodyCinfo;

// src: Havok 2014.1.0 SDK, hknpPhysicsSystemData.h (member layout)
class hknpPhysicsSystemData : public hkReferencedObject
{
public:
    hkArray<hknpMaterial, hkContainerHeapAllocator> m_materials;
    hkArray<hknpMotionProperties, hkContainerHeapAllocator> m_motionProperties;
    hkArray<hknpMotionCinfo, hkContainerHeapAllocator> m_motionCinfos;
    hkArray<hknpBodyCinfo, hkContainerHeapAllocator> m_bodyCinfos;
    hkArray<hknpConstraintCinfo, hkContainerHeapAllocator> m_constraintCinfos;
    hkArray<hkRefPtr<const hkReferencedObject>, hkContainerHeapAllocator> m_referencedObjects;
    hkStringPtr m_name;
};

class hknpRagdollData : public hknpPhysicsSystemData
{
public:
    hknpRagdollData();

    hkRefPtr<const hkaSkeleton> m_skeleton;
    hkArray<int, hkContainerHeapAllocator> m_boneToBodyMap;
};


class NiObject : public NiRefObject
{
public:
    void CopyMembers(NiObject*, NiCloningProcess&);
};

class bhkPhysicsSystem : public NiObject
{
public:
    hkRefPtr<hknpPhysicsSystemData> spSystemData;
    uint8_t unknown018[0x10];
};

class bhkRagdollSystem : public bhkPhysicsSystem
{
public:
    void CopyMembers(bhkRagdollSystem*, NiCloningProcess&);
};

namespace
{
    hknpPhysicsSystemData* ScaleSystem(hknpPhysicsSystemData&, const hknpPhysicsSystemData&, const hkSimdFloat32&);
}

// src: PC_PDB_2019 0x141d851d0
void bhkRagdollSystem::CopyMembers(bhkRagdollSystem* apDest, NiCloningProcess& arCloning)
{
    NiObject::CopyMembers(apDest, arCloning);
    const float fscale = arCloning.Scale.x;
    if (fscale != 1.0f && spSystemData.val())
    {
        hkSimdFloat32 fsimdScale = hkSimdFloat32::fromFloat(fscale);
        hknpRagdollData* pNewData = new hknpRagdollData();   // the newly allocated ragdoll data, used by the calls below (the PDB lists no such local)
        apDest->spSystemData.setAndDontIncrementRefCount(ScaleSystem(*pNewData, *spSystemData.val(), fsimdScale));
        pNewData->m_skeleton.setAndDontIncrementRefCount(new hkaSkeleton(*((hknpRagdollData*)spSystemData.val())->m_skeleton.val()));
        pNewData->m_boneToBodyMap = ((hknpRagdollData*)spSystemData.val())->m_boneToBodyMap;
        // Scale each reference-pose translation by the cloning scale.
        for (int index = 0; index < pNewData->m_skeleton.val()->m_referencePose.getSize(); ++index)
        {
            hkQsTransformf& pose = const_cast<hkaSkeleton*>(pNewData->m_skeleton.val())->m_referencePose[index];
            pose.m_translation.m_quad = _mm_mul_ps(pose.m_translation.m_quad, fsimdScale.m_real);
        }
    }
    else
    {
        apDest->spSystemData = spSystemData;
    }
}
