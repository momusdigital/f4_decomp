#define HK_MASKTOCMP_F hkVector4fComparison_maskToComparison_ConeProjectile
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hknpCollisionTypes.h"
#include "shared/HandleManager.h"
extern "C" __declspec(align(16)) const int hkVector4fComparison_maskToComparison_ConeProjectile[16 * 4];
#include "hkPlanarPrelude.h"
#include "NiPoint3.h"
#include "Setting.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include <math.h>
#include <float.h>

extern SettingT<GameSettingCollection> fConeProjectileEnvironmentTimer;
extern SettingT<GameSettingCollection> fConeProjectileEnvironmentDistance;
extern SettingT<GameSettingCollection> fConeProjectileWaterScaleMult;

class Actor;
class NiNode;
class BGSMaterialType;
class hknpBSWorld : public hkReferencedObject {
};

namespace BGSBodyPartDefs {
enum LIMB_ENUM {
    LIMB_NONE = -1
};
}

class CFilter {
public:
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }

    unsigned int uiFilter;
};


class hknpSphereShape : public hknpShape {
};

struct hknpCollisionResult {
    struct BodyInfo {
        unsigned int m_bodyId;
        unsigned short m_shapeMaterialId;
        unsigned int m_shapeKey;
        unsigned int m_shapeCollisionFilterInfo;
        unsigned __int64 m_shapeUserData;
    };

    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    int m_queryType;
    unsigned int m_hitResult;
};

struct hknpRayCastQueryResult : public hknpCollisionResult {
};

struct hknpRayCastQuery {
    hkVector4f m_filterData[2];
    hkVector4f m_ray[3];
    unsigned int m_flags;
};

class hknpCollisionQueryCollector;

class bhkPickData {
public:
    enum COLLECTOR_TYPE {
        COLLECTOR_TYPE_DEFAULT = 0
    };

    bhkPickData(CFilter aiFilter, const NiPoint3& arStart, const NiPoint3& arDir, float afLen);
    float GetHitFraction() const;

    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<const hknpBSWorld> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    COLLECTOR_TYPE eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

class bhkWorld {
public:
    bool PickObject(bhkPickData& arPickData);
};

class TESObjectCELL {
public:
    bool GetWaterHeight(const NiPoint3& arPos, float& arHeight, BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >* aphOutWaterRef);
    bhkWorld* GetHavokWorld();
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const;
};

namespace BGSWaterCollisionManager {
void PlaySplashEffects(float afScale, const NiPoint3& arPos);
}

template <class T>
class NiPointer
{
public:
    NiPointer(T* apObject = 0) : m_pObject(apObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    NiPointer(const NiPointer& arOther) : m_pObject(arOther.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
        m_pObject = arOther.m_pObject;
    }
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject)
    {
        T* pOld = m_pObject;
        if (pOld != apObject)
        {
            if (apObject)
                apObject->IncRefCount();
            m_pObject = apObject;
            if (pOld)
                pOld->DecRefCount();
        }
        return *this;
    }
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

// src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >
template <class Handle> class BSPointerHandleManager
{
public:
    // src: PC_PDB_2019 BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::Entry
    struct Entry
    {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};


// BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries.  src: PC_PDB_2019 (static member)
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer);
};

// Points the smart pointer at the handle's object, or clears it.  src: PC_PDB_2019 0x14000ac90
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& arHandle, NiPointer<T>& arSmartPointer)
{
    const unsigned int iBits = arHandle.iBits;
    if (iBits)
    {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        arSmartPointer = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge || (arSmartPointer.m_pObject->m_uiRefCount >> 11) != iIndex)
            arSmartPointer = 0;
    }
    else
    {
        arSmartPointer = 0;
    }
    return arSmartPointer.m_pObject != 0;
}

class Projectile : public TESObjectREFR {
public:
    class ImpactData;

    BGSMaterialType* GetMaterialAtImpact(TESObjectREFR* apTargetRef, const NiPoint3& arHitLocation, const hknpCollisionResult& arResult, NiNode* apClosestBone, BGSBodyPartDefs::LIMB_ENUM aeDamagedLimb);

protected:
    void SpawnCollisionEffects(TESObjectREFR* apCollidee, const NiPoint3& arContactPoint, const NiPoint3& arContactNormal, unsigned int aeMaterial, bool abRotateToProjectileDirection, ImpactData* apImpactInstance);

public:
    unsigned char pad110[0x1a8 - 0x110];
    BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hShooter;
    unsigned char pad1ac[0x270 - 0x1ac];
};

class BGSMaterialType {
public:
    unsigned char pad00[0x68];
    unsigned int eMaterial;
};

class ConeProjectile : public Projectile {
public:
    void CheckEnvironment(float afDelta);

    int eImpactResult;
    float fEnvironmentTimer;
    float fConeAngleTangent;
    float fInitialCollisionSphereRadius;
    NiPoint3 Origin;
    hkRefPtr<hknpSphereShape> spCollisionShape;
};

// src: PC_PDB_2019 0x140fa9170
void ConeProjectile::CheckEnvironment(float afDelta) {
    float fMaxDistance = fConeProjectileEnvironmentDistance.uValue.f;
    fEnvironmentTimer += afDelta;
    if (fEnvironmentTimer >= fConeProjectileEnvironmentTimer.uValue.f) {
        fEnvironmentTimer = 0.0f;
        float fWaterDistance = FLT_MAX;
        float fRadius = spCollisionShape->m_convexRadius;
        NiPoint3 origin = data.Location;
        float fautoWaterHeight = 0.0f;
        bool bNearWater = false;
        if (pParentCell->GetWaterHeight(origin, fautoWaterHeight, 0)) {
            fWaterDistance = fabsf(origin.z + fRadius - fautoWaterHeight);
            bNearWater = fMaxDistance >= fWaterDistance;
        }

        bhkWorld* pWorld = pParentCell->GetHavokWorld();
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hshooter = hShooter;
        NiPoint3 direction(0.0f, 0.0f, -1.0f);
        CFilter kFilter;
        kFilter.uiFilter = 0x60000;
        NiPointer<TESObjectREFR> spshooter;
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(hshooter, spshooter);
        if (spshooter.m_pObject) {
            Actor* pActor = (spshooter.m_pObject->cFormType == 0x41) ? static_cast<Actor*>(spshooter.m_pObject) : 0;
            if (pActor)
                kFilter.uiFilter = pActor->GetCollisionFilter().GetSystemGroup() << 16;
        }

        float fLength = fRadius + fMaxDistance;
        NiPoint3 kRay = NiPoint3(0.0f, 0.0f, -1.0f) * fLength;
        bhkPickData pd(kFilter, origin, direction, fLength);
        pd.CustomCollideLayers = 0x22e06;
        bool bHit = false;
        if (pWorld->PickObject(pd)) {
            float fFraction = pd.GetHitFraction();
            NiPoint3 hitLocation = origin + kRay * fFraction;
            NiPoint3 kDiff = origin - hitLocation;
            if (!bNearWater || kDiff.Length() <= fWaterDistance) {
                NiPoint3 hitNormal;
                hitNormal.x = pd.npResult.m_normal.getComponent(0).getReal();
                hitNormal.y = pd.npResult.m_normal.getComponent(1).getReal();
                hitNormal.z = pd.npResult.m_normal.getComponent(2).getReal();
                BGSMaterialType* pMaterial = GetMaterialAtImpact(0, hitLocation, pd.npResult, 0, BGSBodyPartDefs::LIMB_NONE);
                SpawnCollisionEffects(0, hitLocation, hitNormal, pMaterial ? pMaterial->eMaterial : 0, true, 0);
                bHit = true;
            }
        }
        if (!bHit && bNearWater) {
            origin.z = fautoWaterHeight;
            BGSWaterCollisionManager::PlaySplashEffects((1.0f - (fMaxDistance - fWaterDistance) / fMaxDistance) * fRadius * fConeProjectileWaterScaleMult.uValue.f, origin);
        }
    }
}
