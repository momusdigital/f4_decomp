#include "f4_common.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "BSPointerHandle.h"
#include "Setting.h"
#include "hkPlanarPrelude.h"
#include <intrin.h>
#include "shared/HandleManager.h"
#include "NiPointer.h"
#include "types/VatsEffectTarget.h"
#include "types/TESObjectCELL.h"

// src: PDB 1.10.155 (namespace, class, struct, enumeration, member, method and parameter names, the
// layouts of the stand-in types; untouched ranges are gaps named by their offset)

// src: PDB 1.10.155 (enumeration BSContainer::ForEachResult)
namespace BSContainer
{
 enum ForEachResult
 {
 Stop = 0,
 Continue = 1,
 SkipChildren = 2
 };
}

class bhkWorld;
class hknpBSWorld;
struct hknpBodyId;


// src: PDB 1.10.155 (the handle manager, with its nested Entry: IsValid, QAge, IsInUse, the entry bits and the pointer)
template <class TUntyped>
class BSPointerHandleManager
{
public:
 class Entry
 {
 public:
  bool IsValid(unsigned int uiAge) const { return IsInUse() && QAge() == uiAge; }
  unsigned int QAge() const { return iHandleEntryBits & 0x3e00000; }
  unsigned int IsInUse() const { return iHandleEntryBits & 0x4000000; }

  unsigned int iHandleEntryBits;
  NiPointer<BSHandleRefObject> spPointer;
 };
};

// BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::HandleEntries (src: PDB 1.10.155), read through its placeholder.
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];

// src: PDB 1.10.155 (the handle manager's interface: GetSmartPointer, both overloads)
template <class T, class TManager>
class BSPointerHandleManagerInterface
{
public:
 static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& aHandle, NiPointer<T>& spSmartPointerOut)
 {
 if (aHandle.iBits)
 {
 const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
 const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
 const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
 spSmartPointerOut = (static_cast<BSHandleRefObject*>(rEntry.spPointer));
 if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
 spSmartPointerOut = 0;
 }
 else
 {
 spSmartPointerOut = 0;
 }
 return spSmartPointerOut != 0;
 }

 static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5>>& aHandle, NiPointer<T>& spSmartPointerOut)
 {
 if (aHandle.iBits)
 {
 const unsigned int uiEntryIndex = aHandle.iBits & 0x1fffff;
 const unsigned int uiEntryAge = aHandle.iBits & 0x3e00000;
 const BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry& rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[uiEntryIndex];
 spSmartPointerOut = static_cast<T*>(static_cast<BSHandleRefObject*>(rEntry.spPointer));
 if (!rEntry.IsValid(uiEntryAge) || (spSmartPointerOut->m_uiRefCount >> 11) != uiEntryIndex)
 {
 aHandle.iBits = 0;
 spSmartPointerOut = 0;
 }
 }
 else
 {
 spSmartPointerOut = 0;
 }
 return spSmartPointerOut != 0;
 }
};

// src: PDB 1.10.155 (base and the constructor from a handle)
template <class TInterface>
class BSPointerHandleSmartPointer : public NiPointer<TESObjectREFR>
{
public:
 BSPointerHandleSmartPointer(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>& arHandle)
 {
 TInterface::GetSmartPointer(arHandle, *this);
 }
};

// src: PDB 1.10.155 (struct hknpMaterialId, presets)
struct hknpMaterialId : public hkHandle<hkUint16, 0xffff, struct hknpMaterialIdBaseDiscriminant>
{
 enum Preset
 {
 INVALID = 0xffff,
 PRESET_DEFAULT = 0
 };

 hknpMaterialId() {}
 hknpMaterialId(Preset aePreset) : hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (struct hknpBodyId, presets)
struct hknpBodyId : public hkHandle<hkUint32, 0x7fffffff, struct hknpBodyIdBaseDiscriminant>
{
 enum Preset
 {
 INVALID = 0x7fffffff,
 PRESET_WORLD = 0
 };

 hknpBodyId() {}
 hknpBodyId(Preset aePreset) : hkHandle<hkUint32, 0x7fffffff, hknpBodyIdBaseDiscriminant>(aePreset) {}
};

// src: PDB 1.10.155 (struct hknpCollisionQueryType and its enumeration)
struct hknpCollisionQueryType
{
 enum Enum
 {
 UNDEFINED = 0
 };
};

// src: PDB 1.10.155 (struct hknpCollisionResult: its nested BodyInfo, the members in their order and
// the size 0x60, and its constructor and clear)
struct hknpCollisionResult
{
 struct BodyInfo
 {
 hknpBodyId m_bodyId;
 hknpMaterialId m_shapeMaterialId;
 hkPadSpu<hkUint32> m_shapeKey;
 hkPadSpu<hkUint32> m_shapeCollisionFilterInfo;
 hkPadSpu<hkUint64> m_shapeUserData;
 };

 hknpCollisionResult() { clear(); }

 void clear()
 {
 m_queryType = hknpCollisionQueryType::UNDEFINED;
 m_position.setZero();
 m_normal.setZero();
 m_hitResult = 0;
 m_fraction = 3.40282e38f;
 m_queryBodyInfo.m_bodyId = hknpBodyId::INVALID;
 m_queryBodyInfo.m_shapeKey = 0xffffffff;
 m_queryBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
 m_queryBodyInfo.m_shapeCollisionFilterInfo = 0;
 m_queryBodyInfo.m_shapeUserData = 0;
 m_hitBodyInfo.m_bodyId = hknpBodyId::INVALID;
 m_hitBodyInfo.m_shapeKey = 0xffffffff;
 m_hitBodyInfo.m_shapeMaterialId = hknpMaterialId::INVALID;
 m_hitBodyInfo.m_shapeCollisionFilterInfo = 0;
 m_hitBodyInfo.m_shapeUserData = 0;
 }

 hkVector4 m_position;
 hkVector4 m_normal;
 hkPadSpu<hkReal> m_fraction;
 BodyInfo m_queryBodyInfo;
 BodyInfo m_hitBodyInfo;
 hknpCollisionQueryType::Enum m_queryType;
 hkPadSpu<hkUint32> m_hitResult;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpCollisionQueryCollector.h
class hknpCollisionQueryCollector : public hkBaseObject
{
public:
 __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
 __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpCollisionQueryCollector)); } }
 __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
 __forceinline void __cdecl operator delete(void*, void*) {}

 hknpCollisionQueryCollector() : m_hints(0) { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); }
 virtual ~hknpCollisionQueryCollector() {}
 virtual void reset() = 0;
 virtual void addHit(const hknpCollisionResult& hit) = 0;
 virtual bool hasHit() const = 0;
 virtual int getNumHits() const = 0;
 virtual const hknpCollisionResult* getHits() const = 0;

 int m_hints;
 hkSimdFloat32 m_earlyOutThreshold;
};

// src: Havok 2014.1.0 SDK, Physics/Physics/Collide/Query/Collector/hknpAllHitsCollector.h (+ .inl: the
// forced-inline constructor and destructor, both call reset())
class hknpAllHitsCollector : public hknpCollisionQueryCollector
{
public:
 __forceinline void __cdecl operator delete(void* p, hk_size_t) { if (p) { hkMemoryRouter::getInstance().heap().blockFree(p, sizeof(hknpAllHitsCollector)); } }
 __forceinline void* __cdecl operator new(hk_size_t nbytes) { return hkMemoryRouter::getInstance().heap().blockAlloc(static_cast<int>(nbytes)); }
 __forceinline void* __cdecl operator new(hk_size_t, void* p) { return p; }
 __forceinline void __cdecl operator delete(void*, void*) {}

 __forceinline hknpAllHitsCollector() { reset(); }
 __forceinline ~hknpAllHitsCollector() { reset(); }

 virtual void reset() { m_earlyOutThreshold = hkSimdFloat32::getConstant<HK_QUADREAL_HIGH>(); m_hits.clear(); }
 virtual void addHit(const hknpCollisionResult& hit);
 virtual bool hasHit() const;
 virtual int getNumHits() const;
 virtual const hknpCollisionResult* getHits() const;

 hkInplaceArray<hknpCollisionResult, 10, hkContainerHeapAllocator> m_hits;
};

// src: PDB 1.10.155 (enum bhkCollisionQueryType)
enum bhkCollisionQueryType
{
 QT_RAYCAST = 0,
 QT_SHAPECAST = 1,
 QT_CLOSEST_POINTS = 2,
 QT_INVALID = 7,
 QT_MAX = 7
};

// src: PDB 1.10.155 (struct bhkCollisionQueryResultHandle: the member, the size 0x8, IsValid and Invalidate)
struct bhkCollisionQueryResultHandle
{
 bool IsValid() const { return ullData != 0xffffffffffffffffULL; }
 void Invalidate() { ullData = 0xffffffffffffffffULL; }

 unsigned __int64 ullData;
};

class bhkCollisionQueryRequest;

// src: PDB 1.10.155 (struct bhkCollisionQueryResult: the members in their order, the size 0x10, and
// its constructor, HasHit and FillCollector)
struct bhkCollisionQueryResult
{
 bhkCollisionQueryResult() : pCollisionResultA(0), uiResultSize(0), eQueryType(QT_INVALID) {}

 bool HasHit() const;
 bool FillCollector(hknpAllHitsCollector& arCollector) const;

 const hknpCollisionResult* pCollisionResultA;
 unsigned int uiResultSize;
 bhkCollisionQueryType eQueryType;
};

// src: PDB 1.10.155 (namespace bhkCollisionQuery and its ResultsState enumeration, GetResults)
namespace bhkCollisionQuery
{
 enum ResultsState
 {
 RS_INVALID = 0,
 RS_READY = 1,
 RS_PENDING = 2,
 RS_EXPIRED = 3
 };

 ResultsState GetResults(const bhkCollisionQueryResultHandle& arHandle, bhkCollisionQueryResult& arResult, bhkCollisionQueryRequest* apRequest);
}

// TESObjectREFR comes from the kit header (its parent-cell member at its offset).


// src: PDB 1.10.155 (class bhkWorld: the world pointer at its offset and the size)
class bhkWorld
{
public:
 unsigned char unknown000[0x60];
 hknpBSWorld* spWorldNP;
 unsigned char unknown068[0x118];
};

// src: PDB 1.10.155 (namespace TESHavokUtilities, FindBodyIdRef)
namespace TESHavokUtilities
{
 TESObjectREFR* FindBodyIdRef(const hknpBSWorld& arWorld, hknpBodyId ahBodyId);
}

namespace BSGraphics
{
 class OcclusionQuery;
}


// src: PDB 1.10.155 (the intrusive-reference policy for the smart pointer)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PDB 1.10.155 (class template BSTSmartPointer: its member, the size 0x8, and GetPtr)
template <class T, template <class> class TPolicy>
class BSTSmartPointer
{
public:
 T* GetPtr() const { return pPtr; }

 T* pPtr;
};

extern SettingT<INISettingCollection> fVATSPotentialTargetRaycastDist;
extern const float real_3dcccccd; // 0.1f

// src: PDB 1.10.155 (struct VATSMenuPrivate::PotentialVATSTarget: its members in their order and
// the size 0x20)
namespace VATSMenuPrivate
{
 // src: PDB 1.10.155 (the potential target: its members in their order)
 struct PotentialVATSTarget
 {
 BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > hTarget;
 unsigned char unknown004[4];
 bhkCollisionQueryResultHandle hRaycast;
 BSTSmartPointer<VatsEffectTarget, BSTSmartPointerIntrusiveRefCount> spOcclusionTarget;
 float fDistance;
 bool bVisible;
 };
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator),
// because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda of ProcessPotentialTargets: its constructor, its capture in their order and its
// call operator; the target is its call operator, defined outside)
class lambda_cd0547c1bc9745af8465ac55c6ce5a3b
{
public:
 lambda_cd0547c1bc9745af8465ac55c6ce5a3b(bool& abpendingVisibilityCheck) : bpendingVisibilityCheck(abpendingVisibilityCheck) {}

 BSContainer::ForEachResult operator()(VATSMenuPrivate::PotentialVATSTarget& arTarget) const;

 bool& bpendingVisibilityCheck;
};

// src: PDB 1.10.155 (the lambda's call operator, its capture and its parameter)
BSContainer::ForEachResult lambda_cd0547c1bc9745af8465ac55c6ce5a3b::operator()(VATSMenuPrivate::PotentialVATSTarget& arTarget) const
{
 if (!arTarget.bVisible)
 {
 VatsEffectTarget* pOcclusionTarget = arTarget.spOcclusionTarget.GetPtr();
 if (pOcclusionTarget)
 {
 unsigned int uiTotalPixels = pOcclusionTarget->QueryResults[1]; // Q14: the total pixel count, kept for the bytes (the PDB lists no such local); 753 B with them (exact), 753 B without them with 332 bytes differing
 unsigned int uiVisiblePixels = pOcclusionTarget->QueryResults[0]; // Q14: the visible pixel count, kept for the bytes (the PDB lists no such local); 753 B with them (exact), 753 B without them with 332 bytes differing
 if (uiTotalPixels - 1 > 0xfffffffd || uiVisiblePixels - 1 > 0xfffffffd)
 {
 bpendingVisibilityCheck = bpendingVisibilityCheck || pOcclusionTarget->OcclusionQueries[0] || pOcclusionTarget->OcclusionQueries[1];
 }
 else
 {
 arTarget.bVisible = (float)uiTotalPixels > (float)uiVisiblePixels * real_3dcccccd ;
 }
 }
 }

 bool bBeyondRaycastDistance = !(fVATSPotentialTargetRaycastDist.uValue.f >= arTarget.fDistance); // Q14: the beyond-distance flag, kept for the bytes (the PDB lists no such local); 753 B with it (exact), 767 B without it with 653 bytes differing
 if (!arTarget.bVisible || bBeyondRaycastDistance)
 {
 if (arTarget.hRaycast.IsValid())
 {
 BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > sptarget(arTarget.hTarget);
 bhkCollisionQueryResult result;
 bhkCollisionQuery::ResultsState eState = bhkCollisionQuery::GetResults(arTarget.hRaycast, result, 0);
 TESObjectREFR* pTargetRef = sptarget; // the resolved target, read again after the calls; a plain local: 753 B with it and 753 B without it, identical
 if (eState == bhkCollisionQuery::RS_READY)
 {
 bool bVisible = pTargetRef != 0 ; // Q14: the visibility, kept for the bytes (the PDB lists no such local); 753 B with it (exact), 749 B without it with 639 bytes differing
 if (pTargetRef && result.HasHit())
 {
 hknpAllHitsCollector tempRayCollector;
 result.FillCollector(tempRayCollector);
 if (pTargetRef->pParentCell)
 {
 bhkWorld* pWorld = pTargetRef->pParentCell->GetbhkWorld();
 if (pWorld && pWorld->spWorldNP)
 {
 bVisible = pTargetRef == TESHavokUtilities::FindBodyIdRef(
 *pWorld->spWorldNP, tempRayCollector.m_hits[0].m_hitBodyInfo.m_bodyId);
 if (!bVisible && bBeyondRaycastDistance)
 bpendingVisibilityCheck = false;
 }
 }
 }
 arTarget.bVisible = bVisible;
 arTarget.hRaycast.Invalidate();
 }
 else if (eState == bhkCollisionQuery::RS_PENDING)
 {
 bpendingVisibilityCheck = true;
 }
 }
 }

 return BSContainer::Continue;
}
