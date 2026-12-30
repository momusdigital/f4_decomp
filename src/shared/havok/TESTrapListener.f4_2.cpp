// Functions of shared/havok/TESTrapListener in the original source (src: PDB 1.10.155).
#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <emmintrin.h>
#include <intrin.h>
#include "Setting.h"
#include "BSHandleRefObject.h"
#include "shared/HandleManager.h"
#include "BSTSingletonImplicit.h"
#include "NiRefObject.h"
#include "NiPointer.h"
#include "types/BGSKeyword.h"
#include "types/TBO_InstanceData.h"
#include "IAnimationGraphManagerHolder.h"
#include "NiAVObject.h"
#include "shared/BSPrecisionTimer.h"
#include "hknpCollisionTypes.h"

// @f4 0x140641870  shared/havok/TESTrapListener.cpp:342
#pragma push_macro("VSLOT")
#pragma push_macro("VSLOT10")
namespace ns_ActiveTriggers_BodyInTrigger {
void BSTArrayBase_ctor(BSTArrayBase* apArray);
void BSTArrayBase_dtor(BSTArrayBase* apArray);




template <uint32_t INDEX_BITS, uint32_t AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle() : uiHandle(0) {}
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : uiHandle(arHandle.uiHandle) {}

    uint32_t uiHandle;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};


template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static bool GetSmartPointer(BSPointerHandle<T>& ahHandle, NiPointer<T>& aspSmartPointerOut);
};


class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
    virtual bool HasKeyword(const BGSKeyword* apKeyword, const TBO_InstanceData* apData) const;
};

class BSTEventSinkA_ { public: virtual void ProcessEventA_(); };
class BSTEventSinkB_ { public: virtual void ProcessEventB_(); };
class BSTEventSinkC_ { public: virtual void ProcessEventC_(); };

class TESForm
{
public:
    virtual ~TESForm();

    uint8_t unk08[0x12];
    uint8_t formType;
    uint8_t unk1b[5];
};

class TESBoundObject : public TESForm
{
public:
};


class TESActorBaseData
{
public:
    uint8_t unk000[0x1ac];
    int32_t iLevel;
};

#define VSLOT(n) virtual void VSlot##n();
#define VSLOT10(a) VSLOT(a##0) VSLOT(a##1) VSLOT(a##2) VSLOT(a##3) VSLOT(a##4) VSLOT(a##5) VSLOT(a##6) VSLOT(a##7) VSLOT(a##8) VSLOT(a##9)

class TESObjectREFR : public TESForm, public BSHandleRefObject, public BSTEventSinkA_, public BSTEventSinkB_, public BSTEventSinkC_, public IAnimationGraphManagerHolder, public IKeywordFormBase
{
public:
    VSLOT10(0) VSLOT10(1) VSLOT10(2) VSLOT10(3) VSLOT10(4) VSLOT10(5) VSLOT10(6)
    VSLOT10(7) VSLOT10(8) VSLOT10(9) VSLOT10(10) VSLOT10(11) VSLOT10(12) VSLOT10(13)
    VSLOT(140) VSLOT(141) VSLOT(142) VSLOT(143)
    virtual TESActorBaseData* GetActorBaseData() const;
    VSLOT(145) VSLOT(146) VSLOT(147) VSLOT(148) VSLOT(149)
    VSLOT10(15) VSLOT10(16) VSLOT10(17)
    VSLOT(180) VSLOT(181) VSLOT(182) VSLOT(183) VSLOT(184) VSLOT(185) VSLOT(186) VSLOT(187) VSLOT(188) VSLOT(189) VSLOT(190)
    virtual bool IsDead(bool abNotEssential) const;

    static TESObjectREFR* FindReferenceFor3D(NiAVObject* apObject);
    TESBoundObject* GetObjectReference() const { return pObjectReference; }
    BSPointerHandle<TESObjectREFR> GetHandle();

    uint8_t unk058[0x88];
    TESBoundObject* pObjectReference;
};

class Actor : public TESObjectREFR
{
public:
    bool IsKnockedOut() const;
    void HandleMustStopTrigger();
};

class TESObjectACTI
{
public:
    static bool GetCanInteract(TESObjectREFR& arRef, TESObjectREFR& arActivator);
};



class bhkNPCollisionObject
{
public:
    static bhkNPCollisionObject* Getbhk(const hknpBody& arBody);

    uint8_t unk00[0x10];
    NiAVObject* pSceneObject;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    void Deallocate();
    const void* QBuffer() const { return bLocal ? aBuffer : pHeap; }

    uint32_t uiAllocSize : 31;
    uint32_t bLocal : 1;
    union
    {
        void* pHeap;
        char aBuffer[8];
    };
};

template <uint32_t N>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore
{
public:
    BSTSmallArrayHeapAllocator()
    {
        uiAllocSize = 0;
        bLocal = 1;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    BSTArray() { BSTArrayBase_ctor(this); }
    ~BSTArray()
    {
        if (Allocator::QBuffer())
        {
            Allocator::Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
    }
    uint32_t Add(const T& arItem);
    T& operator[](uint32_t auiIndex) { return (Allocator::data)[auiIndex]; }
};

template <class T, class Allocator>
uint32_t AddUnique(BSTArray<T, Allocator>& arArray, const T& arItem);


class BSPrecisionTimeStamp
{
public:
    BSPrecisionTimeStamp() : iTime(BSPrecisionTimer::GetTimer()) {}
    void Reset() { iTime = BSPrecisionTimer::GetTimer(); }
    float ElapsedTime() const;

    int64_t iTime;
};

namespace ActiveTriggers
{
    struct TrapTriggerInfo
    {
        TrapTriggerInfo(BSPointerHandle<TESObjectREFR> ahTrap, BSPointerHandle<TESObjectREFR> ahTriggered) : hTrap(ahTrap), hTriggered(ahTriggered)
        {
            Timer.Reset();
        }

        BSPointerHandle<TESObjectREFR> hTrap;
        BSPointerHandle<TESObjectREFR> hTriggered;
        BSTArray<hknpBodyId, BSTSmallArrayHeapAllocator<4> > Bodies;
        BSPrecisionTimeStamp Timer;
    };

    __declspec(noalias) bool CompareTrapTriggerInfo(const TrapTriggerInfo& arA, const TrapTriggerInfo& arB);
    void BodyInTrigger(const hknpBody& arHitBody, NiPointer<TESObjectREFR>& arspTriggerRef);
}

template <>
class BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    uint32_t Add(const ActiveTriggers::TrapTriggerInfo& arItem);
    ActiveTriggers::TrapTriggerInfo& operator[](uint32_t auiIndex) { return ((ActiveTriggers::TrapTriggerInfo*)data)[auiIndex]; }
};

class BGSDefaultObjectManager
{
public:
    uint8_t unk000[0x690];
    BGSKeyword* pMustStopKeyword;
};


class BGSDestructibleObjectForm
{
public:
    struct Data
    {
        uint32_t uiHealth;
        uint8_t cNumStages;
        uint8_t cFlags;
    };

    static BGSDestructibleObjectForm* GetDestructionForm(TESForm* apForm);

    void* pVTable;
    Data* pData;
};

class TaskQueueInterface
{
public:
    void QueueScriptFunctionCall(uint32_t auiFunction, TESObjectREFR* apRef, ...);
};

namespace TESObjectREFR_Events
{
    void SendTrigger(const NiPointer<TESObjectREFR>& arspTrap, const NiPointer<TESObjectREFR>& arspTriggered);
    void SendTriggerEnter(const NiPointer<TESObjectREFR>& arspTrap, const NiPointer<TESObjectREFR>& arspTriggered);
}

extern BSTArray<ActiveTriggers::TrapTriggerInfo, BSTArrayHeapAllocator> ActiveTriggers_ActiveTriggersA;
extern BSSpinLock ActiveTriggers_TriggerDataLock;
extern Actor* TESObjectREFR_pPlayerRefr;
extern TaskQueueInterface* TaskQueueInterface_pInstance;
extern SettingT<INISettingCollection> fTriggerEventDelayMS;

// src: PC_PDB_2019 0x140641870
void ActiveTriggers::BodyInTrigger(const hknpBody& arHitBody, NiPointer<TESObjectREFR>& arspTriggerRef)
{
    bhkNPCollisionObject* pcollision = bhkNPCollisionObject::Getbhk(arHitBody);
    if (!pcollision)
        return;
    TESObjectREFR* pref = TESObjectREFR::FindReferenceFor3D(pcollision->pSceneObject);
    if (!pref)
        return;
    if (arspTriggerRef->pObjectReference->formType == 0x1b && !TESObjectACTI::GetCanInteract(*pref, *arspTriggerRef))
        return;

    Actor* pactor = pref->formType == 0x41 ? static_cast<Actor*>(pref) : 0;
    bool bcheckDead = pactor && (arHitBody.m_collisionFilterInfo & 0x7f) != 0x1e;
    bool bdead = pref->IsDead(false) || (pactor && pactor->IsKnockedOut());
    if (bcheckDead && !bdead)
        return;

    BSAutoLock<BSSpinLock> locker(ActiveTriggers_TriggerDataLock);
    BSPointerHandle<TESObjectREFR> htriggeredRef = pref->GetHandle();
    TrapTriggerInfo temp(arspTriggerRef->GetHandle(), htriggeredRef);

    uint32_t uiindex = (uint32_t)-1;
    TrapTriggerInfo* pinfos = 0;
    const uint32_t uisize = ActiveTriggers_ActiveTriggersA.size;
    uint32_t i = 0;
    if (uisize)
    {
        pinfos = (TrapTriggerInfo*)ActiveTriggers_ActiveTriggersA.data;
        for (; i < uisize; ++i)
        {
            if (uiindex != (uint32_t)-1)
                break;
            if (CompareTrapTriggerInfo(pinfos[i], temp))
                uiindex = i;
        }
    }

    if (uiindex != (uint32_t)-1)
    {
        AddUnique(pinfos[uiindex].Bodies, arHitBody.m_id);
        const float fdelay = fTriggerEventDelayMS.uValue.f;
        if (ActiveTriggers_ActiveTriggersA[uiindex].Timer.ElapsedTime() > fdelay)
        {
            {
                NiPointer<TESObjectREFR> sptriggered;
                BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htriggeredRef, sptriggered);
                TESObjectREFR_Events::SendTrigger(arspTriggerRef, sptriggered);
            }
            ActiveTriggers_ActiveTriggersA[uiindex].Timer.Reset();
        }
    }
    else
    {
        temp.Bodies.Add(arHitBody.m_id);
        ActiveTriggers_ActiveTriggersA.Add(temp);
        if (pactor && pactor == TESObjectREFR_pPlayerRefr)
        {
            BGSKeyword* pkeyword = BSTSingletonImplicit<BGSDefaultObjectManager>::QInstance().pMustStopKeyword;
            if (pkeyword && arspTriggerRef->HasKeyword(pkeyword, 0))
                pactor->HandleMustStopTrigger();
        }
        {
            NiPointer<TESObjectREFR> sptriggered;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(htriggeredRef, sptriggered);
            TESObjectREFR_Events::SendTriggerEnter(arspTriggerRef, sptriggered);
        }
        if (pactor && pactor->GetActorBaseData()->iLevel >= 2)
        {
            BGSDestructibleObjectForm* pdestructible = BGSDestructibleObjectForm::GetDestructionForm(arspTriggerRef->GetObjectReference());
            if (pdestructible && pdestructible->pData && (pdestructible->pData->cFlags & 2) > 0)
                TaskQueueInterface_pInstance->QueueScriptFunctionCall(0x116c, arspTriggerRef, (double)(float)pdestructible->pData->uiHealth);
        }
    }
}
}   // namespace ns_ActiveTriggers_BodyInTrigger
#pragma pop_macro("VSLOT")
#pragma pop_macro("VSLOT10")
