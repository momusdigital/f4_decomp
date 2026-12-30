// Functions of shared/pathfinding/builders/PathBuilderFlight in the original source (src: PDB 1.10.155).
#define BSSCRAPARRAY_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include <math.h>
#include <new>
#include "NiPointer.h"
#include "SEX.h"
#include "IKeywordFormBase.h"
#include "types/TESRace.h"
#include "types/EVENT_COLLECT_FILTER.h"
#include "TESObjectREFR.h"
#include "Actor.h"

// @f4 0x14079fe60  shared/pathfinding/builders/PathBuilderFlight.cpp:1268
#pragma push_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_PathBuilderFlight_CollectActionInfo {
#define BSTARRAY_SPECIAL_MEMBERS
#define BSSCRAPARRAY_SPECIAL_MEMBERS

// check with /O2 /GS- /MD /GR /fp:fast (no /EHsc: not an EH function)

class BSFixedString {
public:
    ~BSFixedString();
    void* pData;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    explicit BSTArray(uint32_t auiReserve)
    {
        InitialReserve(BSTArrayAllocatorFunctor<Allocator>(this), auiReserve, sizeof(T));
    }
    __forceinline ~BSTArray()
    {
        if (this->data) {
            T* pItem = static_cast<T*>(this->data);
            uint32_t uiCount = size;
            for (uint32_t i = 0; i < uiCount; ++i, ++pItem)
                pItem->~T();
            Allocator::Deallocate();
            size = 0;
        }
    }
    T& operator[](uint32_t auiIndex) { return static_cast<T*>(this->data)[auiIndex]; }
    uint32_t Add(const T& arItem)
    {
        uint32_t uiIndex;
        {
            BSTArrayAllocatorFunctor<Allocator> functor(this);
            uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        }
        if (uiIndex != 0xffffffff) {
            T* pItem = &static_cast<T*>(this->data)[uiIndex];
            if (pItem)
                new (pItem) T(arItem);
        }
        return uiIndex;
    }
};

template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {
public:
    explicit BSScrapArray(uint32_t auiReserve) : BSTArray<T, BSScrapArrayAllocator>(auiReserve) {}
    __forceinline ~BSScrapArray() {}
};


enum DEFAULT_OBJECT {};

struct Vec3 {
    Vec3() {}
    Vec3(const Vec3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}
    float x;
    float y;
    float z;
};




class BGSAnimationSubGraphDataSingleton {
public:
    enum Role { ROLE_0 = 0 };
};

namespace AnimationSystemUtils {
class UtilsClipData {
public:
    ~UtilsClipData();
    char pad[0x20];
};
}

struct MeasuredObject {
    BSScrapArray<AnimationSystemUtils::UtilsClipData> clipsA;   // 00
    void* p20;                                                  // 20
};

namespace InteractionUtils {
struct InteractionData : public MeasuredObject {
    BSFixedString strName;   // 28
    void* pIdle;             // 30
};

bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFlag, BGSAnimationSubGraphDataSingleton::Role aeRole, unsigned int auiAction, const TESObjectREFR* apRef, const TESObjectREFR& arTarget, const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arDataA);
bool CollectInteractionData(const TESRace& arRace, SEX aeSex, bool abFlag, BGSAnimationSubGraphDataSingleton::Role aeRole, unsigned int auiAction, const TESObjectREFR* apRef, const IKeywordFormBase* apKeywords, const EVENT_COLLECT_FILTER* apFilter, BSScrapArray<InteractionData>& arDataA);
}

bool ScaleByMeasurement(float afScale, MeasuredObject* apObject, Vec3* apOffset, void* apOut, float* apDist);

// Q14: the default offset has no name in the symbol map
extern Vec3 NiPoint3_ZERO;

namespace PathBuilderFlight {
class ActionInfo {
public:
    ActionInfo() : pIdle(0), vOffset(NiPoint3_ZERO), fDist(0), fRatio(0) {}

    void* pIdle;       // 00
    Vec3 vOffset;      // 08
    NiPoint3 vOut;     // 14
    float fOut;        // 20
    float fDist;       // 24
    float fRatio;      // 28
};

void CollectActionInfo(DEFAULT_OBJECT aeAction, NiPointer<TESObjectREFR>& arspRef, BSScrapArray<PathBuilderFlight::ActionInfo>& arActionInfoA, TESObjectREFR* apTargetRef);
}

// src: PC_PDB_2019 0x14079fe60
void PathBuilderFlight::CollectActionInfo(DEFAULT_OBJECT aeAction, NiPointer<TESObjectREFR>& arspRef, BSScrapArray<PathBuilderFlight::ActionInfo>& arActionInfoA, TESObjectREFR* apTargetRef)
{
    if (!arspRef)
        return;
    BSScrapArray<InteractionUtils::InteractionData> actionIdlesA(8);
    TESObjectREFR* pRef = arspRef;
    Actor* pActor = pRef->cFormType == 0x41 ? static_cast<Actor*>(pRef) : 0;
    if (pActor) {
        if (apTargetRef) {
            TESRace* pRace = pActor->pRace;
            InteractionUtils::CollectInteractionData(*pRace, pActor->GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_0, aeAction, pRef, *apTargetRef, 0, actionIdlesA);
        } else {
            TESRace* pRace = pActor->pRace;
            InteractionUtils::CollectInteractionData(*pRace, pActor->GetSex(), false, BGSAnimationSubGraphDataSingleton::ROLE_0, aeAction, pRef, (const IKeywordFormBase*)0, 0, actionIdlesA);
        }
    }
    for (uint32_t i = 0; i < actionIdlesA.size; ++i) {
        ActionInfo info;
        info.pIdle = actionIdlesA[i].pIdle;
        ScaleByMeasurement(arspRef->GetScale(), &actionIdlesA[i], &info.vOffset, &info.vOut, &info.fDist);
        if (info.fDist > 0.0f)
            info.fRatio = sqrtf(info.vOffset.x * info.vOffset.x + info.vOffset.y * info.vOffset.y) / info.fDist;
        arActionInfoA.Add(info);
    }
}
}   // namespace ns_PathBuilderFlight_CollectActionInfo
#pragma pop_macro("BSSCRAPARRAY_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
