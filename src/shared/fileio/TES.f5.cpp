// Functions of shared/fileio/TES in the original source (src: PDB 1.10.155).
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "IKeywordFormBase.h"
#include "ActorValueOwner.h"
#include "TESForm.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "BSTArray.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <xmmintrin.h>
#include <float.h>
#include "BSHandleRefObject.h"
#include "BSTEventSink.h"
#include "IAnimationGraphManagerHolder.h"
#include "BSTArray_inst.h"
#include "BSTEventSource.h"
#include "types/BSAnimationGraphEvent.h"
#include "types/TESObjectCELL.h"

// @f4 0x140107b20  shared/fileio/TES.h:779
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences {
#define BSTARRAY_SPECIAL_MEMBERS
class __declspec(align(16)) NiPoint3A : public NiPoint3 {
public:
    NiPoint3A(const NiPoint3& point) { x = point.x; y = point.y; z = point.z; }
    NiPoint3A(__m128 value) { _mm_store_ps(&x, value); }
    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& other) const {
        return _mm_sub_ps(*this, other);
    }
    float SqrLength() const {
        __m128 sum = _mm_mul_ps(*this, *this);
        __m128 yz = _mm_shuffle_ps(sum, sum, _MM_SHUFFLE(2, 1, 2, 1));
        sum = _mm_add_ss(sum, yz);
        yz = _mm_shuffle_ps(yz, yz, _MM_SHUFFLE(1, 1, 1, 1));
        sum = _mm_add_ss(sum, yz);
        return _mm_cvtss_f32(_mm_shuffle_ps(sum, sum, 0));
    }
};
static inline float SqrXYLength(const NiPoint3& point) {
    return point.y * point.y + point.x * point.x;
}
struct BSActiveGraphIfInactiveEvent;
namespace BGSInventoryListEvent { struct Event; }
namespace ActorValueEvents { struct ActorValueChangedEvent; }
struct OBJ_REFR {
    NiPoint3A Angle, Location;
    TESBoundObject* pObjectReference;
};
class TESObjectREFR : public TESForm, public BSHandleRefObject,
    public BSTEventSink<BSActiveGraphIfInactiveEvent>, public BSTEventSink<BSAnimationGraphEvent>,
    public BSTEventSink<BGSInventoryListEvent::Event>, public IAnimationGraphManagerHolder,
    public IKeywordFormBase, public ActorValueOwner,
    public BSTEventSource<ActorValueEvents::ActorValueChangedEvent> {
public:
    TESObjectCELL* pParentCell;
    OBJ_REFR data;
};
template<class T> class NiPointer { public: T* m_pObject; };
namespace BSContainer { enum ForEachResult { kStop, kContinue }; }
template<class T> struct BSScrapArray : public BSScrapArrayAllocator, public BSTArrayBase {};
struct BaseObjectSet {
    void* pUnk;
    TESBoundObject** pData;
    unsigned int uiCapacity, uiPad;
    unsigned int uiSize;
};
namespace {
struct CollectReferences {
    BSScrapArray<NiPointer<TESObjectREFR> >* pArray;
    __forceinline BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& aspRef) const {
        BSScrapArray<NiPointer<TESObjectREFR> >& kArray = *pArray;
        unsigned int uiIndex = kArray.AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(&kArray), kArray.capacity, sizeof(NiPointer<TESObjectREFR>));
        if (uiIndex != (unsigned int)-1) {
            NiPointer<TESObjectREFR>* pElem = static_cast<NiPointer<TESObjectREFR>*>(kArray.data) + uiIndex;
            if (pElem) {
                TESObjectREFR* pRef = aspRef.m_pObject;
                pElem->m_pObject = pRef;
                if (pRef) pRef->IncRefCount();
                pElem->m_pObject = pRef;
            }
        }
        return BSContainer::kContinue;
    }
};
template<class T> struct FilterReferencesOfAnyBaseObjectOfSet {
    const BaseObjectSet* pSet;
    T& rFunc;
    __forceinline BSContainer::ForEachResult operator()(const NiPointer<TESObjectREFR>& aspRef) const {
        BSContainer::ForEachResult result = BSContainer::kContinue;
        if (aspRef.m_pObject) {
            const TESBoundObject* pBase = aspRef.m_pObject->data.pObjectReference;
            unsigned int uiIndex = (unsigned int)-1;
            for (unsigned int i = 0; i < pSet->uiSize && uiIndex == (unsigned int)-1; ++i)
                if (pSet->pData[i] == pBase)
                    uiIndex = i;
            if (uiIndex != (unsigned int)-1)
                result = rFunc(aspRef);
        }
        return result;
    }
};
typedef FilterReferencesOfAnyBaseObjectOfSet<CollectReferences> KeywordFilter;
}
class TES {
public:
    template<class T> struct FilterRefsByRadius {
        const T& rFunc;
        const NiPoint3& rCenter;
        float fRadius, fRadiusSqr;
        bool bOriginOnly, bXYOnly;
        BSContainer::ForEachResult operator()(TESObjectREFR* apRef) const;
    };
};
extern float TESObjectREFR_GetModelBoundSize(TESObjectREFR*);
// src: PC_PDB_2019 0x140107b20
template<> BSContainer::ForEachResult TES::FilterRefsByRadius<KeywordFilter>::operator()(TESObjectREFR* apRef) const
{
    BSContainer::ForEachResult result = BSContainer::kContinue;
    float distance = FLT_MAX;
    if (apRef)
        distance = bXYOnly ? SqrXYLength(apRef->data.Location - rCenter)
                           : (apRef->data.Location - rCenter).SqrLength();
    if (bOriginOnly) {
        if (distance <= fRadiusSqr) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = rFunc(spref);
            if (apRef) apRef->DecRefCount();
        }
    } else if (apRef) {
        float radius = fRadius + TESObjectREFR_GetModelBoundSize(apRef);
        radius *= radius;
        if (distance <= radius) {
            NiPointer<TESObjectREFR> spref = { apRef };
            if (apRef) apRef->IncRefCount();
            result = rFunc(spref);
            if (apRef) apRef->DecRefCount();
        }
    }
    return result;
}
}   // namespace ns_TES_FilterRefsByRadius_operator_call_FilterReferencesOfAnyBaseObjectOfSet_CollectReferences
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")
