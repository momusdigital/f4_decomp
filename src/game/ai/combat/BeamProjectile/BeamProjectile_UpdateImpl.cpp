#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3MATH_SPECIAL_MEMBERS
#define g_vectorfConstants g_vectorfConstants_2
#include "hkPlanarPrelude.h"
#include "hkcdRay.h"
#include "havok_base.h"
#include "Actor.h"
#include "BSTArray_inst.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "shared/hknpQueryFilterData.h"
#include "shared/HandleManager.h"
#include "types/RACE_DATA.h"
#include "types/BGSProjectileData.h"

class hknpCollisionFilter;
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
};
struct hknpCollisionResult {
    struct BodyInfo {
        hkHandle<unsigned, 0x7fffffff, struct BodyTag> m_bodyId;
        hkHandle<unsigned short, 0xffff, struct MaterialTag> m_shapeMaterialId;
        hkPadSpu<unsigned> m_shapeKey;
        hkPadSpu<unsigned> m_shapeCollisionFilterInfo;
        hkPadSpu<hkUlong> m_shapeUserData;
    };
    hkVector4f m_position;
    hkVector4f m_normal;
    float m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    unsigned m_queryType;
    unsigned m_hitResult;
    hknpCollisionResult() { reset(); }
    void reset() {
        m_queryType = 0;

        m_position.setZero();
        m_normal.setZero();
        m_fraction = 3.40282e38f;
        m_queryBodyInfo.m_bodyId = m_queryBodyInfo.m_bodyId.invalid();
        m_queryBodyInfo.m_shapeKey = ~0u;
        m_queryBodyInfo.m_shapeMaterialId = m_queryBodyInfo.m_shapeMaterialId.invalid();
        m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_queryBodyInfo.m_shapeUserData = 0;
        m_hitBodyInfo.m_bodyId = m_hitBodyInfo.m_bodyId.invalid();
        m_hitBodyInfo.m_shapeKey = ~0u;
        m_hitBodyInfo.m_shapeMaterialId = m_hitBodyInfo.m_shapeMaterialId.invalid();
        m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
        m_hitBodyInfo.m_shapeUserData = 0;
        m_hitResult = 0;
    }
};
struct hknpRayCastQueryResult : public hknpCollisionResult {};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    hknpCollisionQueryCollector() : m_hints(0) {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    __forceinline hknpAllHitsCollector() { reset(); }
    __forceinline ~hknpAllHitsCollector() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
    void addHit(const hknpCollisionResult& hit);
    bool hasHit() const;
    int getNumHits() const;
    const hknpCollisionResult* getHits() const;
    void sortHits();
    hkInplaceArray<hknpCollisionResult, 10> m_hits;
};

class bhkWorld;
class bhkCollisionQueryRequest {
public:
    bhkCollisionQueryRequest();
    ~bhkCollisionQueryRequest() {}
    hkVector4f from;
    hkVector4f to;
    unsigned char queryOptions[0x18];
    hkRefPtr<hkReferencedObject> spCollector;
    unsigned filter;
};
struct bhkCollisionQueryResultHandle {
    unsigned __int64 ullData;
};
struct bhkCollisionQueryResult {
    bhkCollisionQueryResult() : pCollisionResultA(0), uiResultSize(0), eQueryType(7) {}
    bool HasHit() const;
    bool FillCollector(hknpAllHitsCollector& arHitCollector) const;
    hknpCollisionResult* pCollisionResultA;
    unsigned uiResultSize;
    unsigned eQueryType;
};
namespace bhkCollisionQuery {
enum ResultsState { kResultsReady = 1, kResultsLost = 3 };
ResultsState GetResults(const bhkCollisionQueryResultHandle& arRequestHandle, bhkCollisionQueryResult& arResults,
                        bhkCollisionQueryRequest* apOriginalRequest);
}
class bhkPickData {
public:
    bhkPickData(const bhkCollisionQueryRequest& arRequest, bhkWorld* apWorld);
    ~bhkPickData() {}
    void SetCollector(hknpAllHitsCollector* apCollector) {
        pnpCollector = apCollector;
        eCollectorType = 0;
    }
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<hkReferencedObject> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime;
    bool AllowFailedPicks;
    bool bPickFailed;
};

struct SimdRow {
    __m128 data;
    SimdRow(__m128 v) : data(v) {}
    operator __m128() const { return data; }
    SimdRow operator+(SimdRow v) const { return _mm_add_ps(data, v.data); }
    SimdRow operator*(SimdRow v) const { return _mm_mul_ps(data, v.data); }
    template <int lane> SimdRow splat() const { return _mm_shuffle_ps(data, data, _MM_SHUFFLE(lane, lane, lane, lane)); }
};
class __declspec(align(16)) NiPoint4 {
public:
    float m_pt[4];
    NiPoint4& operator=(const NiPoint4& arPt) {
        m_pt[0] = arPt.m_pt[0];
        m_pt[1] = arPt.m_pt[1];
        m_pt[2] = arPt.m_pt[2];
        m_pt[3] = arPt.m_pt[3];
        return *this;
    }
    NiPoint4& operator=(__m128 v) {
        _mm_store_ps(m_pt, v);
        return *this;
    }
    operator __m128() const { return _mm_load_ps(m_pt); }
};
extern const __m128 NiMatrix3_IDENTITY, NiMatrix3_IDENTITY_m_pEntry_1_v_x, NiMatrix3_IDENTITY_m_pEntry_2_v_x;
class NiMatrix3 {
public:
    void MakeIdentity() {
        m_pEntry[0] = NiMatrix3_IDENTITY;
        m_pEntry[1] = NiMatrix3_IDENTITY_m_pEntry_1_v_x;
        m_pEntry[2] = NiMatrix3_IDENTITY_m_pEntry_2_v_x;
    }
    void FromEulerAnglesZXY(float fZAngle, float fXAngle, float fYAngle);
    void FromEulerAnglesZYX(float fZAngle, float fYAngle, float fXAngle);
    NiMatrix3 operator*(const NiMatrix3& mat) const;
    NiPoint4 m_pEntry[3];
};
inline SimdRow operator*(SimdRow pt, const NiMatrix3& mat) {
    SimdRow xAxis(mat.m_pEntry[0]);
    SimdRow yAxis(mat.m_pEntry[1]);
    SimdRow zAxis(mat.m_pEntry[2]);
    return (pt.splat<1>() * yAxis + pt.splat<0>() * xAxis) + pt.splat<2>() * zAxis;
}
inline NiMatrix3 NiMatrix3::operator*(const NiMatrix3& mat) const {
    NiMatrix3 prod;
    SimdRow xAxis(mat.m_pEntry[0]);
    SimdRow yAxis(mat.m_pEntry[1]);
    SimdRow zAxis(mat.m_pEntry[2]);
    SimdRow first(m_pEntry[0]);
    SimdRow second(m_pEntry[1]);
    prod.m_pEntry[0] = (first.splat<0>() * xAxis + first.splat<1>() * yAxis) + first.splat<2>() * zAxis;
    prod.m_pEntry[1] = (second.splat<0>() * xAxis + second.splat<1>() * yAxis) + second.splat<2>() * zAxis;
    SimdRow third(m_pEntry[2]);
    prod.m_pEntry[2] = (third.splat<0>() * xAxis + third.splat<1>() * yAxis) + third.splat<2>() * zAxis;
    return prod;
}

class NiTransform {
public:
    NiMatrix3 m_Rotate;
    NiPoint3 m_Translate;
    float m_fScale;
};
class __declspec(align(16)) AlignedPoint : public NiPoint3A {
public:
    AlignedPoint(__m128 v) { _mm_store_ps(&x, v); }
    AlignedPoint(const AlignedPoint& arPt) { _mm_store_ps(&x, _mm_load_ps(&arPt.x)); }
    AlignedPoint(const NiPoint3& arPt) {
        x = arPt.x;
        y = arPt.y;
        z = arPt.z;
    }
};
inline AlignedPoint operator+(const NiPoint3A& arA, const NiPoint3A& arB) {
    return AlignedPoint(_mm_add_ps(_mm_load_ps(&arA.x), _mm_load_ps(&arB.x)));
}
inline AlignedPoint operator-(AlignedPoint arA, const NiPoint3A& arB) {
    return AlignedPoint(_mm_sub_ps(_mm_load_ps(&arA.x), _mm_load_ps(&arB.x)));
}
inline SimdRow operator*(const NiPoint3A& arPt, const NiMatrix3& mat) {
    return SimdRow(_mm_load_ps(&arPt.x)) * mat;
}

class NiAVObject {
public:
    virtual ~NiAVObject();
    virtual void ObjectVirtual1();
    virtual void ObjectVirtual2();
    virtual void ObjectVirtual3();
    virtual void ObjectVirtual4();
    virtual void ObjectVirtual5();
    virtual void ObjectVirtual6();
    virtual void ObjectVirtual7();
    virtual void ObjectVirtual8();
    virtual void ObjectVirtual9();
    virtual void ObjectVirtual10();
    virtual void ObjectVirtual11();
    virtual void ObjectVirtual12();
    virtual void ObjectVirtual13();
    virtual void ObjectVirtual14();
    virtual void ObjectVirtual15();
    virtual void ObjectVirtual16();
    virtual void ObjectVirtual17();
    virtual void ObjectVirtual18();
    virtual void ObjectVirtual19();
    virtual void ObjectVirtual20();
    virtual void ObjectVirtual21();
    virtual void ObjectVirtual22();
    virtual void ObjectVirtual23();
    virtual void ObjectVirtual24();
    virtual void ObjectVirtual25();
    virtual void ObjectVirtual26();
    virtual void ObjectVirtual27();
    virtual void ObjectVirtual28();
    virtual void ObjectVirtual29();
    virtual void ObjectVirtual30();
    virtual void ObjectVirtual31();
    virtual void ObjectVirtual32();
    virtual void ObjectVirtual33();
    virtual void ObjectVirtual34();
    virtual void ObjectVirtual35();
    virtual void ObjectVirtual36();
    virtual void ObjectVirtual37();
    virtual void ObjectVirtual38();
    virtual void ObjectVirtual39();
    virtual void ObjectVirtual40();
    virtual void ObjectVirtual41();
    virtual void ObjectVirtual42();
    virtual void ObjectVirtual43();
    virtual void ObjectVirtual44();
    virtual void SetAppCulled(bool bAppCulled);
    unsigned char pad_0008[0x28];
    NiTransform m_kLocal;
};

template <class T> class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) {
        T* pOld = m_pObject;
        if (pOld != apObject) {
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

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
struct HandleEntry {
    unsigned int iHandleEntryBits;
    BSHandleRefObject* pObject;
};
extern HandleEntry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > HandleType;
    static bool GetSmartPointer(const HandleType& aHandle, NiPointer<T>& spSmartPointerOut);
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const HandleType& aHandle, NiPointer<T>& spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        HandleEntry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            (spSmartPointerOut.m_pObject->m_uiRefCount >> 11) != iIndex)
            spSmartPointerOut = 0;
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}
template <class Interface> class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    BSPointerHandleSmartPointer(typename Interface::HandleType aHandle) { Interface::GetSmartPointer(aHandle, *this); }
};
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > ObjectRefSmartPointer;

class TESRace {
public:
    unsigned char pad_0000[0x180];
    bool GetFlag(int aiFlag) const { return (Data.iFlags & aiFlag) != 0; }
    RACE_DATA Data;
};
class BGSProjectile {
public:
    bool GetFlag(unsigned int auiBit) const { return ((Data.iFlags >> auiBit) & 1) != 0; }
    unsigned char pad_0000[0xc0];
    BGSProjectileData Data;
};
class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld();
};
class MagicItem;
class ProjectileLaunchData {
public:
    NiPoint3 Origin;
    NiPoint3 ContactNormal;
    BGSProjectile* pProjectileBase;
    unsigned char pad_0020[0x80];
};
struct BSProceduralGeomEvent;
struct BeamProjectileImpactEvent;
namespace MovementUtils {
void ComputeRotationFromDirection(const NiPoint3& arDirection, NiMatrix3& arOutRotation);
}
namespace ScaleBeamUtil {
struct UpdateGeometryBoundFunc {
    float fScale;
};
}
namespace BSVisit {
enum BSVisitControl { kContinue, kStop };
template <class Functor> BSVisitControl TraverseScenegraphGeometries(NiAVObject* apAVObject, Functor& visitor);
}
extern void TESObjectREFR_SetLocationOnReference(TESObjectREFR* self, const NiPoint3& arPoint);
extern const NiPoint3 NiPoint3_ZERO;

class Projectile : public TESObjectREFR {
public:
    class ImpactData {
    public:
        NiPoint3 kLocation;
        NiPoint3 kNormal;
        unsigned char pad_0018[0x48];
    };
    virtual void ReferenceVirtual74();
    virtual void ReferenceVirtual75();
    virtual void ReferenceVirtual76();
    virtual void ReferenceVirtual77();
    virtual void ReferenceVirtual78();
    virtual void ReferenceVirtual79();
    virtual void ReferenceVirtual80();
    virtual void ReferenceVirtual81();
    virtual void ReferenceVirtual82();
    virtual void ReferenceVirtual83();
    virtual void ReferenceVirtual84();
    virtual void ReferenceVirtual85();
    virtual void ReferenceVirtual86();
    virtual void ReferenceVirtual87();
    virtual void ReferenceVirtual88();
    virtual void ReferenceVirtual89();
    virtual void ReferenceVirtual90();
    virtual void ReferenceVirtual91();
    virtual void ReferenceVirtual92();
    virtual void ReferenceVirtual93();
    virtual void ReferenceVirtual94();
    virtual void ReferenceVirtual95();
    virtual void ReferenceVirtual96();
    virtual void ReferenceVirtual97();
    virtual void ReferenceVirtual98();
    virtual void ReferenceVirtual99();
    virtual void ReferenceVirtual100();
    virtual void ReferenceVirtual101();
    virtual void ReferenceVirtual102();
    virtual void ReferenceVirtual103();
    virtual void ReferenceVirtual104();
    virtual void ReferenceVirtual105();
    virtual void ReferenceVirtual106();
    virtual void ReferenceVirtual107();
    virtual void ReferenceVirtual108();
    virtual void ReferenceVirtual109();
    virtual void ReferenceVirtual110();
    virtual void ReferenceVirtual111();
    virtual void ReferenceVirtual112();
    virtual void ReferenceVirtual113();
    virtual void ReferenceVirtual114();
    virtual void ReferenceVirtual115();
    virtual void ReferenceVirtual116();
    virtual void ReferenceVirtual117();
    virtual void ReferenceVirtual118();
    virtual void ReferenceVirtual119();
    virtual void ReferenceVirtual120();
    virtual void ReferenceVirtual121();
    virtual void ReferenceVirtual122();
    virtual void ReferenceVirtual123();
    virtual void ReferenceVirtual124();
    virtual void ReferenceVirtual125();
    virtual void ReferenceVirtual126();
    virtual void ReferenceVirtual127();
    virtual void ReferenceVirtual128();
    virtual void ReferenceVirtual129();
    virtual void ReferenceVirtual130();
    virtual void ReferenceVirtual131();
    virtual void ReferenceVirtual132();
    virtual void ReferenceVirtual133();
    virtual void ReferenceVirtual134();
    virtual void ReferenceVirtual135();
    virtual void ReferenceVirtual136();
    virtual void ReferenceVirtual137();
    virtual void ReferenceVirtual138();
    virtual void ReferenceVirtual139();
    virtual NiAVObject* Get3D() const;
    virtual void ReferenceVirtual141();
    virtual void ReferenceVirtual142();
    virtual void ReferenceVirtual143();
    virtual void ReferenceVirtual144();
    virtual void ReferenceVirtual145();
    virtual void ReferenceVirtual146();
    virtual void ReferenceVirtual147();
    virtual void ReferenceVirtual148();
    virtual void ReferenceVirtual149();
    virtual void ReferenceVirtual150();
    virtual void ReferenceVirtual151();
    virtual void ReferenceVirtual152();
    virtual void ReferenceVirtual153();
    virtual void ReferenceVirtual154();
    virtual void ReferenceVirtual155();
    virtual void ReferenceVirtual156();
    virtual void ReferenceVirtual157();
    virtual void ReferenceVirtual158();
    virtual void ReferenceVirtual159();
    virtual void ReferenceVirtual160();
    virtual void ReferenceVirtual161();
    virtual void ReferenceVirtual162();
    virtual void ReferenceVirtual163();
    virtual void ReferenceVirtual164();
    virtual void ReferenceVirtual165();
    virtual void ReferenceVirtual166();
    virtual void ReferenceVirtual167();
    virtual void ReferenceVirtual168();
    virtual void ReferenceVirtual169();
    virtual void ReferenceVirtual170();
    virtual void ReferenceVirtual171();
    virtual void ReferenceVirtual172();
    virtual void ReferenceVirtual173();
    virtual void ReferenceVirtual174();
    virtual void ReferenceVirtual175();
    virtual void ReferenceVirtual176();
    virtual void ReferenceVirtual177();
    virtual void ReferenceVirtual178();
    virtual void ReferenceVirtual179();
    virtual void ReferenceVirtual180();
    virtual void ReferenceVirtual181();
    virtual void ReferenceVirtual182();
    virtual void ReferenceVirtual183();
    virtual void ReferenceVirtual184();
    virtual void ReferenceVirtual185();
    virtual void ReferenceVirtual186();
    virtual void ReferenceVirtual187();
    virtual void ReferenceVirtual188();
    virtual void ReferenceVirtual189();
    virtual void ReferenceVirtual190();
    virtual void ReferenceVirtual191();
    virtual void ReferenceVirtual192();
    virtual void ReferenceVirtual193();
    virtual void ReferenceVirtual194();
    virtual void ReferenceVirtual195();
    virtual void ReferenceVirtual196();
    virtual void ReferenceVirtual197();
    virtual void ReferenceVirtual198();
    virtual void ReferenceVirtual199();
    virtual void ReferenceVirtual200();
    virtual void ReferenceVirtual201();
    virtual void ReferenceVirtual202();
    virtual void ReferenceVirtual203();
    virtual void ReferenceVirtual204();
    virtual void ReferenceVirtual205();
    virtual void ReferenceVirtual206();
    virtual void UpdateImpl(float afDelta);
    virtual void ProjectileVirtual208();
    virtual void ProjectileVirtual209();
    virtual void ProjectileVirtual210();
    virtual void ProjectileVirtual211();
    virtual void ProjectileVirtual212();
    virtual void ProjectileVirtual213();
    virtual void ProjectileVirtual214();
    virtual void ProjectileVirtual215();
    virtual void ProjectileVirtual216();
    virtual void ProjectileVirtual217();
    virtual void ProjectileVirtual218();
    virtual bool RunTargetPick();
    virtual void ProjectileVirtual220();
    virtual void ProjectileVirtual221();
    virtual void ProjectileVirtual222();
    virtual void ProjectileVirtual223();
    virtual void ProjectileVirtual224();
    virtual void ProjectileVirtual225();
    virtual void ProjectileVirtual226();
    virtual void ProjectileVirtual227();
    virtual void ProjectileVirtual228();
    virtual void ProjectileVirtual229();
    virtual void ProjectileVirtual230();
    virtual void ProjectileVirtual231();
    virtual void ProjectileVirtual232();
    virtual bool ShouldUseDesiredTarget();

    BGSProjectile* GetProjectileBase() const;
    static bool ProcessTargetPick(bhkPickData& arPickData, Projectile* apProjectile);
    void RemoveImpacts();
    bool GetFireNodePos(NiPoint3& arPos) const;
    void SetProjectileOrientation(const NiMatrix3& aRot);
    static bool SetOriginAndDirection(ProjectileLaunchData& arLaunchData);
    void Kill();
    bool GetFormFlag(unsigned int auiBit) const { return ((iFormFlags >> auiBit) & 1) != 0; }
    bool GetFlag(unsigned int auiBit) const { return ((uiFlags >> auiBit) & 1) != 0; }
    ImpactData* GetImpacts() const { return static_cast<ImpactData*>(ImpactsA.data); }

protected:
    void GetRotation(NiMatrix3& arRotation, NiAVObject* apFireNode);
    void InitializeFromLaunch(const ProjectileLaunchData& arData);

public:
    BSTArray<ImpactData, BSTArrayHeapAllocator> ImpactsA;
    unsigned char pad_0128[0x8];
    NiTransform kFollowOffset;
    unsigned char pad_0170[0x38];
    ObjectRefHandle hShooter;
    unsigned char pad_01ac[0x1c];
    MagicItem* pSpell;
    unsigned char pad_01d0[0x50];
    float fRange;
    float fAge;
    unsigned char pad_0228[0x38];
    unsigned __int64 uiFlags;
    bool bArtRequested;
    bool bAnimationsLoaded;
};
class BeamProjectile : public Projectile, public BSTEventSink<BSProceduralGeomEvent>, public BSTEventSource<BeamProjectileImpactEvent> {
public:
    virtual void UpdateImpl(float afDelta);

protected:
    void ScaleBeam3D(NiAVObject* ap3D);
    float FindBeamLength(NiAVObject* ap3D);

public:
    ProjectileLaunchData LaunchData;
    bhkCollisionQueryResultHandle hCastResult;
    float fBaseModelLength;
    bool bTransformSet;
    bool bQueueUncull;
    bool bDealtDamage;
};

// src: PC_PDB_2019 0x140fa4490
void BeamProjectile::UpdateImpl(float)
{
    if (GetFormFlag(5))
        return;
    NiAVObject* p3D = Get3D();
    BGSProjectile* pProjBase = GetProjectileBase();
    if (bTransformSet && bQueueUncull) {
        bQueueUncull = false;
        p3D->SetAppCulled(false);
    }
    if (hCastResult.ullData != ~0ull) {
        bhkCollisionQueryResult result;
        bhkCollisionQueryRequest originalReq;
        bhkCollisionQuery::ResultsState eState = bhkCollisionQuery::GetResults(hCastResult, result, &originalReq);
        if (eState == bhkCollisionQuery::kResultsReady) {
            bhkWorld* pWorld = pParentCell ? pParentCell->GetHavokWorld() : 0;
            bool bHasHit = result.HasHit();
            bhkPickData pd(originalReq, pWorld);
            if (bHasHit) {
                hknpAllHitsCollector tempCollector;
                result.FillCollector(tempCollector);
                tempCollector.sortHits();
                pd.SetCollector(&tempCollector);
                ProcessTargetPick(pd, this);
            } else {
                RemoveImpacts();
            }
            hCastResult.ullData = ~0ull;
        } else if (eState == bhkCollisionQuery::kResultsLost) {
            RunTargetPick();
        }
    } else if (p3D && GetFormFlag(3) && (!bTransformSet || pProjBase->GetFlag(12))) {
        ObjectRefSmartPointer spshooter(hShooter);
        Actor* pShooterActor = spshooter ? (spshooter->cFormType == 0x41 ? static_cast<Actor*>(spshooter.m_pObject) : 0) : 0;
        NiPoint3 translate = NiPoint3_ZERO;
        NiMatrix3 rotate;
        rotate.MakeIdentity();
        GetRotation(rotate, 0);
        if (GetFlag(29)) {
            translate = data.Location;
        } else {
            bool bFireNode = GetFireNodePos(translate);
            if (bFireNode) {
                if (ImpactsA.size != 0)
                    fRange = (GetImpacts()[0].kLocation - translate).Length();
            } else if (spshooter) {
                translate = spshooter->data.Location;
            }
            if (ShouldUseDesiredTarget() ||
                (pSpell && pShooterActor && pShooterActor->pRace && pShooterActor->pRace->GetFlag(0x10000) && bFireNode))
                SetProjectileOrientation(rotate);
        }
        if (pShooterActor && !GetFlag(29)) {
            if (pProjBase->GetFlag(12)) {
                if (ImpactsA.size == 0) {
                    rotate.FromEulerAnglesZXY(spshooter->data.Angle.z, spshooter->data.Angle.x, 0.0f);
                } else {
                    AlignedPoint impactOffset(GetImpacts()[0].kLocation - kFollowOffset.m_Translate);
                    SimdRow localOffset(impactOffset * kFollowOffset.m_Rotate);
                    NiMatrix3 shooterRot;
                    shooterRot.FromEulerAnglesZXY(spshooter->data.Angle.z, spshooter->data.Angle.x, 0.0f);
                    AlignedPoint newImpactPos = spshooter->data.Location + AlignedPoint(localOffset * shooterRot);
                    MovementUtils::ComputeRotationFromDirection(newImpactPos - AlignedPoint(translate), rotate);
                }
            } else if (ImpactsA.size != 0) {
                NiPoint3 direction = GetImpacts()[0].kLocation - translate;
                MovementUtils::ComputeRotationFromDirection(direction, rotate);
                SetProjectileOrientation(rotate);
            } else {
                rotate.FromEulerAnglesZYX(data.Angle.z, 0.0f, data.Angle.x);
            }
        } else {
            rotate = rotate * kFollowOffset.m_Rotate;
            SetProjectileOrientation(rotate);
        }
        p3D->m_kLocal.m_Rotate = rotate;
        p3D->m_kLocal.m_Translate = translate;
        ScaleBeam3D(p3D);
        TESObjectREFR_SetLocationOnReference(this, translate);
        if (pProjBase->GetFlag(12) && LaunchData.pProjectileBase) {
            SetOriginAndDirection(LaunchData);
            InitializeFromLaunch(LaunchData);
            RunTargetPick();
        }
        bTransformSet = true;
        bQueueUncull = true;
    }
    if (p3D) {
        float fBeamLength = FindBeamLength(p3D);
        if (fBeamLength > 0.0f) {
            ScaleBeamUtil::UpdateGeometryBoundFunc boundUpdate;
            boundUpdate.fScale = fRange / fBeamLength;
            BSVisit::TraverseScenegraphGeometries(p3D, boundUpdate);
        }
    }
    if (fAge > pProjBase->Data.fLifetime)
        Kill();
}
