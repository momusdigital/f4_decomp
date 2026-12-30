// Functions of game/ai/combat/FlameProjectile in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <math.h>
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "shared/HandleManager.h"
#include "types/NiRTTI.h"

// @f4 0x140fb6f60  game/ai/combat/FlameProjectile.cpp:335
namespace ns_FlameProjectile_FindFlameConeAngle {

extern NiRTTI BSStripParticleSystem_ms_RTTI;
extern NiRTTI NiPSysEmitter_ms_RTTI;

class NiNode;

class NiObject {
public:
	virtual void v00();
	virtual void DeleteThis();
	virtual const NiRTTI* GetRTTI() const;
	virtual void v18();
	virtual NiNode* IsNode();

	bool IsKindOf(const NiRTTI* apRTTI) const
	{
		for (const NiRTTI* pkRTTI = GetRTTI(); pkRTTI; pkRTTI = pkRTTI->m_pkBaseRTTI) {
			if (pkRTTI == apRTTI)
				return true;
		}
		return false;
	}
};

class NiPSysModifier : public NiObject {
public:
	void* unk08;
	void* m_kName_pData;
	void* unk18;
	void* m_pkTarget;
	void* unk28;
	void* unk30;
	void* unk38;
	float fDeclination;
};

template <class T> struct NiTListItem {
	NiTListItem* m_pkNext;
	NiTListItem* m_pkPrev;
	T m_element;
};

template <class T> class NiTPointerList {
public:
	NiTListItem<T>* m_pkHead;
	NiTListItem<T>* m_pkTail;
	uint32_t m_uiCount;

	NiTListItem<T>* GetHeadPos() const { return m_pkHead; }
	const T& GetNext(NiTListItem<T>*& arPos) const
	{
		const T& element = arPos->m_element;
		arPos = arPos->m_pkNext;
		return element;
	}
	T GetAt(uint32_t auiIndex) const;
};

class NiAVObject : public NiObject {
public:
};

class NiParticleSystem : public NiAVObject {
public:
	char unk008[0x168];
	NiTPointerList<NiPSysModifier*> m_kModifierList;
};

class NiNode : public NiAVObject {
public:
	char unk008[0x120];
	NiAVObject** m_pBase;
	uint16_t m_usCapacity;
	uint16_t m_usSize;

	uint16_t GetArrayCount() const { return m_usSize; }
	NiAVObject* GetAt(uint32_t auiIndex) const { return m_pBase[auiIndex]; }
};

template <class T> inline T NiTPointerList<T>::GetAt(uint32_t auiIndex) const
{
	uint32_t i = 0;
	NiTListItem<T>* pos = GetHeadPos();
	while (pos) {
		T element = GetNext(pos);
		if (i++ == auiIndex)
			return element;
	}
	return 0;
}

class FlameProjectile {
public:
	static float FindFlameConeAngle(NiAVObject* apObject);
};

// src: PC_PDB_2019 0x140fb6f60
float FlameProjectile::FindFlameConeAngle(NiAVObject* apObject)
{
	float fAngle = 0.0f;
	if (apObject) {
		if (apObject->IsKindOf(&BSStripParticleSystem_ms_RTTI)) {
			NiParticleSystem* pSystem = (NiParticleSystem*)apObject;
			for (uint32_t i = 0; fAngle == 0.0f && i < pSystem->m_kModifierList.m_uiCount; ++i) {
				NiPSysModifier* pModifier = pSystem->m_kModifierList.GetAt(i);
				if (pModifier && pModifier->IsKindOf(&NiPSysEmitter_ms_RTTI))
					fAngle = pModifier->fDeclination;
			}
		}
		NiNode* pNode = apObject->IsNode();
		if (pNode) {
			for (uint32_t i = 0; i < pNode->GetArrayCount(); ++i) {
				float fChild = FindFlameConeAngle(pNode->GetAt(i));
				if (fChild > fAngle)
					fAngle = fChild;
			}
		}
	}
	return fAngle;
}
}   // namespace ns_FlameProjectile_FindFlameConeAngle

// @f4 0x140fb7850  game/ai/combat/FlameProjectile.cpp:208
#pragma push_macro("g_vectorfConstants")
#pragma push_macro("hkSse_floatTwo")
namespace ns_FlameProjectile_RunTargetPick {
#define g_vectorfConstants g_vectorfConstants_2
#define hkSse_floatTwo hkMath_hkSse_floatTwo

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    __forceinline void setEndPoints(const hkVector4f& start, const hkVector4f& end, const hkSimdFloat32& fraction) {
        hkVector4f delta;
        delta.setSub(end, start);
        setDirection(delta, fraction, this);
        m_origin = start;
    }
    static __forceinline void setDirection(const hkVector4f& direction, const hkSimdFloat32& fraction, hkcdRay* __restrict ray) {
        hkVector4f dir;
        dir.setXYZ_W(direction, fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        ray->m_direction = dir;
        ray->m_invDirection = inv;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData()
        : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0), m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter*> m_filter;
    hknpQueryFilterData m_filterData;
    hkUint8 m_levelOfDetail;
    hknpCollisionQuery() {
        m_filter = 0;
        m_levelOfDetail = 0;
    }
};
struct hknpRayCastQuery : hknpCollisionQuery {
    hkcdRay m_ray;
    unsigned m_flags;
    hknpRayCastQuery() { m_flags = 0; }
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
    virtual void addHit(const hknpCollisionResult&) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;
    unsigned m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
class hknpAllHitsCollector : public hknpCollisionQueryCollector {
public:
    void addHit(const hknpCollisionResult&);
    bool hasHit() const;
    int getNumHits() const;
    const hknpCollisionResult* getHits() const;
    hkInplaceArray<hknpCollisionResult, 10> m_hits;

    __forceinline hknpAllHitsCollector() { reset(); }
    ~hknpAllHitsCollector() throw() { reset(); }
    void reset() {
        m_hits.clear();
        m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>();
    }
};

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() {}
    NiPoint3(float a, float b, float c) : x(a), y(b), z(c) {}
    NiPoint3(const NiPoint3& p) : x(p.x), y(p.y), z(p.z) {}
    NiPoint3& operator=(const NiPoint3& p) {
        x = p.x;
        y = p.y;
        z = p.z;
        return *this;
    }
    NiPoint3 operator-(const NiPoint3& p) const { return NiPoint3(x - p.x, y - p.y, z - p.z); }
    NiPoint3 operator+(const NiPoint3& p) const { return NiPoint3(x + p.x, y + p.y, z + p.z); }
    NiPoint3 operator*(float f) const { return NiPoint3(x * f, y * f, z * f); }
    NiPoint3& operator-=(const NiPoint3& p) {
        x -= p.x;
        y -= p.y;
        z -= p.z;
        return *this;
    }
    float Length() const { return sqrtf(x * x + y * y + z * z); }
};
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    float w;
};

class CFilter {
public:
    CFilter() {}
    explicit CFilter(unsigned v) : value(v) {}
    unsigned short GetGroup() const { return static_cast<unsigned short>(value >> 16); }
    void SetGroup(unsigned short g) { value = (static_cast<unsigned>(g) << 16) | (value & 0xffff); }
    unsigned value;
};

extern float fBS2HkScaleSC_FlameProjectile;

class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<hkReferencedObject> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector* pnpCollector;
    unsigned eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;

    bhkPickData() : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true), AllowFailedPicks(true), bPickFailed(false) {}
    ~bhkPickData() throw() {}
    void SetStartEnd(const NiPoint3& arStart, const NiPoint3& arEnd) {
        hkVector4f end;
        end(0) = arEnd.x * fBS2HkScaleSC_FlameProjectile;
        end(1) = arEnd.y * fBS2HkScaleSC_FlameProjectile;
        end(2) = arEnd.z * fBS2HkScaleSC_FlameProjectile;
        end(3) = 0;
        hkVector4f start;
        start(0) = arStart.x * fBS2HkScaleSC_FlameProjectile;
        start(1) = arStart.y * fBS2HkScaleSC_FlameProjectile;
        start(2) = arStart.z * fBS2HkScaleSC_FlameProjectile;
        start(3) = 0;
        npCastQuery.m_ray.setEndPoints(start, end, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void SetFilter(CFilter aFilter) { npCastQuery.m_filterData.m_collisionFilterInfo = aFilter.value; }
    void SetCollector(hknpAllHitsCollector* apCollector) {
        pnpCollector = apCollector;
        eCollectorType = 0;
    }
    float GetHitFraction() const throw();
};

class TESObjectCELL;
class bhkWorld;
class BGSProjectile {
public:
    char pad00[0xcc];
    float fRange;
};
class IAnimationGraphManagerHolder {
public:
    void* vtable;
};
class TESFileArray;
class TESForm {
public:
    virtual ~TESForm();
    TESFileArray* sourceFiles;
    unsigned formFlags;
    unsigned formID;
    unsigned short inGameFormFlags;
    unsigned char formType;
};
class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    void IncRefCount() throw() { _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    void DecRefCount() throw() {
        if ((_InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned uiRefCount;
};
class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    Actor* AsActor() { return formType == 0x41 ? reinterpret_cast<Actor*>(this) : 0; }
};
class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const throw();
};
template <class T>
class NiPointer {
public:
    NiPointer() : m_pObject(0) {}
    ~NiPointer() throw() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer& operator=(T* apObject) throw() {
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
    T* operator->() const { return m_pObject; }
    operator T*() const { return m_pObject; }
    T* m_pObject;
};
template <int I, int J>
class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& aRhs) : iBits(aRhs.iBits) {}
    unsigned iBits;
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template <class Handle>
class BSPointerHandleManager {
public:
    struct Entry {
        unsigned iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager>
class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >& aHandle, NiPointer<T>& spSmartPointerOut) throw()
{
    const unsigned iBits = aHandle.iBits;
    if (iBits) {
        const unsigned iIndex = iBits & 0x1fffff;
        const unsigned iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T*>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge
            || (spSmartPointerOut.m_pObject->uiRefCount >> 11) != iIndex) {
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

class Projectile {
public:
    virtual ~Projectile();
    char pad08[0x40];
    IAnimationGraphManagerHolder animHolder;
    char pad50[0x68];
    TESObjectCELL* pParentCell;
    NiPoint3A angle;
    NiPoint3A location;
    char padE0[0xc8];
    ObjectRefHandle hShooter;
    char pad1ac[0x74];
    float fRange;
    char pad224[0x30];
    float fDistanceMoved;
    char pad258[0x18];

protected:
    virtual bool RunTargetPick();
};
class FlameProjectile : public Projectile {
public:
    float fExpirationTimer;
    float fConeAngle;

protected:
    virtual bool RunTargetPick();
};

extern bhkWorld* TESObjectCELL_GetbhkWorld(const TESObjectCELL*) throw();
extern void MovementUtils_ComputeDirectionFromEulerAngles(const NiPoint3&, NiPoint3&) throw();
extern int Projectile_GetCollisionLayer(const Projectile*) throw();
extern float BSRandom_FloatTwoPi() throw();
extern BGSProjectile* Projectile_GetProjectileBase(const Projectile*) throw();
extern void Projectile_GetConeEndpoints(NiPoint3*, int, const NiPoint3&, float, float, float, float, float) throw();
extern bool bhkWorld_PickObject(bhkWorld*, bhkPickData&) throw();
extern bool Projectile_ProcessTargetPick(bhkPickData&, Projectile*) throw();
extern float bhkPickData_GetHitFraction_bhkWorld(const bhkPickData*) throw();
extern bool IAnimationGraphManagerHolder_SetGraphVariable_float(IAnimationGraphManagerHolder*, const BSFixedString&, float) throw();
extern BSFixedString FixedStrings_strFlameProjectileLength;

// src: PC_PDB_2019 0x140fb7850
bool FlameProjectile::RunTargetPick()
{
    bhkWorld* pWorld = pParentCell ? TESObjectCELL_GetbhkWorld(pParentCell) : 0;
    if (!pWorld)
        return false;

    NiPoint3 pickPoints[4];
    bool bResult = false;
    bhkPickData pd;
    NiPoint3 origin = location;
    NiPoint3 direction;
    NiPointer<TESObjectREFR> spshooter;
    BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(ObjectRefHandle(hShooter), spshooter);
    Actor* pActor = spshooter ? spshooter->AsActor() : 0;
    MovementUtils_ComputeDirectionFromEulerAngles(angle, direction);
    if (pActor)
        origin -= direction * 64.0f;

    CFilter filter(Projectile_GetCollisionLayer(this) | 0x60000);
    if (pActor)
        filter.SetGroup(pActor->GetCollisionFilter().GetGroup());

    Projectile_GetConeEndpoints(pickPoints, 3, origin, angle.z, angle.x, fConeAngle, Projectile_GetProjectileBase(this)->fRange, BSRandom_FloatTwoPi());
    float fMaxRange = fRange;
    pickPoints[3] = origin + direction * (fMaxRange - fDistanceMoved);
    pd.SetFilter(filter);
    float fClosest = fMaxRange;
    for (unsigned i = 0; i < 4; ++i) {
        pd.SetStartEnd(origin, pickPoints[i]);
        hknpAllHitsCollector collector;
        pd.SetCollector(&collector);
        if (bhkWorld_PickObject(pWorld, pd) && Projectile_ProcessTargetPick(pd, this)) {
            bResult = true;
            float fDistance = bhkPickData_GetHitFraction_bhkWorld(&pd) * (pickPoints[i] - origin).Length();
            if (fClosest >= fDistance)
                fClosest = fDistance;
        }
    }
    if (fMaxRange > 0.0f)
        IAnimationGraphManagerHolder_SetGraphVariable_float(&animHolder, FixedStrings_strFlameProjectileLength, fClosest / fMaxRange);
    return bResult;
}
}   // namespace ns_FlameProjectile_RunTargetPick
#pragma pop_macro("g_vectorfConstants")
#pragma pop_macro("hkSse_floatTwo")
