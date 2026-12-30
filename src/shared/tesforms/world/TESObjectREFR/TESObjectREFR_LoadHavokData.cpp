#define BSUNTYPEDPOINTERHANDLE_SPECIAL_MEMBERS
// src: PC_PDB_2019 0x1403f0cd0
#define BSTARRAY_SPECIAL_MEMBERS
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define NIPOINT3_SPECIAL_MEMBERS
#define NIPOINT3OPS_SPECIAL_MEMBERS
#define NIPOINT3COPY_SPECIAL_MEMBERS
#define NIPOINT3A_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSFixedString.h"
#include "BSExtraData.h"
#include "shared/BSTObjectArenaScrapAllocBase.h"
#include "shared/HandleManager.h"
#include "types/BGSLoadGameBuffer.h"
#include "types/BGSLoadFormBuffer.h"
#include "types/BSTObjectArenaScrapAlloc.h"
#include "types/DismemberedLimb.h"
class TESObjectREFR;
#include "BSPointerHandle.h"
template <>
class BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > : public BSUntypedPointerHandle<21, 5>
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) { iBits = arOther.iBits; }
    BSPointerHandle(const BSUntypedPointerHandle<21, 5>& arOther) { iBits = arOther.iBits; }
};
#include "BSIntrusiveRefCounted.h"
#include "NiPoint3.h"
#include "NiPoint3A.h"
#include "NiMatrix3.h"
#include "NiTransform.h"
#include "NiPointer.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <new>

class NiAVObject;
extern __declspec(thread) TESObjectREFR* TESObjectREFR_pBackgroundLoadingRef;
extern __declspec(thread) NiAVObject* TESObjectREFR_pBackgroundLoading3D;
extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;

extern const float CELL_WIDTH_FLOAT;

extern float fBS2HkScaleSC_TESObjectREFR;
extern const BSFixedString FixedStrings_strLimbNodeName;
extern class BGSDismembermentManager* BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager;
extern const BSUntypedPointerHandle<21, 5> BSUntypedPointerHandle_21_5_hNull;

namespace hkMath
{
    extern const __declspec(align(16)) int hkSse_floatThree[4];
    extern const __declspec(align(16)) int hkSse_floatHalf[4];
}

class __declspec(align(16)) hkSimdFloat32
{
public:
    __m128 m_real;
    hkSimdFloat32() {}
    hkSimdFloat32(const hkSimdFloat32& r) : m_real(r.m_real) {}
};

class __declspec(align(16)) hkVector4f
{
public:
    __m128 m_quad;

    void set(float a, float b, float c, float d)
    {
        float* p = reinterpret_cast<float*>(&m_quad);
        p[0] = a;
        p[1] = b;
        p[2] = c;
        p[3] = d;
    }
};

class __declspec(align(16)) hkQuaternionf
{
public:
    hkVector4f m_vec;

    unsigned int isOk(float afEps) const;
};

class __declspec(align(16)) hkRotationf
{
public:
    hkVector4f m_col0;
    hkVector4f m_col1;
    hkVector4f m_col2;

    void set(const hkQuaternionf& arQuat);
};

class __declspec(align(16)) hkTransformf
{
public:
    hkRotationf m_rotation;
    hkVector4f m_translation;
};

class NiQuaternion
{
public:
    float m_fW;
    float m_fX;
    float m_fY;
    float m_fZ;

    void FromRotation(const NiMatrix3& arRot);
    void ToRotation(NiMatrix3& arRot) const;

    static const NiQuaternion IDENTITY;
};
extern const NiQuaternion NiQuaternion_IDENTITY;

class NiCamera;
class NiUpdateData
{
public:
    float fTime;
    NiCamera* pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiAVObject
{
public:
    virtual ~NiAVObject();
    unsigned char pad08[0x28];
    NiTransform m_kLocal; // 0x30
    unsigned char pad70[0xB0];

    void Update(NiUpdateData& arData);
};
static_assert(offsetof(NiAVObject, m_kLocal) == 0x30, "NiAVObject::m_kLocal");

class TESWaterForm;
struct LOADED_REF_DATA
{
    void* HandleList;
    NiPointer<NiAVObject> m_spData3D;
    TESWaterForm* pCurrentWaterType;
    float fRelevantWaterHeight;
    float fCachedRadius;
    unsigned char bLoaded : 1;
    unsigned char bUnk1 : 5;
    unsigned char bKillVelocities : 1;
    unsigned char bUnk7 : 1;
    unsigned char cFlagsHi;
    short iUnderwaterCount;

    bool IsLoaded() const { return bLoaded != 0; }
    bool IsKillVelocities() const { return bKillVelocities != 0; }
};



struct hknpMotionPropertiesId
{
    enum Preset
    {
        PRESET_STATIC = 0,
        PRESET_DYNAMIC = 1,
        PRESET_KEYFRAMED = 2
    };
};

class hknpBSWorld
{
public:
    void markForRead() const;
    void markForWrite() const;
    void unmarkForWrite() const;
    void unmarkForRead() const;
};
void __cdecl hknpBSWorld_markForWrite(const hknpBSWorld* apWorld);
void __cdecl hknpBSWorld_unmarkForWrite(const hknpBSWorld* apWorld);
void __cdecl hknpBSWorld_unmarkForRead(const hknpBSWorld* apWorld);

class bhkNPCollisionObject
{
public:
    void* vftable;
    unsigned int m_uiRefCount;
    unsigned int pad0C;
    NiAVObject* m_pkSceneObject; // 0x10
    unsigned short m_uFlags;     // 0x18
    bool IsKeyframedRagdoll() const { return ((m_uFlags >> 10) & 1) != 0; }
    unsigned char pad1A[0x16];

    void SetMotionType(hknpMotionPropertiesId::Preset aePreset) const;
    void ForceNoSync();
    bool SetLinearVelocity(const hkVector4f& arVel);
    bool SetAngularVelocity(const hkVector4f& arVel);
    bool SetTransform(const hkTransformf& arTransform);
};
static_assert(offsetof(bhkNPCollisionObject, m_pkSceneObject) == 0x10, "m_pkSceneObject");
static_assert(offsetof(bhkNPCollisionObject, m_uFlags) == 0x18, "m_uFlags");
const hknpBSWorld* __cdecl bhkNPCollisionObject_GetWorld(const bhkNPCollisionObject* apCol);

namespace bhkUtilFunctions
{
    bhkNPCollisionObject* FindFirstCollisionObject(NiAVObject* apObject);
}

struct bhkIAddToWorld;
class bhkWorld
{
public:
    bool AddObjects(NiAVObject* apObj, bool abRecurse, bool abForce, unsigned int auiFlags, bool abAddToWorld, const bhkIAddToWorld* apInfo);
    static bool SetMotion(NiAVObject* apObj, hknpMotionPropertiesId::Preset aePreset, bool abRecurse, bool abForce, bool abDeactivate);
};

class TESObjectCELL
{
public:
    bhkWorld* GetbhkWorld() const;
    void KillRefVelocities(TESObjectREFR& arRef);
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apRoot, const BSFixedString& arName, bool abFullName, bool abRecursive);
};

class bhkCharacterController
{
public:
    unsigned char pad[0x334];
    float fPitchAngle; // 0x334
    float fRollAngle;  // 0x338

    __forceinline void SetPitchAngle(float afVal) { fPitchAngle = afVal; }
    __forceinline void SetRollAngle(float afVal) { fRollAngle = afVal; }
};


template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator>
{
public:
    BSScrapArray() {}
    explicit BSScrapArray(uint32_t auiReserve)
    {
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> kFunctor(this);
        BSTArrayBase::InitialReserve(kFunctor, auiReserve, sizeof(T));
    }
    ~BSScrapArray()
    {
        if (this->QBuffer() != 0)
        {
            this->Deallocate();
            this->size = 0;
        }
    }

    void push_back(const T& arVal)
    {
        uint32_t uiIdx = this->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), this->QAllocSize(), sizeof(T));
        if (uiIdx != 0xFFFFFFFFu)
        {
            T* pDest = static_cast<T*>(this->QBuffer()) + uiIdx;
            if (pDest)
            {
                new (pDest) T(arVal);
            }
        }
    }

    T& operator[](uint32_t auiIndex) { return this->QBuffer()[auiIndex]; }
    const T& operator[](uint32_t auiIndex) const { return this->QBuffer()[auiIndex]; }
    struct iterator
    {
        T* p;
        iterator(T* ap) : p(ap) {}
        bool operator!=(const iterator& o) const { return p != o.p; }
        T& operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
    };
    iterator begin() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(this->size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + this->size); }
};

class ExtraDismemberedLimbs : public BSExtraData
{
public:
    unsigned short sLimbs;       // 0x18
    unsigned short AppliedTo3D;  // 0x1a
    bool bEaten;                 // 0x1c
    BSTArray<DismemberedLimb*, BSTArrayHeapAllocator> DismemberedLimbs; // 0x20
};
static_assert(offsetof(ExtraDismemberedLimbs, AppliedTo3D) == 0x1a, "AppliedTo3D");
static_assert(offsetof(ExtraDismemberedLimbs, DismemberedLimbs) == 0x20, "DismemberedLimbs");

class ExtraDataList
{
public:
    ExtraDismemberedLimbs* GetDismembermentExtra();
};



template <class T, class Allocator, unsigned int PageCount>
class BSTObjectArena : public Allocator
{
public:
    struct Page
    {
        unsigned char Data[sizeof(T) * PageCount];
        Page* pNext;
    };

    struct Iterator
    {
        T* pCurr;
        Page* pPage;

        Iterator(T* apCurr, Page* apPage) : pCurr(apCurr), pPage(apPage) {}
        bool operator!=(const Iterator& arOther) const { return pCurr != arOther.pCurr; }
        T& operator*() const { return *pCurr; }
        Iterator& operator++()
        {
            ++pCurr;
            if (reinterpret_cast<unsigned char*>(pCurr) >= pPage->Data + sizeof(T) * PageCount)
            {
                pPage = pPage->pNext;
                if (pPage)
                {
                    pCurr = reinterpret_cast<T*>(pPage->Data);
                }
            }
            return *this;
        }
    };

    BSTObjectArena()
        : pHead(0)
        , ppTail(&pHead)
        , pCurr(0)
        , pAvail(0)
        , pCurrAddPos(0)
        , pCurrHeadPos(0)
        , Size(0)
    {}
    ~BSTObjectArena();

    Iterator begin()
    {
        return (pCurrHeadPos == pCurrAddPos)
            ? end()
            : Iterator(pHead ? reinterpret_cast<T*>(pCurrHeadPos) : 0, pHead);
    }

    Iterator end()
    {
        char* pPos = pCurrAddPos;
        if (pCurr && pPos >= reinterpret_cast<char*>(pCurr->Data + sizeof(T) * PageCount))
        {
            if (pCurr->pNext)
            {
                pPos = reinterpret_cast<char*>(pCurr->pNext->Data);
            }
        }
        return Iterator(reinterpret_cast<T*>(pPos), 0);
    }

    void push_back(const T& arVal)
    {
        if (!pCurr || pCurrAddPos == reinterpret_cast<char*>(pCurr->Data + sizeof(T) * PageCount))
        {
            Page* pNew;
            if (pAvail)
            {
                pNew = pAvail;
                pAvail = pAvail->pNext;
            }
            else
            {
                pNew = static_cast<Page*>(this->Allocate(sizeof(Page)));
            }
            if (pNew)
            {
                pNew->pNext = 0;
                *ppTail = pNew;
                ppTail = &pNew->pNext;
            }
            pCurr = pNew;
            pCurrAddPos = reinterpret_cast<char*>(pNew->Data);
            if (!pCurrHeadPos)
            {
                pCurrHeadPos = reinterpret_cast<char*>(pNew->Data);
            }
        }
        ++Size;
        T* pDest = reinterpret_cast<T*>(pCurrAddPos);
        pCurrAddPos += sizeof(T);
        if (pDest)
        {
            new (pDest) T(arVal);
        }
    }

    Page* pHead;
    Page** ppTail;
    Page* pCurr;
    Page* pAvail;
    char* pCurrAddPos;
    char* pCurrHeadPos;
    unsigned int Size;
};

struct HavokBodySaveLoad
{
    NiPoint3 Pos;
    NiQuaternion Rot;
    NiPoint3 LinVel;
    NiPoint3 AngVel;
    unsigned char cFlags;
    bool bComponentWritten[3];
};
static_assert(sizeof(HavokBodySaveLoad) == 0x38, "HavokBodySaveLoad size");

namespace
{
struct BGSHavokSaveData
{
    BSTObjectArena<bhkNPCollisionObject*, BSTObjectArenaScrapAlloc, 32> TraversedCollisionObjectsA;
    const TESObjectREFR* pRef;
    NiAVObject* pObj3D;
    bhkNPCollisionObject* pCollisionRoot;
    void* pSaveLoadBuffer;
    unsigned int ActiveBodyCount;
    unsigned int InactiveBodyCount;
    unsigned int KeyframedBodyCount;
    unsigned int DismemberedBodyCount;
    unsigned char Flags;

    BGSHavokSaveData()
        : pRef(0)
        , pObj3D(0)
        , pCollisionRoot(0)
        , pSaveLoadBuffer(0)
        , ActiveBodyCount(0)
        , InactiveBodyCount(0)
        , KeyframedBodyCount(0)
        , DismemberedBodyCount(0)
        , Flags(0)
    {}
};
static_assert(sizeof(BGSHavokSaveData) == 0x78, "BGSHavokSaveData size");

struct ColObjSaveLoad
{
    NiPoint3 LinVel;
    NiPoint3 AngVel;
    bhkNPCollisionObject* pColObj;
    bool ActiveBody;
    bool RestoreSetLocal;
    bool PrevSetLocal;
    bool ForceNoSync;
};
static_assert(sizeof(ColObjSaveLoad) == 0x28, "ColObjSaveLoad size");

void GatherHavokSaveData(const TESObjectREFR& arRef, BGSHavokSaveData& arData);
}

namespace ActorUtils
{
    bool IsImmobile(const TESObjectREFR& arRef);
}

template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T* apObj);
};

class BGSDismembermentManager
{
public:
    void AddFinalizeDismembermentPhysicsLoad(
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef,
        BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32>& arData);
};

void __cdecl SaveGameWarning(const char* apFmt, ...);
bhkCharacterController* __cdecl Actor_GetCharController(const Actor* apActor);
bool __cdecl Actor_IsKnockedOut(const Actor* apActor);
bool __cdecl IAnimationGraphManagerHolder_HasAnimationGraphManager(const IAnimationGraphManagerHolder* apHolder);

namespace RagdollSystemUtils
{
struct InitRagdollFunctor
{
    bool bSuccess;
    InitRagdollFunctor() : bSuccess(false) {}
};

struct SetUnlockedBoneConstraintsEnabledFunctor
{
    bool bSuccess;
    const bool bEnabled;
    explicit SetUnlockedBoneConstraintsEnabledFunctor(bool abEnabled) : bSuccess(false), bEnabled(abEnabled) {}
};
}

namespace AnimationSystemUtils
{
struct SyncFromTargetFunctor
{
    bool bSuccess;
    SyncFromTargetFunctor() : bSuccess(false) {}
};
}

class BSAnimationGraphManager
{
public:
    virtual ~BSAnimationGraphManager();
    volatile long uiRefCount;

    template <class T>
    void ForEachAnimationGraph(T& arFunctor);
};

template <class T>
class BSAnimSmartPtr
{
public:
    T* pPointer;
    BSAnimSmartPtr() : pPointer(0) {}
    ~BSAnimSmartPtr()
    {
        T* p = pPointer;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
        {
            typedef void (__fastcall* DtorFn)(T*, unsigned int);
            void** vtbl = *reinterpret_cast<void***>(p);
            reinterpret_cast<DtorFn>(vtbl[0])(p, 1);
        }
    }
};

struct ScopedBSWorldLock
{
    const hknpBSWorld* pWorld;
    int eMode;

    ScopedBSWorldLock(const hknpBSWorld* apWorld, int aeMode)
        : pWorld(apWorld)
        , eMode(aeMode)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks)
        {
            if (pWorld)
            {
                hknpBSWorld_markForWrite(pWorld);
            }
        }
        else
        {
            pWorld = 0;
            eMode = 2;
        }
    }

    ~ScopedBSWorldLock()
    {
        if (pWorld)
        {
            if (eMode == 0)
            {
                hknpBSWorld_unmarkForRead(pWorld);
            }
            else
            {
                hknpBSWorld_unmarkForWrite(pWorld);
            }
        }
    }
};

static __forceinline bool ActorIsDead(Actor* apActor, bool abNotEssential)
{
    typedef bool (__fastcall* Fn)(Actor*, bool);
    void** vtbl = *reinterpret_cast<void***>(apActor);
    return reinterpret_cast<Fn>(vtbl[0x600 / 8])(apActor, abNotEssential);
}

static __forceinline void ActorUpdateNoAI(Actor* apActor, float afDelta)
{
    typedef void (__fastcall* Fn)(Actor*, float);
    void** vtbl = *reinterpret_cast<void***>(apActor);
    reinterpret_cast<Fn>(vtbl[0x680 / 8])(apActor, afDelta);
}

template <class T>
static __forceinline void HolderForEachAnimGraph(IAnimationGraphManagerHolder* apHolder, T& arFunctor)
{
    BSAnimSmartPtr<BSAnimationGraphManager> spMgr;
    typedef bool (__fastcall* Fn)(IAnimationGraphManagerHolder*, BSAnimSmartPtr<BSAnimationGraphManager>&);
    void** vtbl = *reinterpret_cast<void***>(apHolder);
    if (reinterpret_cast<Fn>(vtbl[0x20 / 8])(apHolder, spMgr))
    {
        spMgr.pPointer->ForEachAnimationGraph(arFunctor);
    }
}

static __forceinline BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > CreateRefHandle(TESObjectREFR* apRef)
{
    if ((apRef->m_uiRefCount & 0x3FF) == 0)
    {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > h;
        h.iBits = BSUntypedPointerHandle_21_5_hNull.iBits;
        return h;
    }
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apRef);
}
static __forceinline bool Is3DLoaded(const TESObjectREFR* apRef)
{
    return apRef->pLoadedData ? apRef->pLoadedData->IsLoaded() : false;
}
static __forceinline bool IsKillVel(const TESObjectREFR* apRef)
{
    return apRef->pLoadedData ? apRef->pLoadedData->IsKillVelocities() : false;
}
static __forceinline const Actor* AsActor(const TESObjectREFR* apRef)
{
    return (apRef->cFormType == 0x41) ? static_cast<const Actor*>(apRef) : 0;
}
static __forceinline bool IsFlag9(const TESObjectREFR* apRef)
{
    if (!AsActor(apRef))
        return false;
    return (apRef->iFormFlags & 0x200) != 0;
}

static __forceinline NiMatrix3& GetOrientation(const TESObjectREFR* apRef, NiMatrix3& arRot)
{
    if (AsActor(apRef))
    {
        if (ActorUtils::IsImmobile(*apRef) || IsFlag9(apRef))
        {
            arRot.FromEulerAnglesZXY(apRef->data.Angle.z, apRef->data.Angle.x, apRef->data.Angle.y);
        }
        else
        {
            arRot.FromEulerAnglesZXY(apRef->data.Angle.z, 0.0f, 0.0f);
        }
    }
    else
    {
        arRot.FromEulerAnglesXYZ(apRef->data.Angle.x, apRef->data.Angle.y, apRef->data.Angle.z);
    }
    return arRot;
}
static __forceinline void NiToHkQuat(const NiQuaternion& arQ, hkQuaternionf& arOut)
{
    float* p = reinterpret_cast<float*>(&arOut.m_vec.m_quad);
    p[0] = arQ.m_fX;
    p[1] = arQ.m_fY;
    p[2] = arQ.m_fZ;
    p[3] = arQ.m_fW;
}

static __forceinline __m128 quadReciprocalSquareRoot(const __m128& r)
{
    const __m128 e = _mm_rsqrt_ps(r);
    const __m128 he = _mm_mul_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatHalf), e);
    const __m128 ree = _mm_mul_ps(_mm_mul_ps(r, e), e);
    return _mm_mul_ps(he, _mm_sub_ps(*reinterpret_cast<const __m128*>(hkMath::hkSse_floatThree), ree));
}

static __forceinline const hkSimdFloat32 hkDot4(const hkVector4f& a, const hkVector4f& b)
{
    __m128 dp = _mm_mul_ps(a.m_quad, b.m_quad);
    __m128 t1 = _mm_add_ps(_mm_shuffle_ps(dp, dp, 0x4E), dp);
    hkSimdFloat32 res;
    res.m_real = _mm_add_ps(_mm_shuffle_ps(t1, t1, 0xB1), t1);
    return res;
}
static __forceinline const hkSimdFloat32 hkSqrtInv(const hkSimdFloat32& self)
{
    hkSimdFloat32 res;
    res.m_real = quadReciprocalSquareRoot(self.m_real);
    return res;
}
static __forceinline void HkQuatNormalize(hkQuaternionf& arQ)
{
    const hkSimdFloat32 len2 = hkDot4(arQ.m_vec, arQ.m_vec);
    const hkSimdFloat32 invLen = hkSqrtInv(len2);
    arQ.m_vec.m_quad = _mm_mul_ps(arQ.m_vec.m_quad, invLen.m_real);
}

static __forceinline void NiToHkVec(const NiPoint3& arPt, hkVector4f& arOut)
{
    float* p = reinterpret_cast<float*>(&arOut.m_quad);
    p[0] = arPt.x * fBS2HkScaleSC_TESObjectREFR;
    p[1] = arPt.y * fBS2HkScaleSC_TESObjectREFR;
    p[2] = arPt.z * fBS2HkScaleSC_TESObjectREFR;
    p[3] = 0.0f;
}

// src: PC_PDB_2019 0x1403f0cd0
void __cdecl LoadHavokData(TESObjectREFR* apThis, BGSLoadFormBuffer* apLoadGameBuffer)
{
    NiAVObject* p3D = 0;
    if (apThis == TESObjectREFR_pBackgroundLoadingRef)
        p3D = TESObjectREFR_pBackgroundLoading3D;
    else if (apThis->pLoadedData)
        p3D = apThis->pLoadedData->m_spData3D;

    if (p3D && Is3DLoaded(apThis))
    {

    unsigned char refrFlags = 0;
    apLoadGameBuffer->LoadDataEndian(&refrFlags, 1, 1);
    const unsigned int uiBoneCount = apLoadGameBuffer->LoadVariableSizedValue();
    unsigned int uiDismemberedCount = 0;
    if (apLoadGameBuffer->GetVersion() >= 0x3B && (refrFlags & 0x20) != 0)
    {
        uiDismemberedCount = apLoadGameBuffer->LoadVariableSizedValue();
    }

    BGSHavokSaveData havokSaveData;
    havokSaveData.pSaveLoadBuffer = apLoadGameBuffer;
    GatherHavokSaveData(*apThis, havokSaveData);

    bhkNPCollisionObject* pFirstCol = bhkUtilFunctions::FindFirstCollisionObject(p3D);
    ScopedBSWorldLock kWorldLock(pFirstCol ? bhkNPCollisionObject_GetWorld(pFirstCol) : 0, 1);

    Actor* pActor = (apThis->cFormType == 0x41) ? static_cast<Actor*>(apThis) : 0;
    hknpMotionPropertiesId::Preset eMotionPreset = hknpMotionPropertiesId::PRESET_DYNAMIC;
    if (pActor &&
        pActor->nLifeState != 3 &&
        !ActorIsDead(pActor, false) &&
        pActor->nLifeState != 1 &&
        !Actor_IsKnockedOut(pActor))
    {
        eMotionPreset = hknpMotionPropertiesId::PRESET_KEYFRAMED;
    }

    for (bhkNPCollisionObject* pCol : havokSaveData.TraversedCollisionObjectsA)
    {
        pCol->SetMotionType(eMotionPreset);
        pCol->m_uFlags |= 0x40;
    }

    if (pActor && eMotionPreset == hknpMotionPropertiesId::PRESET_KEYFRAMED)
    {
        ExtraDismemberedLimbs* pDism = apThis->spExtraList.pPtr->GetDismembermentExtra();
        const bool bAny = (pDism != 0) ? (pDism->DismemberedLimbs.size != 0) : false;
        if (bAny)
        {
            NiAVObject* pObj = BSUtilities::GetObjectByName(p3D, FixedStrings_strLimbNodeName, true, true);
            bhkWorld* pWorld = apThis->pParentCell->GetbhkWorld();
            pWorld->AddObjects(pObj, true, false, 0, true, 0);
            bhkWorld::SetMotion(pObj, hknpMotionPropertiesId::PRESET_DYNAMIC, true, true, false);
        }
    }

    if ((refrFlags & 0x10) != 0)
    {
        float fpitch;
        float froll;
        apLoadGameBuffer->LoadDataEndian(&fpitch, 4, 4);
        apLoadGameBuffer->LoadDataEndian(&froll, 4, 4);
        if (pActor)
        {
            if (Actor_GetCharController(pActor))
            {
                Actor_GetCharController(pActor)->SetPitchAngle(fpitch);
                Actor_GetCharController(pActor)->SetRollAngle(froll);
            }
        }
    }

    if (pActor)
    {
        ActorUpdateNoAI(pActor, 0.0f);
    }

    NiUpdateData UpdateData;
    UpdateData.fTime = 0.0f;
    UpdateData.pCamera = 0;
    UpdateData.Flags = 0;
    UpdateData.RenderObjects = 0;
    UpdateData.FadeNodeDepth = 0;
    p3D->Update(UpdateData);

    const unsigned int uiCurCount = havokSaveData.ActiveBodyCount + havokSaveData.InactiveBodyCount;
    BSScrapArray<ColObjSaveLoad> saveGameColObjA(uiCurCount);

    bool bDismemberApplied = false;
    ExtraDismemberedLimbs* pDism = apThis->spExtraList.pPtr->GetDismembermentExtra();
    if (pDism)
    {
        bool bAllApplied = true;
        for (unsigned int i = 0; i < pDism->DismemberedLimbs.size && bAllApplied; ++i)
        {
            DismemberedLimb* pLimb = static_cast<DismemberedLimb**>(pDism->DismemberedLimbs.QBuffer())[i];
            if (pLimb)
            {
                bAllApplied = ((pDism->AppliedTo3D & (1 << pLimb->cLimb)) != 0);
            }
        }
        bDismemberApplied = bAllApplied;
    }

    if ((!bDismemberApplied && (uiBoneCount - uiDismemberedCount) == uiCurCount) ||
        (bDismemberApplied && uiBoneCount == uiCurCount))
    {
        havokSaveData.Flags = refrFlags;
        int iMismatchCount = 0;
        const NiPoint3& kRefLocation = havokSaveData.pRef->data.Location;

        for (bhkNPCollisionObject* pCol : havokSaveData.TraversedCollisionObjectsA)
        {
            bool bDidSetTransform = false;
            pCol->m_uFlags &= ~0x40;

            NiPoint3 position;
            NiQuaternion rotation;
            if ((havokSaveData.Flags & 2) != 0)
            {
                havokSaveData.Flags &= ~2;
                const TESObjectREFR* pRef = havokSaveData.pRef;
                position = kRefLocation;
                NiMatrix3 rot;
                rotation.FromRotation(GetOrientation(pRef, rot));
            }
            else
            {
                apLoadGameBuffer->LoadDataEndian(&position, 12, 4);
                apLoadGameBuffer->LoadDataEndian(&rotation, 16, 4);
            }

            hkQuaternionf rotationHK;
            NiToHkQuat(rotation, rotationHK);
            const bool bRotOk = (rotationHK.isOk(0.001f) != 0);
            const bool bPosOk = position.IsOk();
            if (!bRotOk)
            {
                rotation = NiQuaternion_IDENTITY;
            }

            bool bActive = (havokSaveData.Flags & 1) != 0;
            bool bFlag4 = false;
            bool bFlag8 = false;
            if ((havokSaveData.Flags & 4) != 0)
            {
                unsigned char boneFlags = 0;
                apLoadGameBuffer->LoadDataEndian(&boneFlags, 1, 1);
                bActive = (boneFlags & 1) != 0;
                if ((boneFlags & 2) != 0)
                {
                    pCol->SetMotionType(hknpMotionPropertiesId::PRESET_KEYFRAMED);
                }
                bFlag4 = (boneFlags & 4) != 0;
                bFlag8 = (boneFlags & 8) != 0;
            }

            if (bFlag4 != pCol->IsKeyframedRagdoll())
            {
                ++iMismatchCount;
            }

            if (!bFlag4)
            {
                const NiPoint3& refLoc = kRefLocation;
                const float dx = refLoc.x - position.x;
                const float dy = refLoc.y - position.y;
                const float dz = refLoc.z - position.z;
                if ((dy * dy + dx * dx) + dz * dz < (CELL_WIDTH_FLOAT * CELL_WIDTH_FLOAT) * 25.0f)
                {
                    if (!bPosOk)
                    {
                        position = refLoc;
                    }
                    hkQuaternionf bodyRot;
                    NiToHkQuat(rotation, bodyRot);
                    HkQuatNormalize(bodyRot);
                    hkVector4f bodyPos;
                    NiToHkVec(position, bodyPos);
                    hkTransformf transf;
                    transf.m_translation.m_quad = bodyPos.m_quad;
                    transf.m_rotation.set(bodyRot);
                    pCol->SetTransform(transf);
                    bDidSetTransform = true;
                }
            }
            else
            {
                if (!bPosOk)
                {
                    position = NiPoint3::ZERO;
                }
                pCol->m_pkSceneObject->m_kLocal.m_Translate = position;
                rotation.ToRotation(pCol->m_pkSceneObject->m_kLocal.m_Rotate);
                pCol->ForceNoSync();
                if (bFlag8)
                {
                    pCol->m_uFlags |= 0x80;
                }
            }

            ColObjSaveLoad colObjLoad;
            colObjLoad.LinVel = NiPoint3::ZERO;
            colObjLoad.AngVel = NiPoint3::ZERO;
            colObjLoad.pColObj = pCol;
            colObjLoad.ActiveBody = false;
            colObjLoad.RestoreSetLocal = false;
            colObjLoad.PrevSetLocal = false;
            colObjLoad.ForceNoSync = false;

            if (bActive)
            {
                colObjLoad.ActiveBody = true;
                NiPoint3 linearVelocity;
                NiPoint3 angularVelocity;
                apLoadGameBuffer->LoadDataEndian(&linearVelocity, 12, 4);
                apLoadGameBuffer->LoadDataEndian(&angularVelocity, 12, 4);
                colObjLoad.LinVel = linearVelocity;
                colObjLoad.AngVel = angularVelocity;
            }

            if (bDidSetTransform)
            {
                colObjLoad.RestoreSetLocal = true;
                colObjLoad.PrevSetLocal = (pCol->m_uFlags & 8) != 0;
                pCol->m_uFlags |= 8;
            }

            colObjLoad.ForceNoSync = pCol->IsKeyframedRagdoll() && !bFlag8;
            saveGameColObjA.push_back(colObjLoad);
        }

        if (!bDismemberApplied && uiDismemberedCount != 0)
        {
            BSTObjectArena<HavokBodySaveLoad, BSTObjectArenaScrapAlloc, 32> dismemberLimbPhysicsData;
            const unsigned char cRefrFlags = refrFlags;
            for (unsigned int i = 0; i < uiDismemberedCount; ++i)
            {
                HavokBodySaveLoad cachedDismemBodyData;
                apLoadGameBuffer->LoadDataEndian(&cachedDismemBodyData.Pos, 12, 4);
                apLoadGameBuffer->LoadDataEndian(&cachedDismemBodyData.Rot, 16, 4);
                cachedDismemBodyData.bComponentWritten[0] = true;

                hkQuaternionf rotationHK;
                NiToHkQuat(cachedDismemBodyData.Rot, rotationHK);
                const bool bRotOk = (rotationHK.isOk(0.001f) != 0);
                const bool bPosOk = cachedDismemBodyData.Pos.IsOk();
                if (!bRotOk)
                {
                    cachedDismemBodyData.Rot = NiQuaternion_IDENTITY;
                }
                if (!bPosOk)
                {
                    cachedDismemBodyData.Pos = apThis->data.Location;
                }

                bool bBodyActive = (cRefrFlags & 1) != 0;
                if ((cRefrFlags & 4) != 0)
                {
                    apLoadGameBuffer->LoadDataEndian(&cachedDismemBodyData.cFlags, 1, 1);
                    cachedDismemBodyData.bComponentWritten[2] = true;
                    bBodyActive = (cachedDismemBodyData.cFlags & 1) != 0;
                }
                else
                {
                    cachedDismemBodyData.bComponentWritten[2] = false;
                }

                if (bBodyActive)
                {
                    apLoadGameBuffer->LoadDataEndian(&cachedDismemBodyData.LinVel, 12, 4);
                    apLoadGameBuffer->LoadDataEndian(&cachedDismemBodyData.AngVel, 12, 4);
                    cachedDismemBodyData.bComponentWritten[1] = true;
                }
                else
                {
                    cachedDismemBodyData.bComponentWritten[1] = false;
                }

                dismemberLimbPhysicsData.push_back(cachedDismemBodyData);
            }

            BSTSingletonSDMBase_pinstanceS_BGSDismembermentManager->AddFinalizeDismembermentPhysicsLoad(CreateRefHandle(apThis), dismemberLimbPhysicsData);
        }

        if (iMismatchCount != 0)
        {
            SaveGameWarning("Behavior ragdoll save/load state mismatch. Actor %s %08X pose may be incorrect.", apThis->GetFormEditorID(), apThis->GetFormID());
        }
    }
    else
    {
        SaveGameWarning(
            "Havok data bone count differs on reference %s %08X.  Original count: %u, Current count: %u.  This should only happen with art changes.",
            apThis->GetFormEditorID(),
            apThis->GetFormID(),
            uiBoneCount,
            uiCurCount);
    }

    p3D->Update(UpdateData);

    IAnimationGraphManagerHolder* pHolder = apThis;
    if (IAnimationGraphManagerHolder_HasAnimationGraphManager(pHolder))
    {
        AnimationSystemUtils::SyncFromTargetFunctor syncTransfFunc;
        HolderForEachAnimGraph(pHolder, syncTransfFunc);
        RagdollSystemUtils::InitRagdollFunctor initRagdollFunc;
        HolderForEachAnimGraph(pHolder, initRagdollFunc);
        if (pActor && ActorIsDead(pActor, false))
        {
            RagdollSystemUtils::SetUnlockedBoneConstraintsEnabledFunctor disableUnlockedConstraintsFunct(false);
            HolderForEachAnimGraph(pHolder, disableUnlockedConstraintsFunct);
        }
    }

    for (ColObjSaveLoad& item : saveGameColObjA)
    {
        if (item.ActiveBody)
        {
            hkVector4f linVel;
            hkVector4f angVel;
            NiToHkVec(item.LinVel, linVel);
            NiToHkVec(item.AngVel, angVel);
            item.pColObj->SetLinearVelocity(linVel);
            item.pColObj->SetAngularVelocity(angVel);
        }
        if (item.RestoreSetLocal)
        {
            if (item.PrevSetLocal)
            {
                item.pColObj->m_uFlags |= 8;
            }
            else
            {
                item.pColObj->m_uFlags &= ~8;
            }
        }
        if (item.ForceNoSync)
        {
            item.pColObj->ForceNoSync();
        }
    }

    if (apThis->pParentCell && IsKillVel(apThis))
    {
        apThis->pParentCell->KillRefVelocities(*apThis);
    }
    }
    else
    {
        SaveGameWarning("Cannot load Havok data for reference %s %08X because it has no 3D.", apThis->GetFormEditorID(), apThis->GetFormID());
    }
}


