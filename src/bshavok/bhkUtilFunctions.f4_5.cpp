// Functions of bshavok/bhkUtilFunctions in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#define HKMASKALIGN_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkUtilFunctions
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include "MemoryManager.h"
#include <new>
#include "NiAVObject.h"
#include "hknpCollisionTypes.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpCollisionQuery.h"

// @f4 0x141d8e5e0  bshavok/bhkUtilFunctions.cpp:197
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma push_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma push_macro("HK_MASKTOCMP_F")
#pragma push_macro("NIPOINT3A_SPECIAL_MEMBERS")
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_bhkUtilFunctions
#define HKMASKALIGN_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

class bhkWorld;
class hknpBSWorld;
class hknpCollisionQueryCollector;
struct hknpCollisionResult;

// src: PDB 1.10.155 (class CFilter, its member uiFilter, the constructor and its parameter)
class CFilter
{
public:
    CFilter(unsigned int iV) : uiFilter(iV) {}

    unsigned int uiFilter;
};

// src: PDB 1.10.155 (class hknpThreadSafetyCheck, the size, acquireReadAccess and releaseReadAccess)
class hknpThreadSafetyCheck
{
public:
    void acquireReadAccess();
    void releaseReadAccess();

    template <int MODE>
    struct Accessor;

    unsigned char unknown000[0x38];
};

// src: PDB 1.10.155 (the read-access guard specialization of hknpThreadSafetyCheck)
template <>
struct hknpThreadSafetyCheck::Accessor<0>
{
    Accessor(hknpThreadSafetyCheck& owner) : m_owner(owner) { m_owner.acquireReadAccess(); }
    ~Accessor() { m_owner.releaseReadAccess(); }

    hknpThreadSafetyCheck& m_owner;
};



struct hknpMaterialIdBaseDiscriminant;


// src: PDB 1.10.155 (struct hknpCollisionResult, its position and normal members and the nested BodyInfo)
struct hknpCollisionResult
{
    struct BodyInfo
    {
        hknpBodyId m_bodyId;
        hknpMaterialId m_shapeMaterialId;
        hkPadSpu<unsigned int> m_shapeKey;
        hkPadSpu<unsigned int> m_shapeCollisionFilterInfo;
        hkPadSpu<unsigned __int64> m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned int unknown058[2];
};

// src: PDB 1.10.155 (struct hknpRayCastQueryResult, its base hknpCollisionResult and the size)
struct hknpRayCastQueryResult : public hknpCollisionResult
{
};


// src: PDB 1.10.155 (struct hknpRayCastQuery, its base and the size)
struct hknpRayCastQuery : public hknpCollisionQuery
{
    unsigned char unknown020[0x40];
};

// src: PDB 1.10.155 (class bhkPickData, its members at their offsets, the COLLECTOR_TYPE enumerators, HasHit and the constructor used here)
class bhkPickData
{
public:
    enum COLLECTOR_TYPE
    {
        ALL_HIT = 0,
        CLOSEST_HIT = 1,
        ALL_HIT_TEMP = 2,
        INVALID = 3
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen);
    bool HasHit() const;
    void SetCustomCollideLayers(unsigned __int64 aCustomCollideLayers) { CustomCollideLayers = aCustomCollideLayers; }

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<hknpBSWorld const> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};


class hknpWorld;
class hknpMotionManager;

// src: PDB 1.10.155 (class hknpBodyManager, its size and m_bodies)
class hknpBodyManager
{
public:
    hknpWorld* m_world;
    hknpMotionManager* m_motionManager;
    hkArray<hknpBody, hkContainerHeapAllocator> m_bodies;
    unsigned char unknown020[0xc8 - 0x20];
};

// src: PDB 1.10.155 (class hknpWorld, its base, m_bodyManager, m_threadSafetyCheck and the size; getBodyUnchecked)
class hknpWorld : public hkReferencedObject
{
public:
    const hknpBody& getBodyUnchecked(hknpBodyId bodyId) const
    {
        hknpThreadSafetyCheck::Accessor<0> accessor(m_threadSafetyCheck);
        return m_bodyManager.m_bodies[bodyId.value()];
    }

    hknpBodyManager m_bodyManager;
    unsigned char unknown0d8[0x690 - 0xd8];
    mutable hknpThreadSafetyCheck m_threadSafetyCheck;
    unsigned char unknown6c8[0x6d0 - 0x6c8];
};

// src: PDB 1.10.155 (class hknpBSWorld, its base hknpWorld and the size)
class hknpBSWorld : public hknpWorld
{
public:
    unsigned char unknown6d0[0x730 - 0x6d0];
};

// src: PDB 1.10.155 (class NiObject, its base NiRefObject and the size)
// src: PDB 1.10.155 (class NiCollisionObject, its base, m_pkSceneObject and GetSceneGraphObject)
class NiCollisionObject : public NiObject
{
public:
    NiAVObject* GetSceneGraphObject() const { return m_pkSceneObject; }

    NiAVObject* m_pkSceneObject;
};

// src: PDB 1.10.155 (class bhkWorld, its base, spWorldNP and the size; PickObject)
class bhkWorld : public NiObject
{
public:
    bool PickObject(bhkPickData& arPickData);

    unsigned char unknown010[0x60 - 0x10];
    hkRefPtr<hknpBSWorld> spWorldNP;
    unsigned char unknown068[0x180 - 0x68];
};

// src: PDB 1.10.155 (class hknpCollisionQueryCollector, its base, the virtual slots and the members)
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
    virtual ~hknpCollisionQueryCollector();
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& arResult) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

    int m_hints;
    unsigned char unknown00c[4];
    hkSimdFloat32 m_earlyOutThreshold;
};

// src: PDB 1.10.155 (class hknpAllHitsCollector, its base, the virtual overrides and m_hits)
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
    virtual ~hknpAllHitsCollector();
    virtual void reset();
    virtual void addHit(const hknpCollisionResult& arResult);
    virtual bool hasHit() const;
    virtual int getNumHits() const;
    virtual const hknpCollisionResult* getHits() const;

    hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

// src: PDB 1.10.155 (class hknpUniqueBodyIdHitCollector, its base, the virtual overrides, the constructor, the destructor and spLatentWorld)
class hknpUniqueBodyIdHitCollector : public hknpAllHitsCollector
{
public:
    hknpUniqueBodyIdHitCollector();
    virtual ~hknpUniqueBodyIdHitCollector();
    virtual void addHit(const hknpCollisionResult& arResult);

    hkRefPtr<hknpBSWorld> spLatentWorld;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: operator[], AddUninitialized and Add)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), this->QAllocSize(), sizeof(T));
    }

    unsigned int Add(const T& arItem)
    {
        const unsigned int uiIndex = AddUninitialized();
        if (uiIndex != 0xffffffff) new (&(*this)[uiIndex]) T(arItem);
        return uiIndex;
    }
};

float DecalCaster_QLargeDecalWidth(); // DecalCaster::QLargeDecalWidth

namespace DecalCaster
{
    // src: PDB 1.10.155 (enum DecalCaster::CUSTOM_PICK and its enumerators)
    enum CUSTOM_PICK
    {
        CUSTOM_PICK_ACTORS = 0,
        CUSTOM_PICK_BIPED = 1,
        CUSTOM_PICK_COUNT = 2
    };

    unsigned __int64 GenerateDecalLayerCollisions(CUSTOM_PICK aeCustomPick, bool abIgnoreActorRagdoll);
    void GetPenetrations(bhkWorld* apWorld, const NiPoint3A& arPos, float afRadius, hknpCollisionQueryCollector& arCollector, const unsigned __int64 aCustomCollideLayers);
}

// src: PC_PDB_2019 0x141d8e5e0
namespace bhkUtilFunctions
{
    void GatherObjectsFromPick(bhkWorld* apWorld, NiPoint3& arOrigin, NiPoint3& arDirection, BSTArray<NiAVObject*, BSTArrayHeapAllocator>& arObjectA)
    {
        if (apWorld)
        {
            bhkPickData pd(CFilter(0x60000), arOrigin, arDirection, 1000.0f);
            pd.SetCustomCollideLayers(0x340000100ULL);
            apWorld->PickObject(pd);
            if (pd.HasHit())
            {
                const hkVector4f& position = pd.npResult.m_position;
                float positionX = position.getComponent(0).getReal(); // Q14: the hit position x component, kept for the bytes (the PDB lists no such local); with the three locals 789 B (exact), without them 789 B but 44 B differ
                arOrigin.x = positionX * 69.99125f;
                float positionY = position.getComponent(1).getReal(); // Q14: the hit position y component, kept for the bytes (the PDB lists no such local); with the three locals 789 B (exact), without them 789 B but 44 B differ
                arOrigin.y = positionY * 69.99125f;
                float positionZ = position.getComponent(2).getReal(); // Q14: the hit position z component, kept for the bytes (the PDB lists no such local); with the three locals 789 B (exact), without them 789 B but 44 B differ
                arOrigin.z = positionZ * 69.99125f;
                const hkVector4f& surfaceNormal = pd.npResult.m_normal;
                arDirection.x = surfaceNormal.getComponent(0).getReal();
                arDirection.y = surfaceNormal.getComponent(1).getReal();
                arDirection.z = surfaceNormal.getComponent(2).getReal();

                hknpUniqueBodyIdHitCollector casterCollector;
                unsigned __int64 customCollideLayers = DecalCaster::GenerateDecalLayerCollisions(DecalCaster::CUSTOM_PICK_ACTORS, false);
                NiPoint3A originA(arOrigin);
                DecalCaster::GetPenetrations(apWorld, originA, DecalCaster_QLargeDecalWidth(), casterCollector, customCollideLayers);

                unsigned int hitCount = casterCollector.m_hits.getSize();
                for (unsigned int uiHit = 0; uiHit < hitCount; ++uiHit)
                {
                    NiCollisionObject* pCollisionObject = reinterpret_cast<NiCollisionObject*>(apWorld->spWorldNP->getBodyUnchecked(casterCollector.m_hits[uiHit].m_hitBodyInfo.m_bodyId).m_userData);
                    NiAVObject* pObject = pCollisionObject ? pCollisionObject->GetSceneGraphObject() : 0;
                    if (pObject)
                        arObjectA.Add(pObject);
                }
            }
        }
    }
}
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("HKMASKALIGN_SPECIAL_MEMBERS")
#pragma pop_macro("HK_MASKTOCMP_F")
#pragma pop_macro("NIPOINT3A_SPECIAL_MEMBERS")
