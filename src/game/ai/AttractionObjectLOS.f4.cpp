// Functions of game/ai/AttractionObjectLOS in the original source (src: PDB 1.10.155).
#define NIPOINT3_SPECIAL_MEMBERS
#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "Setting.h"
#include "TESForm.h"
#include <intrin.h>
#include "BSPointerHandle.h"
#include "shared/AlwaysMatchFunctor.h"
#include "shared/HandleManager.h"
#include "types/hknpBodyIdBaseDiscriminant.h"
#include "types/hknpMaterialIdBaseDiscriminant.h"

// @f4 0x140835460  game/ai/AttractionObjectLOS.cpp:147
#pragma push_macro("NIPOINT3_SPECIAL_MEMBERS")
namespace ns_AttractionObjectLOSManager_ProcessAttractionObjectLOSQueue {
#define NIPOINT3_SPECIAL_MEMBERS

extern "C" __declspec(dllimport) unsigned long __stdcall GetCurrentThreadId();
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

struct hkcdRay {
    hkVector4f m_origin, m_direction, m_invDirection;
    void setEndPoints(hkVector4f start, hkVector4f end, hkSimdFloat32 fraction) {
        hkVector4f delta;
        delta.setSub(end, start);
        setOriginDirection(start, delta, fraction);
    }
    void setOriginDirection(const hkVector4f &start, const hkVector4f &direction, const hkSimdFloat32 &fraction) {
        hkVector4f dir;
        dir.setXYZ_W(direction, fraction);
        dir.zeroIfTrue(dir.equalZero());
        hkVector4f inv;
        inv.setReciprocal<HK_ACC_23_BIT, HK_DIV_SET_MAX>(dir);
        inv.setInt24W(int(dir.greaterEqualZero().getMask<hkVector4ComparisonMask::MASK_XYZ>()));
        m_direction = dir;
        m_invDirection = inv;
        m_origin = start;
    }
};
class hknpCollisionFilter;
struct hknpQueryFilterData {
    hkHandle<unsigned short, 0xffff, struct MaterialTag> m_materialId;
    hkPadSpu<unsigned> m_collisionFilterInfo;
    hkPadSpu<hkUlong> m_userData;
    hknpQueryFilterData()
        : m_materialId(hkHandle<unsigned short, 0xffff, struct MaterialTag>::invalid()), m_collisionFilterInfo(0),
          m_userData(0) {}
};
struct hknpCollisionQuery {
    hkPadSpu<hknpCollisionFilter *> m_filter;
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
struct hknpCollisionQueryCollector {
    const void *const *vftable;
    int m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};
struct hknpClosestHitCollector : hknpCollisionQueryCollector {
    hknpCollisionResult m_hit;
    hkBool m_hasHit;
};

class CFilter {
public:
    unsigned int uiFilter;
    CFilter() : uiFilter(0) {}
    CFilter(const CFilter &arFilter) : uiFilter(arFilter.uiFilter) {}
    void SetCollisionLayerOnly(unsigned int aiLayer) { uiFilter = (uiFilter | aiLayer) & (0xffff0000 | aiLayer); }
};
class SpecificItemCollector : public hknpClosestHitCollector {
public:
    CFilter *pFilter;
    SpecificItemCollector(CFilter &arFilter);
};

extern float fBS2HkScaleSC_AttractionObjectLOS;

inline hkVector4f ToHavok(const NiPoint3 &arIn) {
    hkVector4f out;
    out(0) = arIn.x * fBS2HkScaleSC_AttractionObjectLOS;
    out(1) = arIn.y * fBS2HkScaleSC_AttractionObjectLOS;
    out(2) = arIn.z * fBS2HkScaleSC_AttractionObjectLOS;
    out(3) = 0;
    return out;
}
class bhkPickData {
public:
    hknpRayCastQuery npCastQuery;
    hknpRayCastQueryResult npResult;
    hkRefPtr<hkReferencedObject> spCastWorld;
    unsigned __int64 CustomCollideLayers;
    hknpCollisionQueryCollector *pnpCollector;
    unsigned int eCollectorType;
    bool IncrementPickTime, AllowFailedPicks, bPickFailed;

    bhkPickData()
        : CustomCollideLayers(0), pnpCollector(0), eCollectorType(3), IncrementPickTime(true), AllowFailedPicks(true),
          bPickFailed(false) {}
    void SetStartEnd(const hkVector4f &arStart, const hkVector4f &arEnd) {
        npCastQuery.m_ray.setEndPoints(arStart, arEnd, hkSimdFloat32::getConstant<HK_QUADREAL_1>());
    }
    void SetFilter(const CFilter &arFilter) { npCastQuery.m_filterData.m_collisionFilterInfo = arFilter.uiFilter; }
    void SetCollector(SpecificItemCollector *apCollector) {
        pnpCollector = apCollector;
        eCollectorType = 1;
    }
};

class BSHandleRefObject {
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();
    unsigned int uiRefCount;
    void IncRefCount() { _InterlockedIncrement(reinterpret_cast<long *>(&uiRefCount)); }
    void DecRefCount() {
        if ((_InterlockedDecrement(reinterpret_cast<long *>(&uiRefCount)) & 0x3ff) == 0)
            DeleteThis();
    }
    unsigned int QHandleIndex() const { return uiRefCount >> 11; }
};
struct NiBound {
    NiPoint3 center;
    float fRadius;
    NiPoint3 GetCenter() const { return NiPoint3(center.x, center.y, center.z); }
};
class NiAVObject {
public:
    char objectData[0xb0];
    NiBound worldBound;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
    virtual void unresolved_vfunc_74();
    virtual void unresolved_vfunc_75();
    virtual void unresolved_vfunc_76();
    virtual void unresolved_vfunc_77();
    virtual void unresolved_vfunc_78();
    virtual void unresolved_vfunc_79();
    virtual void unresolved_vfunc_80();
    virtual void unresolved_vfunc_81();
    virtual void unresolved_vfunc_82();
    virtual void unresolved_vfunc_83();
    virtual void unresolved_vfunc_84();
    virtual void unresolved_vfunc_85();
    virtual void unresolved_vfunc_86();
    virtual void unresolved_vfunc_87();
    virtual void unresolved_vfunc_88();
    virtual void unresolved_vfunc_89();
    virtual void unresolved_vfunc_90();
    virtual void unresolved_vfunc_91();
    virtual void unresolved_vfunc_92();
    virtual void unresolved_vfunc_93();
    virtual void unresolved_vfunc_94();
    virtual void unresolved_vfunc_95();
    virtual void unresolved_vfunc_96();
    virtual void unresolved_vfunc_97();
    virtual void unresolved_vfunc_98();
    virtual void unresolved_vfunc_99();
    virtual void unresolved_vfunc_100();
    virtual void unresolved_vfunc_101();
    virtual void unresolved_vfunc_102();
    virtual void unresolved_vfunc_103();
    virtual void unresolved_vfunc_104();
    virtual void unresolved_vfunc_105();
    virtual void unresolved_vfunc_106();
    virtual void unresolved_vfunc_107();
    virtual void unresolved_vfunc_108();
    virtual void unresolved_vfunc_109();
    virtual void unresolved_vfunc_110();
    virtual void unresolved_vfunc_111();
    virtual void unresolved_vfunc_112();
    virtual void unresolved_vfunc_113();
    virtual void unresolved_vfunc_114();
    virtual void unresolved_vfunc_115();
    virtual void unresolved_vfunc_116();
    virtual void unresolved_vfunc_117();
    virtual void unresolved_vfunc_118();
    virtual void unresolved_vfunc_119();
    virtual void unresolved_vfunc_120();
    virtual void unresolved_vfunc_121();
    virtual void unresolved_vfunc_122();
    virtual void unresolved_vfunc_123();
    virtual void unresolved_vfunc_124();
    virtual void unresolved_vfunc_125();
    virtual void unresolved_vfunc_126();
    virtual void unresolved_vfunc_127();
    virtual void unresolved_vfunc_128();
    virtual void unresolved_vfunc_129();
    virtual void unresolved_vfunc_130();
    virtual void unresolved_vfunc_131();
    virtual void unresolved_vfunc_132();
    virtual void unresolved_vfunc_133();
    virtual void unresolved_vfunc_134();
    virtual void unresolved_vfunc_135();
    virtual void unresolved_vfunc_136();
    virtual void unresolved_vfunc_137();
    virtual void unresolved_vfunc_138();
    virtual void unresolved_vfunc_139();
    virtual NiAVObject *Get3D() const;
    static TESObjectREFR *FindReferenceFor3D(NiAVObject *apAVObjectIn);
};
enum ACTOR_LOS_LOCATION { ACTOR_LOS_LOCATION_EYE = 1 };
class Actor : public TESObjectREFR {
public:
    virtual void unresolved_vfunc_141();
    virtual void unresolved_vfunc_142();
    virtual void unresolved_vfunc_143();
    virtual void unresolved_vfunc_144();
    virtual void unresolved_vfunc_145();
    virtual void unresolved_vfunc_146();
    virtual void unresolved_vfunc_147();
    virtual void unresolved_vfunc_148();
    virtual void unresolved_vfunc_149();
    virtual void unresolved_vfunc_150();
    virtual void unresolved_vfunc_151();
    virtual void unresolved_vfunc_152();
    virtual void unresolved_vfunc_153();
    virtual void unresolved_vfunc_154();
    virtual void unresolved_vfunc_155();
    virtual void unresolved_vfunc_156();
    virtual void unresolved_vfunc_157();
    virtual void unresolved_vfunc_158();
    virtual void unresolved_vfunc_159();
    virtual void unresolved_vfunc_160();
    virtual void unresolved_vfunc_161();
    virtual void unresolved_vfunc_162();
    virtual void unresolved_vfunc_163();
    virtual void unresolved_vfunc_164();
    virtual void unresolved_vfunc_165();
    virtual void unresolved_vfunc_166();
    virtual void unresolved_vfunc_167();
    virtual void unresolved_vfunc_168();
    virtual void unresolved_vfunc_169();
    virtual void unresolved_vfunc_170();
    virtual void unresolved_vfunc_171();
    virtual void unresolved_vfunc_172();
    virtual void unresolved_vfunc_173();
    virtual void unresolved_vfunc_174();
    virtual void unresolved_vfunc_175();
    virtual void unresolved_vfunc_176();
    virtual void unresolved_vfunc_177();
    virtual void unresolved_vfunc_178();
    virtual void unresolved_vfunc_179();
    virtual void unresolved_vfunc_180();
    virtual void unresolved_vfunc_181();
    virtual void unresolved_vfunc_182();
    virtual void unresolved_vfunc_183();
    virtual void unresolved_vfunc_184();
    virtual void unresolved_vfunc_185();
    virtual void unresolved_vfunc_186();
    virtual void unresolved_vfunc_187();
    virtual void unresolved_vfunc_188();
    virtual void unresolved_vfunc_189();
    virtual void unresolved_vfunc_190();
    virtual void unresolved_vfunc_191();
    virtual void unresolved_vfunc_192();
    virtual void unresolved_vfunc_193();
    virtual void unresolved_vfunc_194();
    virtual void unresolved_vfunc_195();
    virtual void unresolved_vfunc_196();
    virtual void unresolved_vfunc_197();
    virtual void unresolved_vfunc_198();
    virtual void unresolved_vfunc_199();
    virtual void unresolved_vfunc_200();
    virtual void unresolved_vfunc_201();
    virtual void unresolved_vfunc_202();
    virtual void unresolved_vfunc_203();
    virtual void unresolved_vfunc_204();
    virtual void unresolved_vfunc_205();
    virtual void unresolved_vfunc_206();
    virtual void unresolved_vfunc_207();
    virtual void unresolved_vfunc_208();
    virtual void unresolved_vfunc_209();
    virtual void unresolved_vfunc_210();
    virtual void unresolved_vfunc_211();
    virtual void unresolved_vfunc_212();
    virtual void unresolved_vfunc_213();
    virtual void unresolved_vfunc_214();
    virtual void unresolved_vfunc_215();
    virtual void unresolved_vfunc_216();
    virtual void unresolved_vfunc_217();
    virtual void unresolved_vfunc_218();
    virtual void unresolved_vfunc_219();
    virtual void unresolved_vfunc_220();
    virtual void unresolved_vfunc_221();
    virtual void unresolved_vfunc_222();
    virtual void unresolved_vfunc_223();
    virtual void unresolved_vfunc_224();
    virtual void unresolved_vfunc_225();
    virtual void unresolved_vfunc_226();
    virtual void unresolved_vfunc_227();
    virtual void unresolved_vfunc_228();
    virtual void unresolved_vfunc_229();
    virtual void unresolved_vfunc_230();
    virtual void unresolved_vfunc_231();
    virtual void unresolved_vfunc_232();
    virtual void unresolved_vfunc_233();
    virtual void unresolved_vfunc_234();
    virtual void unresolved_vfunc_235();
    virtual void unresolved_vfunc_236();
    virtual void unresolved_vfunc_237();
    virtual void unresolved_vfunc_238();
    virtual void unresolved_vfunc_239();
    virtual void unresolved_vfunc_240();
    virtual void unresolved_vfunc_241();
    virtual void unresolved_vfunc_242();
    virtual void unresolved_vfunc_243();
    virtual void unresolved_vfunc_244();
    virtual void unresolved_vfunc_245();
    virtual void unresolved_vfunc_246();
    virtual void unresolved_vfunc_247();
    virtual void unresolved_vfunc_248();
    virtual void unresolved_vfunc_249();
    virtual void unresolved_vfunc_250();
    virtual void unresolved_vfunc_251();
    virtual void unresolved_vfunc_252();
    virtual void unresolved_vfunc_253();
    virtual void unresolved_vfunc_254();
    virtual void unresolved_vfunc_255();
    virtual void unresolved_vfunc_256();
    virtual void unresolved_vfunc_257();
    virtual void unresolved_vfunc_258();
    virtual void unresolved_vfunc_259();
    virtual void unresolved_vfunc_260();
    virtual void unresolved_vfunc_261();
    virtual void unresolved_vfunc_262();
    virtual void unresolved_vfunc_263();
    virtual void unresolved_vfunc_264();
    virtual void unresolved_vfunc_265();
    virtual void unresolved_vfunc_266();
    virtual void unresolved_vfunc_267();
    virtual void unresolved_vfunc_268();
    virtual void unresolved_vfunc_269();
    virtual void unresolved_vfunc_270();
    virtual void unresolved_vfunc_271();
    virtual void unresolved_vfunc_272();
    virtual void unresolved_vfunc_273();
    virtual void unresolved_vfunc_274();
    virtual NiPoint3 CalculateLOSLocation(ACTOR_LOS_LOCATION aeLocation) const;
    CFilter GetCollisionFilter() const;
};
class TES {
public:
    NiAVObject *Pick(bhkPickData &arResult);
};

template <class T> class NiPointer {
public:
    T *m_pObject;
    NiPointer() : m_pObject(0) {}
    NiPointer(const NiPointer &arOther) : m_pObject(arOther.m_pObject) {
        if (m_pObject)
            m_pObject->IncRefCount();
    }
    ~NiPointer() {
        if (m_pObject)
            m_pObject->DecRefCount();
    }
    NiPointer &operator=(T *pObject) {
        T *pold = m_pObject;
        if (pold != pObject) {
            if (pObject)
                pObject->IncRefCount();
            m_pObject = pObject;
            if (pold)
                pold->DecRefCount();
        }
        return *this;
    }
    operator T *() const { return m_pObject; }
    T *operator->() const { return m_pObject; }
};
template <unsigned IndexBits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle &arOther) : iBits(arOther.iBits) {}
    unsigned int iBits;
};
typedef BSPointerHandle<Actor, BSUntypedPointerHandle<21, 5> > ActorHandle;
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ObjectRefHandle;
template <class Handle> class BSPointerHandleManager {
public:
    struct Entry {
        unsigned int iHandleEntryBits;
        NiPointer<BSHandleRefObject> spPointer;
    };
};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle,
                                NiPointer<T> &spSmartPointerOut);
};
// header template: resolves the handle, clears it when it is stale
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > &aHandle, NiPointer<T> &spSmartPointerOut) {
    const unsigned int iBits = aHandle.iBits;
    if (iBits) {
        const unsigned int iIndex = iBits & 0x1fffff;
        const unsigned int iAge = iBits & 0x3e00000;
        BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_BSUntypedPointerHandle_21_5_HandleEntries[iIndex];
        spSmartPointerOut = static_cast<T *>(rEntry.spPointer.m_pObject);
        if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
            spSmartPointerOut->QHandleIndex() != iIndex) {
            aHandle.iBits = 0;
            spSmartPointerOut = 0;
        }
    } else {
        spSmartPointerOut = 0;
    }
    return spSmartPointerOut.m_pObject != 0;
}

namespace AttractionObjectLOSUtils {
class CacheEntry : public NiRefObject {
public:
    ActorHandle hActor;
    ObjectRefHandle hTarget;
    float fTime;
    bool bResult;
    bool bQueued;
};
inline unsigned __int64 GetKey(ActorHandle ahActor, ObjectRefHandle ahTarget) {
    return (static_cast<unsigned __int64>(ahTarget.iBits) << 32) | ahActor.iBits;
}
}
using AttractionObjectLOSUtils::CacheEntry;

namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned __int64 auiData, unsigned int aInitialValue);
}
struct CacheMapEntry {
    unsigned __int64 key;
    NiPointer<CacheEntry> value;
    CacheMapEntry *pNext;
};
struct CacheMapKernel;
extern bool BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils(CacheMapKernel *self, CacheMapEntry *apTable, unsigned int auiHashValue,
                          const unsigned __int64 &arKey, AlwaysMatchFunctor &arFunctor);
struct CacheMapKernel {
    unsigned int uiSize;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiLastFree;
    CacheMapEntry *pEnd;
    void *pAllocatorPad;
    CacheMapEntry *pEntries;
    bool Remove(const unsigned __int64 &arKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, arKey, 0);
        AlwaysMatchFunctor functor;
        return BSTScatterTableKernel_ConditionalRemoveAt_AttractionObjectLOSUtils(this, pEntries, uiHash, arKey, functor);
    }
};
struct CacheMap {
    unsigned __int64 traits;
    CacheMapKernel kernel;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T &back() { return static_cast<T *>(data)[size - 1]; }
    void pop_back() {
        static_cast<T *>(data)[size - 1].~T();
        --size;
    }
};

class BSPrecisionTimer {
public:
    static __int64 GetTimer();
};

struct MemoryContextScope {
    unsigned int uiPrevious;
    explicit MemoryContextScope(unsigned int auiContext) : uiPrevious(etMemContextS) { etMemContextS = auiContext; }
    ~MemoryContextScope() { etMemContextS = uiPrevious; }
};

inline void LockSpinLock(BSSpinLock &arLock) {
    unsigned int uiThread = GetCurrentThreadId();
    long *pCount = (long *)&arLock.lockCount;
    if (arLock.owningThread == uiThread) {
        _InterlockedIncrement(pCount);
    } else {
        unsigned int uiAttempts = 0;
        while (_InterlockedCompareExchange(pCount, 1, 0)) {
            if (uiAttempts < 10000) {
                ++uiAttempts;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        arLock.owningThread = uiThread;
        _mm_mfence();
    }
}

extern Setting str_Base;
extern SettingT<GameSettingCollection> fAttractionObjectRememberVisible;
extern SettingT<GameSettingCollection> fAttractionObjectRememberOccluded;
extern float AITimer_fTimer;
extern BSSpinLock AttractMapLock;
extern TES *tes_2;

class AttractionObjectLOSManager {
public:
    unsigned __int64 singletonPad;
    CacheMap CachedAttractionObjectLOSMap;
    BSTArray<NiPointer<CacheEntry> > QueuedCachedAttractionObjectLOSArray;
    BSSpinLock AttractionObjectLOSQueueLock;

    void ProcessAttractionObjectLOSQueue();
};

// src: PC_PDB_2019 0x140835460
void AttractionObjectLOSManager::ProcessAttractionObjectLOSQueue() {
    MemoryContextScope context(0x70);
    __int64 start = BSPrecisionTimer::GetTimer();
    __int64 budget = static_cast<__int64>(str_Base.uValue.f * 0.5f);
    bool bdone = QueuedCachedAttractionObjectLOSArray.empty();
    while (!bdone) {
        LockSpinLock(AttractionObjectLOSQueueLock);
        CacheEntry *pentry = QueuedCachedAttractionObjectLOSArray.back();
        if (pentry)
            pentry->IncRefCount();
        QueuedCachedAttractionObjectLOSArray.pop_back();
        AttractionObjectLOSQueueLock.Unlock();
        if (pentry) {
            pentry->bQueued = false;
            bhkPickData pickRes;
            NiPointer<Actor> spowner;
            BSPointerHandleManagerInterface<Actor, HandleManager>::GetSmartPointer(pentry->hActor, spowner);
            NiPointer<TESObjectREFR> sptarget;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pentry->hTarget, sptarget);
            NiAVObject *p3d = sptarget ? sptarget->Get3D() : 0;
            if (spowner && p3d) {
                CFilter icolFilter(spowner->GetCollisionFilter());
                CFilter fltr(icolFilter);
                fltr.SetCollisionLayerOnly(0x29);
                SpecificItemCollector collector(fltr);
                pickRes.SetFilter(fltr);
                pickRes.SetCollector(&collector);
                NiPoint3 origin = spowner->CalculateLOSLocation(ACTOR_LOS_LOCATION_EYE);
                NiPoint3 destination = p3d->worldBound.GetCenter();
                hkVector4f hkorigin = ToHavok(origin);
                hkVector4f hkdestination = ToHavok(destination);
                pickRes.SetStartEnd(hkorigin, hkdestination);
                NiAVObject *phit = tes_2->Pick(pickRes);
                TESObjectREFR *pref = phit ? TESObjectREFR::FindReferenceFor3D(phit) : 0;
                bool bresult = pref == sptarget || !phit;
                pentry->bResult = bresult;
                if (bresult)
                    pentry->fTime = fAttractionObjectRememberVisible.uValue.f + AITimer_fTimer;
                else
                    pentry->fTime = fAttractionObjectRememberOccluded.uValue.f + AITimer_fTimer;
            } else {
                unsigned __int64 uikey = AttractionObjectLOSUtils::GetKey(pentry->hActor, pentry->hTarget);
                LockSpinLock(AttractMapLock);
                CachedAttractionObjectLOSMap.kernel.Remove(uikey);
                AttractMapLock.Unlock();
            }
        }
        bdone = BSPrecisionTimer::GetTimer() - start > budget || QueuedCachedAttractionObjectLOSArray.empty();
        if (pentry)
            pentry->DecRefCount();
    }
}
}   // namespace ns_AttractionObjectLOSManager_ProcessAttractionObjectLOSQueue
#pragma pop_macro("NIPOINT3_SPECIAL_MEMBERS")

// @f4 0x140836480  shared/havok/SpecificItemCollector.h:48
typedef hkHandle<hkUint32, 0x7fffffffu, hknpBodyIdBaseDiscriminant> hknpBodyId;
typedef hkHandle<hkUint16, 0xffff, hknpMaterialIdBaseDiscriminant> hknpMaterialId;

extern const hkSingleFloat32 g_vectorfConstants_34_m128_f32_0;

struct hknpCollisionResult {
    struct BodyInfo {
        __forceinline void reset()
        {
            m_bodyId = hknpBodyId::invalid();
            m_shapeKey = ~hkUint32(0);
            m_materialId = hknpMaterialId::invalid();
            m_collisionFilterInfo = 0;
            m_userData = 0;
        }

        hknpBodyId m_bodyId;
        hknpMaterialId m_materialId;
        hkUint32 m_shapeKey;
        hkUint32 m_collisionFilterInfo;
        hkUlong m_userData;
    };

    __forceinline hknpCollisionResult() { reset(); }
    __forceinline void reset()
    {
        m_position.setZero();
        m_normal.setZero();
        m_queryType = 0;
        m_hitFlags = 0;
        m_fraction = 3.402820018375656e38f;
        m_queryBodyInfo.reset();
        m_hitBodyInfo.reset();
    }

    hkVector4f m_position;
    hkVector4f m_normal;
    hkPadSpu<float> m_fraction;
    BodyInfo m_queryBodyInfo;
    BodyInfo m_hitBodyInfo;
    hkPadSpu<hkUint32> m_queryType;
    hkPadSpu<hkUint32> m_hitFlags;
};

class hknpCollisionQueryCollector : public hkBaseObject {
public:
    __forceinline hknpCollisionQueryCollector()
        : m_hints(0), m_earlyOutThreshold(hkSimdFloat32::convert(g_vectorfConstants_34_m128_f32_0))
    {}
    virtual void reset() = 0;
    virtual void addHit(const hknpCollisionResult& hit) = 0;
    virtual bool hasHit() const = 0;
    virtual int getNumHits() const = 0;
    virtual const hknpCollisionResult* getHits() const = 0;

protected:
    hkUint32 m_hints;
    hkSimdFloat32 m_earlyOutThreshold;
};

class hknpClosestHitCollector : public hknpCollisionQueryCollector {
public:
    __forceinline hknpClosestHitCollector() { reset(); }
    __forceinline void reset() override
    {
        m_earlyOutThreshold = hkSimdFloat32::convert(g_vectorfConstants_34_m128_f32_0);
        m_hit.reset();
        m_hasHit = false;
    }
    void addHit(const hknpCollisionResult& hit) override;
    bool hasHit() const override;
    int getNumHits() const override;
    const hknpCollisionResult* getHits() const override;

private:
    hknpCollisionResult m_hit;
    bool m_hasHit;
};

class CFilter {
public:
    CFilter() : uiFilter(0) {}

private:
    unsigned int uiFilter;
};

class SpecificItemCollector : public hknpClosestHitCollector {
public:
    SpecificItemCollector(CFilter& arFilter);
    void addHit(const hknpCollisionResult& hit) override;

protected:
    void Init(CFilter& arFilter);

private:
    CFilter iFilter;
    float fMinHitFraction;
};

// src: PC_PDB_2019 0x140836480
SpecificItemCollector::SpecificItemCollector(CFilter& arFilter)
{
    Init(arFilter);
}
