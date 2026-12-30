// Functions of game/interface/hud/HUDRadiationModel in the original source (src: PDB 1.10.155).
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS
#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Setting.h"
#include "BSTEventSink.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "shared/BSTIteratorBase.h"
#include "BSTEventSource.h"
#include "shared/ArrayEqualFunctor.h"
#include "BSTSingletonImplicit.h"
#include "Actor.h"
#include "shared/BSTArrayIteratorBase.h"
#include "shared/BSTArrayConstIterator.h"
#include "shared/BSTValueRequestEvent.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "types/PlayerRadiationDamageData.h"
#include "types/ActiveEffect.h"
#include "types/CurrentRadsPercentOfLethal.h"
#include "types/CurrentRadiationSourceCount.h"

// @f4 0x140aaa6c0  game/interface/hud/HUDRadiationModel.cpp:334
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDRadiationModel_ProcessEvent_PlayerActiveEffectChanged {
// HUDRadiationModel::ProcessEvent(const PlayerActiveEffectChanged::Event&, BSTEventSource<PlayerActiveEffectChanged::Event>*)
// src: PC_PDB_2019 0x140aaa6c0
// src: PDB 1.10.155 (class, struct, member, parameter, local and enumerator names of the stand-in types; untouched ranges
// are gaps named by their offset)
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS


enum BSEventNotifyControl : int
{
    Continue = 0,
    Stop = 1
};

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

struct BSIntrusiveRefCounted
{
public:
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arspOther) const { return pPtr == arspOther.pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

private:
    T* pPtr;
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

private:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

private:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[8 + SIZE];
    } ExtendedBuffer;
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(QBuffer())[aiIndex]; }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        if (uiNewIndex != 0xFFFFFFFF)
            ConstructItems<const T&>(uiNewIndex, 1, aValue);
        return uiNewIndex;
    }

    void Clear(bool abFreeMemory);
    void RemoveFast(unsigned int, unsigned int);

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0)
    {
        T* pSlot = static_cast<T*>(QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            new (pSlot) T(aP0);
    }
};

template <class T, int ELEMENT_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ELEMENT_COUNT> >
{
};


template <class T, class TEqual, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue, unsigned int aiStartIndex, const TEqual& arFunctor)
{
    unsigned int uiFoundIndex = 0xFFFFFFFF;
    for (unsigned int uiIndex = aiStartIndex; uiIndex < arArray.size && uiFoundIndex == 0xFFFFFFFF; ++uiIndex)
    {
        if (arFunctor(arArray[uiIndex], arValue))
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

template <class T, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, TSought>());
}

class ActorValueInfo
{
public:
    bool operator==(const ActorValueInfo* apInfo) const { return this == apInfo; }
};


class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static const ActorValueInfo& QRADS() { return *QInstance().pRADS; }
    static const ActorValueInfo& QRAD_INGESTION_RESISTANCE() { return *QInstance().pRAD_INGESTION_RESISTANCE; }

private:
    uint8_t unknown000[0x1d0];
    ActorValueInfo* pRADS;                       // 1d0
    uint8_t unknown1d8[0x128];
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;   // 300
};

class EffectSetting
{
public:
    struct EffectSettingData
    {
        uint8_t unknown00[0x68];
        ActorValueInfo* pPrimaryAV;     // 68
        uint8_t unknown70[0x18];
        ActorValueInfo* pSecondaryAV;   // 88
    };

    const ActorValueInfo* QPrimaryAV() const { return data.pPrimaryAV; }
    const ActorValueInfo* QSecondaryAV() const { return data.pSecondaryAV; }
    const ActorValueInfo* GetResistanceVariable() const;

protected:
    uint8_t unknown00[0x70];
    EffectSettingData data;   // 70
};

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    enum ActiveEffectFlags : int
    {
        INACTIVE = 0x8000
    };

    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    bool IsFlagSet(ActiveEffectFlags aeFlag) const { return (uiFlags & aeFlag) != 0; }
    bool IsActive() const { return !IsFlagSet(INACTIVE); }

private:
    uint8_t unknown0c[0x78];
    unsigned int uiFlags;   // 84
};

class BSTimer
{
public:
    unsigned __int64 QTimeMS() const { return uiLastTime; }

protected:
    uint8_t unknown00[0x18];
    unsigned __int64 uiLastTime;   // 18
};

// a .data global with no name in the shared map: the application timer (appTimer, src: PDB 1.10.155)
extern BSTimer appTimer;

class CountdownTimer
{
public:
    void StartCountdownMS(unsigned int auiCountdownMS)
    {
        StartTime = appTimer.QTimeMS();
        EndTime = appTimer.QTimeMS() + auiCountdownMS;
        IsActive = true;
    }

private:
    unsigned __int64 StartTime;   // 0
    unsigned __int64 EndTime;     // 8
    bool IsActive;                // 10
};

struct PlayerRadiationDamageData
{
    PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);
    bool operator==(const PlayerRadiationDamageData& arRHS) const;
    bool IsActive() const;
    bool IsRadsEffect() const;
    bool IsIngestionDamage() const;

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;   // 0
};

namespace PlayerActiveEffectChanged
{
    enum Status : int
    {
        ADDED = 0,
        REMOVED = 1,
        ACTIVE_STATUS_CHANGED = 2
    };

    struct Event
    {
        BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;   // 0
        Status eStatus;                                                             // 8
    };
}

struct EndLoadGameEvent;

namespace nsUIDebug
{
    class UIDebugLogger_NoOp
    {
    };
}

class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>, public nsUIDebug::UIDebugLogger_NoOp
{
public:
    virtual ~HUDRadiationModel();

private:
    virtual BSEventNotifyControl ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>*);
    void AddActiveEffect(const PlayerRadiationDamageData& arDamageData);
    void RemoveActiveEffect(const PlayerRadiationDamageData& arDamageData);

    uint8_t unknown010[0xe8];
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;   // f8
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;       // 188
    CountdownTimer RadsSoundTimer;                                       // 218
    CountdownTimer RadWarningDisplayTimer;                               // 230
    CountdownTimer IngestionRadiationTimer;                              // 248
    uint8_t unknown260[0x8];
    unsigned int CurrSoundTier;                                          // 268
    BSSpinLock RadiationDamageArrayLock;                                 // 26c
};

extern SettingT<INISettingCollection> bAccumulateInstantDamage;
extern SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS;

PlayerRadiationDamageData::PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) :
    spEffect(arspEffect)
{
}

bool PlayerRadiationDamageData::operator==(const PlayerRadiationDamageData& arRHS) const
{
    return spEffect == arRHS.spEffect;
}

bool PlayerRadiationDamageData::IsActive() const
{
    return spEffect != nullptr && spEffect->IsActive();
}

bool PlayerRadiationDamageData::IsRadsEffect() const
{
    bool bRadsEffect = false;
    if (spEffect != nullptr)
    {
        const EffectSetting* pSetting = spEffect->QEffectSetting();
        bRadsEffect = ActorValue::QRADS() == pSetting->QPrimaryAV() || ActorValue::QRADS() == pSetting->QSecondaryAV();
    }
    return bRadsEffect;
}

bool PlayerRadiationDamageData::IsIngestionDamage() const
{
    bool bIngestionDamage = false;
    if (spEffect != nullptr)
    {
        const EffectSetting* pSetting = spEffect->QEffectSetting();
        bIngestionDamage = ActorValue::QRAD_INGESTION_RESISTANCE() == pSetting->GetResistanceVariable();
    }
    return bIngestionDamage;
}

BSEventNotifyControl HUDRadiationModel::ProcessEvent(const PlayerActiveEffectChanged::Event& arEvent, BSTEventSource<PlayerActiveEffectChanged::Event>*)
{
    PlayerRadiationDamageData damageData(arEvent.spEffect);
    if (damageData.IsRadsEffect())
    {
        switch (arEvent.eStatus)
        {
        case PlayerActiveEffectChanged::ADDED:
            if (damageData.IsActive())
            {
                AddActiveEffect(damageData);
            }
            break;

        case PlayerActiveEffectChanged::REMOVED:
            if (damageData.IsActive())
            {
                RemoveActiveEffect(damageData);
            }
            break;

        case PlayerActiveEffectChanged::ACTIVE_STATUS_CHANGED:
            if (damageData.IsActive())
            {
                AddActiveEffect(damageData);
            }
            else
            {
                RemoveActiveEffect(damageData);
            }
            break;
        }
    }
    return Continue;
}

// @f4-second-body 0x140aaa960
// src: PC_PDB_2019 0x140aaa960
void HUDRadiationModel::AddActiveEffect(const PlayerRadiationDamageData& arDamageData)
{
    BSAutoLock<BSSpinLock> damageLock(RadiationDamageArrayLock);
    if (arDamageData.IsIngestionDamage())
    {
        if (!bAccumulateInstantDamage.uValue.b)
        {
            IngestionDamageA.Clear(true);
        }
        IngestionDamageA.Add(arDamageData);
        IngestionRadiationTimer.StartCountdownMS(uInstantRadiationDisplayDurationMS.uValue.u);
    }
    else
    {
        const unsigned int uiFoundIndex = Find(EnvironmentalDamageA, arDamageData);
        if (uiFoundIndex == 0xFFFFFFFF)
        {
            EnvironmentalDamageA.Add(arDamageData);
        }
    }
}

// @f4-second-body 0x140aaaac0
// src: PC_PDB_2019 0x140aaaac0
void HUDRadiationModel::RemoveActiveEffect(const PlayerRadiationDamageData& arDamageData)
{
    BSAutoLock<BSSpinLock> damageLock(RadiationDamageArrayLock);

    const unsigned int uiFoundIndex = Find(EnvironmentalDamageA, arDamageData);
    if (uiFoundIndex != 0xFFFFFFFF)
    {
        EnvironmentalDamageA.RemoveFast(uiFoundIndex, 1);
    }
}
}   // namespace ns_HUDRadiationModel_ProcessEvent_PlayerActiveEffectChanged
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140aaa800  game/interface/hud/HUDRadiationModel.cpp:150
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDRadiationModel_AcquireActiveRadiationEffects {
// HUDRadiationModel::AcquireActiveRadiationEffects()
// src: PC_PDB_2019 0x140aaa800
// src: PDB 1.10.155 (class, struct, member, parameter, local and enumerator names of the stand-in types; untouched ranges
// are gaps named by their offset)
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct BSIntrusiveRefCounted
{
public:
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& arspOther) : pPtr(arspOther.pPtr) { RefCountPolicy<T>::Acquire(arspOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& arspOther) const { return pPtr == arspOther.pPtr; }
    bool operator!=(const T* apOther) const { return pPtr != apOther; }

private:
    T* pPtr;
};

template <class T>
class BSTArrayConstIterator
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayConstIterator() {}

    bool operator!=(const BSTArrayConstIterator& aCIt) const { return pCurrent != aCIt.pCurrent; }

protected:
    BSTArrayConstIterator(const T* apCurrent) : pCurrent(apCurrent) {}

    const T* pCurrent;
};

template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

private:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

private:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[8 + SIZE];
    } ExtendedBuffer;
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer())); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : static_cast<T*>(QBuffer()) + size); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(QBuffer())[aiIndex]; }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        if (uiNewIndex != 0xFFFFFFFF)
            ConstructItems<const T&>(uiNewIndex, 1, aValue);
        return uiNewIndex;
    }

    void Clear(bool abFreeMemory);

    template <class TCallback>
    BSContainer::ForEachResult ForEach(TCallback& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0)
    {
        T* pSlot = static_cast<T*>(QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            new (pSlot) T(aP0);
    }
};

template <class T, int ELEMENT_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ELEMENT_COUNT> >
{
};


template <class T, class TEqual, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue, unsigned int aiStartIndex, const TEqual& arFunctor)
{
    unsigned int uiFoundIndex = 0xFFFFFFFF;
    for (unsigned int uiIndex = aiStartIndex; uiIndex < arArray.size && uiFoundIndex == 0xFFFFFFFF; ++uiIndex)
    {
        if (arFunctor(arArray[uiIndex], arValue))
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

template <class T, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, TSought>());
}

class ActorValueInfo
{
public:
    bool operator==(const ActorValueInfo* apInfo) const { return this == apInfo; }
};


class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static const ActorValueInfo& QRADS() { return *QInstance().pRADS; }
    static const ActorValueInfo& QRAD_INGESTION_RESISTANCE() { return *QInstance().pRAD_INGESTION_RESISTANCE; }

private:
    uint8_t unknown000[0x1d0];
    ActorValueInfo* pRADS;                       // 1d0
    uint8_t unknown1d8[0x128];
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;   // 300
};

class EffectSetting
{
public:
    struct EffectSettingData
    {
        uint8_t unknown00[0x68];
        ActorValueInfo* pPrimaryAV;     // 68
        uint8_t unknown70[0x18];
        ActorValueInfo* pSecondaryAV;   // 88
    };

    const ActorValueInfo* QPrimaryAV() const { return data.pPrimaryAV; }
    const ActorValueInfo* QSecondaryAV() const { return data.pSecondaryAV; }
    const ActorValueInfo* GetResistanceVariable() const;

protected:
    uint8_t unknown00[0x70];
    EffectSettingData data;   // 70
};

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    enum ActiveEffectFlags : int
    {
        INACTIVE = 0x8000
    };

    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    bool IsFlagSet(ActiveEffectFlags aeFlag) const { return (uiFlags & aeFlag) != 0; }
    bool IsActive() const { return !IsFlagSet(INACTIVE); }

private:
    uint8_t unknown0c[0x78];
    unsigned int uiFlags;   // 84
};

class ActiveEffectList
{
public:
    template <class TCallback>
    void ForEach(TCallback& arFunctor)
    {
        ++ucIterating;
        DataA.ForEach(arFunctor);
        --ucIterating;
    }

private:
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;   // 0
    unsigned char ucIterating;                                                                               // 18
};

class MagicTarget
{
public:
    struct AddTargetData;

    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& arData);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect*);
    virtual bool CanAddActiveEffect() const = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;

    template <class TCallback>
    void ForEachActiveEffect(TCallback& arFunc)
    {
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList)
            pList->ForEach(arFunc);
    }

private:
    uint8_t unknown08[0x10];
};


class Actor : public TESObjectREFR, public MagicTarget
{
public:
    virtual ~Actor();
};

class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};


class BSTimer
{
public:
    unsigned __int64 QTimeMS() const { return uiLastTime; }

protected:
    uint8_t unknown00[0x18];
    unsigned __int64 uiLastTime;   // 18
};

// a .data global with no name in the shared map: the application timer (appTimer, src: PDB 1.10.155)
extern BSTimer appTimer;

class CountdownTimer
{
public:
    void StartCountdownMS(unsigned int auiCountdownMS)
    {
        StartTime = appTimer.QTimeMS();
        EndTime = appTimer.QTimeMS() + auiCountdownMS;
        IsActive = true;
    }

private:
    unsigned __int64 StartTime;   // 0
    unsigned __int64 EndTime;     // 8
    bool IsActive;                // 10
};

struct PlayerRadiationDamageData
{
    PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect);
    bool operator==(const PlayerRadiationDamageData& arRHS) const;
    bool IsActive() const;
    bool IsRadsEffect() const;
    bool IsIngestionDamage() const;

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;   // 0
};

namespace PlayerActiveEffectChanged
{
    struct Event;
}

struct EndLoadGameEvent;

namespace nsUIDebug
{
    class UIDebugLogger_NoOp
    {
    };
}

class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>, public nsUIDebug::UIDebugLogger_NoOp
{
public:
    virtual ~HUDRadiationModel();

private:
    void AcquireActiveRadiationEffects();
    void AddActiveEffect(const PlayerRadiationDamageData& arDamageData);

    uint8_t unknown010[0xe8];
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;   // f8
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;       // 188
    CountdownTimer RadsSoundTimer;                                       // 218
    CountdownTimer RadWarningDisplayTimer;                               // 230
    CountdownTimer IngestionRadiationTimer;                              // 248
    uint8_t unknown260[0x8];
    unsigned int CurrSoundTier;                                          // 268
    BSSpinLock RadiationDamageArrayLock;                                 // 26c
};

extern SettingT<INISettingCollection> bAccumulateInstantDamage;
extern SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS;

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

PlayerRadiationDamageData::PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) :
    spEffect(arspEffect)
{
}

bool PlayerRadiationDamageData::operator==(const PlayerRadiationDamageData& arRHS) const
{
    return spEffect == arRHS.spEffect;
}

bool PlayerRadiationDamageData::IsActive() const
{
    return spEffect != nullptr && spEffect->IsActive();
}

bool PlayerRadiationDamageData::IsRadsEffect() const
{
    bool bRadsEffect = false;
    if (spEffect != nullptr)
    {
        const EffectSetting* pSetting = spEffect->QEffectSetting();
        bRadsEffect = ActorValue::QRADS() == pSetting->QPrimaryAV() || ActorValue::QRADS() == pSetting->QSecondaryAV();
    }
    return bRadsEffect;
}

bool PlayerRadiationDamageData::IsIngestionDamage() const
{
    bool bIngestionDamage = false;
    if (spEffect != nullptr)
    {
        const EffectSetting* pSetting = spEffect->QEffectSetting();
        bIngestionDamage = ActorValue::QRAD_INGESTION_RESISTANCE() == pSetting->GetResistanceVariable();
    }
    return bIngestionDamage;
}

void HUDRadiationModel::AcquireActiveRadiationEffects()
{
    if (pPlayer_2)
    {
        auto addRadsEffect = [this](const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) -> BSContainer::ForEachResult
        {
            PlayerRadiationDamageData damageData(arspEffect);
            if (damageData.IsActive() && damageData.IsRadsEffect())
            {
                AddActiveEffect(damageData);
            }
            return BSContainer::Continue;
        };
        pPlayer_2->ForEachActiveEffect(addRadsEffect);
    }
}

// @f4-second-body 0x140aaa960
// src: PC_PDB_2019 0x140aaa960
void HUDRadiationModel::AddActiveEffect(const PlayerRadiationDamageData& arDamageData)
{
    BSAutoLock<BSSpinLock> damageLock(RadiationDamageArrayLock);
    if (arDamageData.IsIngestionDamage())
    {
        if (!bAccumulateInstantDamage.uValue.b)
        {
            IngestionDamageA.Clear(true);
        }
        IngestionDamageA.Add(arDamageData);
        IngestionRadiationTimer.StartCountdownMS(uInstantRadiationDisplayDurationMS.uValue.u);
    }
    else
    {
        const unsigned int uiFoundIndex = Find(EnvironmentalDamageA, arDamageData);
        if (uiFoundIndex == 0xFFFFFFFF)
        {
            EnvironmentalDamageA.Add(arDamageData);
        }
    }
}
}   // namespace ns_HUDRadiationModel_AcquireActiveRadiationEffects
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140aaa960  game/interface/hud/HUDRadiationModel.cpp:387
namespace ns_HUDRadiationModel_AddActiveEffect {
class ActorValueInfo;
class ActorValue {
public:
    void* precedingValues[0x300 / sizeof(void*)];
    ActorValueInfo* ingestionResistance;
};


class EffectSetting {
public:
    const ActorValueInfo* GetResistanceVariable() const;

    bool UsesResistanceVariable(const ActorValueInfo* resistance) const {
        return resistance == GetResistanceVariable();
    }
};

class ActiveEffect {
public:
    EffectSetting* QEffectSetting() const;
};

struct PlayerRadiationDamageData {
    ActiveEffect* effect;

    bool IsIngestionEffect() const {
        bool isIngestion = false;
        if (effect) {
            const EffectSetting* setting = effect->QEffectSetting();
            isIngestion = setting->UsesResistanceVariable(
                BSTSingletonImplicit<ActorValue>::QInstance().ingestionResistance);
        }
        return isIngestion;
    }

    bool operator==(const PlayerRadiationDamageData& other) const { return effect == other.effect; }
};

template <unsigned InlineBytes>
class BSTSmallArrayHeapAllocator {
protected:
    enum { kInlineStorage = 0x80000000u };
    uint32_t capacityAndFlags;
    union {
        unsigned char inlineStorage[InlineBytes];
        void* heapStorage;
    };

    const void* GetData() const {
        return capacityAndFlags & kInlineStorage ? inlineStorage : heapStorage;
    }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Add(const T&);
    void Clear(bool);

    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->GetData())[index]; }
};

template <class T, class Allocator>
uint32_t FindEffect(const BSTArray<T, Allocator>& effects, const T& effect)
{
    uint32_t found = uint32_t(-1);
    for (uint32_t index = 0; index < effects.size && found == uint32_t(-1); ++index) {
        if (effects[index] == effect) {
            found = index;
        }
    }
    return found;
}

extern SettingT<INISettingCollection> bAccumulateInstantDamage;
extern SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS;
extern uint64_t appTimer_uiLastTime;

struct CountdownTimer {
    uint64_t StartTime;
    uint64_t EndTime;
    bool IsActive;

    void Start(uint32_t duration) {
        StartTime = appTimer_uiLastTime;
        EndTime = appTimer_uiLastTime + duration;
        IsActive = true;
    }
};

class HUDRadiationModel {
    void AddActiveEffect(const PlayerRadiationDamageData&);

    void* modelStorage[0xf8 / sizeof(void*)];
    BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> > activeEffects;
    BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> > ingestionEffects;
    CountdownTimer otherTimers[2];
    CountdownTimer ingestionTimer;
    uint32_t soundState;
    uint32_t displayState;
    uint32_t pendingState;
    BSSpinLock effectsLock;
};

// src: PC_PDB_2019 0x140aaa960
void HUDRadiationModel::AddActiveEffect(const PlayerRadiationDamageData& arDamageData)
{
    BSAutoLock<BSSpinLock> lock(effectsLock);
    if (arDamageData.IsIngestionEffect()) {
        if (!bAccumulateInstantDamage.uValue.b) {
            ingestionEffects.Clear(true);
        }
        ingestionEffects.Add(arDamageData);
        ingestionTimer.Start(uInstantRadiationDisplayDurationMS.uValue.u);
        return;
    }
    if (FindEffect(activeEffects, arDamageData) == uint32_t(-1)) {
        activeEffects.Add(arDamageData);
    }
}
}   // namespace ns_HUDRadiationModel_AddActiveEffect

// @f4 0x140aaaf90  game/interface/hud/HUDRadiationModel.cpp:243
namespace ns_HUDRadiationModel_CalculateIngestionDamage {
template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    uint32_t capacity;
    union
    {
        void* heap;
        char local[N];
    };
};


class RadiationDamageArray : public BSTSmallArrayHeapAllocator<0x80>, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const_iterator(const PlayerRadiationDamageData* apEntry) : pEntry(apEntry) {}
        const PlayerRadiationDamageData& operator*() const { return *pEntry; }
        const_iterator& operator++() { ++pEntry; return *this; }
        bool operator!=(const const_iterator& arOther) const { return pEntry != arOther.pEntry; }

        const PlayerRadiationDamageData* pEntry;
    };

    const PlayerRadiationDamageData* GetData() const
    {
        return static_cast<const PlayerRadiationDamageData*>((capacity & 0x80000000) ? static_cast<const void*>(local) : heap);
    }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : GetData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : GetData() + size); }
};

class HUDRadiationModel
{
public:
    uint8_t unk000[0x188];
    RadiationDamageArray IngestionDamageA;
    uint8_t unk218[0x54];
    BSSpinLock RadiationDamageArrayLock;

private:
    float CalculateIngestionDamage();
};

// src: PC_PDB_2019 0x140aaaf90
float HUDRadiationModel::CalculateIngestionDamage()
{
    BSAutoLock<BSSpinLock> locker(RadiationDamageArrayLock);
    float total = 0.0f;
    RadiationDamageArray::const_iterator it = IngestionDamageA.begin();
    const RadiationDamageArray::const_iterator& current = it;
    RadiationDamageArray::const_iterator last = IngestionDamageA.end();
    for (; current != last; ++it)
    {
        total += (*current).GetDamageAmount();
    }
    return total;
}
}   // namespace ns_HUDRadiationModel_CalculateIngestionDamage

// @f4 0x140aab080  game/interface/hud/HUDRadiationModel.cpp:258
namespace ns_HUDRadiationModel_CalculateEnvironmentalDamage {
class PlayerCharacter;

namespace PowerArmor
{
    bool QActorInPowerArmor(const Actor& arActor);
}

extern PlayerCharacter* pPlayer_2;
extern const float fPowerArmorEnvironmentalRadsMultiplier_uValue_str;


struct PlayerRadiationDamageData
{
    float GetDamageAmount() const;

    ActiveEffect* pEffect;
};

template <int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndLocal;
    void* pBuffer;
    char LocalBuffer[SIZE - sizeof(void*)];

    void* GetBuffer() throw() { return (uiCapacityAndLocal & 0x80000000) ? &pBuffer : pBuffer; }
};


template <class T>
class BSTArrayIterator : public BSTArrayIteratorBase
{
public:
    explicit BSTArrayIterator(T* apCurrent) throw() : pCurrent(apCurrent) {}
    template <class Array>
    BSTArrayIterator(Array& arArray, uint32_t auiIndex) throw()
    {
        if (!arArray.size)
            pCurrent = 0;
        else
            pCurrent = arArray.GetData() + auiIndex;
    }

    T& operator*() const throw() { return *pCurrent; }
    T* operator->() const throw() { return pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }

    T* pCurrent;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    __forceinline T* GetData() throw() { return static_cast<T*>(this->GetBuffer()); }
    __forceinline iterator begin() throw()
    {
        T* pFirst;
        if (!size)
            pFirst = 0;
        else
            pFirst = GetData();
        return iterator(pFirst);
    }
    __forceinline iterator end() throw()
    {
        T* pLast;
        if (!size)
            pLast = 0;
        else
            pLast = GetData() + size;
        return iterator(pLast);
    }

    void RemoveFast(uint32_t aiIndex, uint32_t aiHowMany);

    __forceinline iterator RemoveFast(iterator aWhere) throw()
    {
        uint32_t uiIndex = (uint32_t)(aWhere.pCurrent - GetData());
        RemoveFast(uiIndex, 1);
        return iterator(*this, uiIndex);
    }
    void RemoveAt(uint32_t aiIndex, uint32_t aiHowMany);
    __forceinline iterator RemoveAt(iterator aWhere) throw()
    {
        uint32_t uiIndex = (uint32_t)(aWhere.pCurrent - GetData());
        RemoveAt(uiIndex, 1);
        return iterator(*this, uiIndex);
    }

    template <class F>
    __forceinline void ConditionalRemove(const F& aFunctor, bool abRemoveFast) throw()
    {
        iterator curr = begin();
        while (true && curr != end())
        {
            if (aFunctor(*curr))
            {
                if (abRemoveFast)
                    curr = RemoveFast(curr);
                else
                    curr = RemoveAt(curr);
            }
            else
            {
                ++curr;
            }
        }
    }
};

template <class T, int N>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<N * sizeof(T)> >
{
};

class HUDRadiationModel
{
public:
    float CalculateEnvironmentalDamage();

    char pad00[0xf8];
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;
    char pad218[0x54];
    BSSpinLock RadiationDamageArrayLock;
};

// stands in for the lambda that sums the active damage and asks for the rest to be removed
struct SumEnvironmentalDamage
{
    explicit SumEnvironmentalDamage(float& arTotal) throw() : rTotal(arTotal) {}

    bool operator()(const PlayerRadiationDamageData& arData) const throw()
    {
        float fDamage = arData.GetDamageAmount();
        if (((unsigned char)~(arData.pEffect->uiFlags >> 15) & 1) && fDamage > 0.0f)
        {
            rTotal += fDamage;
            return false;
        }
        return true;
    }

    float& rTotal;
};

// src: PC_PDB_2019 0x140aab080
float HUDRadiationModel::CalculateEnvironmentalDamage()
{
    BSAutoLock<BSSpinLock> locker(RadiationDamageArrayLock);
    float environmentalDamage = 0.0f;
    EnvironmentalDamageA.ConditionalRemove(SumEnvironmentalDamage(environmentalDamage), true);
    if (PowerArmor::QActorInPowerArmor(*(Actor*)pPlayer_2))
        environmentalDamage *= fPowerArmorEnvironmentalRadsMultiplier_uValue_str;
    return environmentalDamage;
}
}   // namespace ns_HUDRadiationModel_CalculateEnvironmentalDamage

// @f4 0x140aab2b0  game/interface/hud/HUDRadiationModel.cpp:155
#pragma push_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma push_macro("BSTARRAY_SPECIAL_MEMBERS")
namespace ns_HUDRadiationModel_lambda_5cc831d3_operator_call {
// src: PDB 1.10.155 0x140aab2b0 (function name, parameter, local and capture; class, struct, member, parameter and enumerator
// names of the stand-in types; untouched ranges are gaps named by their offset)
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

namespace BSContainer
{
    enum ForEachResult : int
    {
        Stop = 0,
        Continue = 1,
        SkipChildren = 2
    };
}

struct BSIntrusiveRefCounted
{
public:
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

private:
    unsigned int uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && !apPtr->DecRef()) delete apPtr;
    }
};

template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer(const BSTSmartPointer& aRhs) : pPtr(aRhs.pPtr) { RefCountPolicy<T>::Acquire(aRhs.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    T* operator->() const { return pPtr; }
    bool operator==(const BSTSmartPointer& aRhs) const { return pPtr == aRhs.pPtr; }
    bool operator!=(const T* apPtr) const { return pPtr != apPtr; }

private:
    T* pPtr;
};


template <class T>
class BSTArrayIterator : public BSTArrayConstIterator<T>
{
    // the PDB's protected pointer constructor, which BSTArray::begin and end build, implies this friend
    template <class, class> friend class BSTArray;

public:
    ~BSTArrayIterator() {}

    T& operator*() const { return *const_cast<T*>(this->pCurrent); }
    BSTArrayIterator& operator++()
    {
        ++this->pCurrent;
        return *this;
    }

protected:
    BSTArrayIterator(T* apCurrent) : BSTArrayConstIterator<T>(apCurrent) {}
};

class BSTSmallArrayHeapAllocatorCore
{
public:
    unsigned int QAllocSize() const { return uiAllocSize; }
    const void* QBuffer() const { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }
    void* QBuffer() { return uiUsingInternalBuffer ? Buffer.InternalA : Buffer.pExternal; }

private:
    unsigned int uiAllocSize : 31;
    unsigned int uiUsingInternalBuffer : 1;
    union
    {
        unsigned char InternalA[8];
        void* pExternal;
    } Buffer;
};

template <int SIZE>
class BSTSmallArrayHeapAllocator
{
public:
    unsigned int QAllocSize() const { return ExtendedBuffer.Core.QAllocSize(); }
    const void* QBuffer() const { return ExtendedBuffer.Core.QBuffer(); }
    void* QBuffer() { return ExtendedBuffer.Core.QBuffer(); }

private:
    union
    {
        BSTSmallArrayHeapAllocatorCore Core;
        unsigned char BufferSpaceExtension[8 + SIZE];
    } ExtendedBuffer;
};

template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArrayIterator<T> begin() { return BSTArrayIterator<T>(size == 0 ? 0 : QBuffer()); }
    BSTArrayIterator<T> end() { return BSTArrayIterator<T>(size == 0 ? 0 : QBuffer() + size); }

    const T& operator[](unsigned int aiIndex) const { return static_cast<const T*>(QBuffer())[aiIndex]; }

    unsigned int Add(const T& aValue)
    {
        const unsigned int uiNewIndex = AddUninitialized();
        if (uiNewIndex != 0xFFFFFFFF)
            ConstructItems<const T&>(uiNewIndex, 1, aValue);
        return uiNewIndex;
    }

    void Clear(bool abFreeMemory);

    template <class TCallback>
    BSContainer::ForEachResult ForEach(TCallback& functor)
    {
        BSContainer::ForEachResult eResult = BSContainer::Continue;
        for (BSTArrayIterator<T> iter = begin(), iterEnd = end(); iter != iterEnd; ++iter)
        {
            eResult = functor(*iter);
            if (eResult != BSContainer::Continue)
                break;
        }
        return eResult;
    }

private:
    unsigned int AddUninitialized()
    {
        return BSTArrayBase::AddUninitialized(BSTArrayAllocatorFunctor<TAllocator>(this), QAllocSize(), sizeof(T));
    }

    template <class P0>
    void ConstructItems(unsigned int aiStartIndex, unsigned int aiCount, P0 aP0)
    {
        T* pSlot = static_cast<T*>(QBuffer()) + aiStartIndex;
        for (unsigned int uiDone = 0; uiDone < aiCount; ++uiDone, ++pSlot)
            new (pSlot) T(aP0);
    }
};

template <class T, int ELEMENT_COUNT>
class BSTSmallArray : public BSTArray<T, BSTSmallArrayHeapAllocator<sizeof(T) * ELEMENT_COUNT> >
{
};


template <class T, class TEqual, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue, unsigned int aiStartIndex, const TEqual& arFunctor)
{
    unsigned int uiFoundIndex = 0xFFFFFFFF;
    for (unsigned int uiIndex = aiStartIndex; uiIndex < arArray.size && uiFoundIndex == 0xFFFFFFFF; ++uiIndex)
    {
        if (arFunctor(arArray[uiIndex], arValue))
            uiFoundIndex = uiIndex;
    }
    return uiFoundIndex;
}

template <class T, class TAllocator, class TSought>
unsigned int Find(const BSTArray<T, TAllocator>& arArray, const TSought& arValue)
{
    return Find(arArray, arValue, 0, ArrayEqualFunctor<T, TSought>());
}

class ActorValueInfo
{
public:
    bool operator==(const ActorValueInfo* apInfo) const { return this == apInfo; }
};


class ActorValue : public BSTSingletonImplicit<ActorValue>
{
public:
    static const ActorValueInfo& QRADS() { return *QInstance().pRADS; }
    static const ActorValueInfo& QRAD_INGESTION_RESISTANCE() { return *QInstance().pRAD_INGESTION_RESISTANCE; }

private:
    uint8_t unknown000[0x1d0];
    ActorValueInfo* pRADS;                       // 1d0
    uint8_t unknown1d8[0x128];
    ActorValueInfo* pRAD_INGESTION_RESISTANCE;   // 300
};

class EffectSetting
{
public:
    struct EffectSettingData
    {
        uint8_t unknown00[0x68];
        ActorValueInfo* pPrimaryAV;     // 68
        uint8_t unknown70[0x18];
        ActorValueInfo* pSecondaryAV;   // 88
    };

    const ActorValueInfo* QPrimaryAV() const { return data.pPrimaryAV; }
    const ActorValueInfo* QSecondaryAV() const { return data.pSecondaryAV; }
    const ActorValueInfo* GetResistanceVariable() const;

protected:
    uint8_t unknown00[0x70];
    EffectSettingData data;   // 70
};

class ActiveEffect : public BSIntrusiveRefCounted
{
public:
    enum ActiveEffectFlags : int
    {
        INACTIVE = 0x8000
    };

    virtual ~ActiveEffect();

    EffectSetting* QEffectSetting() const;
    bool IsFlagSet(ActiveEffectFlags aeFlag) const { return (uiFlags & aeFlag) != 0; }
    bool IsActive() const { return !IsFlagSet(INACTIVE); }

private:
    uint8_t unknown0c[0x78];
    unsigned int uiFlags;   // 84
};

class ActiveEffectList
{
public:
    template <class TCallback>
    void ForEach(TCallback& arFunctor)
    {
        ++ucIterating;
        DataA.ForEach(arFunctor);
        --ucIterating;
    }

private:
    BSTArray<BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> DataA;   // 0
    unsigned char ucIterating;                                                                               // 18
};

class MagicTarget
{
public:
    struct AddTargetData;

    virtual ~MagicTarget();
    virtual bool AddTarget(AddTargetData& arData);
    virtual TESObjectREFR* GetTargetStatsObject();
    virtual bool MagicTargetIsActor();
    virtual bool IsInvulnerable() const;
    virtual void InvalidateCommandedActorEffect(ActiveEffect*);
    virtual bool CanAddActiveEffect() const = 0;
    virtual ActiveEffectList* GetActiveEffectList() = 0;

    template <class TCallback>
    void ForEachActiveEffect(TCallback& arFunc)
    {
        ActiveEffectList* pList = GetActiveEffectList();
        if (pList)
            pList->ForEach(arFunc);
    }

private:
    uint8_t unknown08[0x10];
};



class PlayerCharacter : public Actor
{
public:
    virtual ~PlayerCharacter();
};


class BSTimer
{
public:
    unsigned __int64 QTimeMS() const { return uiLastTime; }

protected:
    uint8_t unknown00[0x18];
    unsigned __int64 uiLastTime;   // 18
};

// a .data global with no name in the shared map: the application timer (appTimer, src: PDB 1.10.155)
extern BSTimer appTimer;

class CountdownTimer
{
public:
    void StartCountdownMS(unsigned int arMilliSeconds)
    {
        StartTime = appTimer.QTimeMS();
        EndTime = appTimer.QTimeMS() + arMilliSeconds;
        IsActive = true;
    }

private:
    unsigned __int64 StartTime;   // 0
    unsigned __int64 EndTime;     // 8
    bool IsActive;                // 10
};

struct PlayerRadiationDamageData
{
    PlayerRadiationDamageData(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) : spEffect(arspEffect) {}
    bool operator==(const PlayerRadiationDamageData& arRHS) const;
    bool IsActive() const
    {
        return spEffect != nullptr && spEffect->IsActive();
    }
    bool IsRadsEffect() const
    {
        bool bRadsEffect = false;
        if (spEffect != nullptr)
        {
            const EffectSetting* pSetting = spEffect->QEffectSetting();
            bRadsEffect = ActorValue::QRADS() == pSetting->QPrimaryAV() || ActorValue::QRADS() == pSetting->QSecondaryAV();
        }
        return bRadsEffect;
    }
    bool IsIngestionDamage() const;

    BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount> spEffect;   // 0
};

namespace PlayerActiveEffectChanged
{
    struct Event;
}

struct EndLoadGameEvent;

namespace nsUIDebug
{
    class UIDebugLogger_NoOp
    {
    };
}

class lambda_5cc831d302680f033c86e7fb6d038099;

class HUDRadiationModel : public BSTEventSink<PlayerActiveEffectChanged::Event>, public BSTEventSink<EndLoadGameEvent>, public nsUIDebug::UIDebugLogger_NoOp
{
public:
    virtual ~HUDRadiationModel();
    friend class lambda_5cc831d302680f033c86e7fb6d038099;

private:
    void AcquireActiveRadiationEffects();
    void AddActiveEffect(const PlayerRadiationDamageData& arDamageData);

    uint8_t unknown010[0xe8];
    BSTSmallArray<PlayerRadiationDamageData, 16> EnvironmentalDamageA;   // f8
    BSTSmallArray<PlayerRadiationDamageData, 16> IngestionDamageA;       // 188
    CountdownTimer RadsSoundTimer;                                       // 218
    CountdownTimer RadWarningDisplayTimer;                               // 230
    CountdownTimer IngestionRadiationTimer;                              // 248
    uint8_t unknown260[0x8];
    unsigned int CurrSoundTier;                                          // 268
    BSSpinLock RadiationDamageArrayLock;                                 // 26c
};

extern SettingT<INISettingCollection> bAccumulateInstantDamage;
extern SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS;

// a .data global with no name in the shared map: the player (pPlayer, src: PDB 1.10.155)
extern NiPointer<PlayerCharacter> pPlayer_2;

bool PlayerRadiationDamageData::operator==(const PlayerRadiationDamageData& arRHS) const
{
    return spEffect == arRHS.spEffect;
}

bool PlayerRadiationDamageData::IsIngestionDamage() const
{
    bool bIngestionDamage = false;
    if (spEffect != nullptr)
    {
        const EffectSetting* pSetting = spEffect->QEffectSetting();
        bIngestionDamage = ActorValue::QRAD_INGESTION_RESISTANCE() == pSetting->GetResistanceVariable();
    }
    return bIngestionDamage;
}

// The lambda of this function, written out as the closure the compiler generates (its captures and its call operator), because the checker binds only placeholders.
// src: PDB 1.10.155 (the lambda inside HUDRadiationModel::AcquireActiveRadiationEffects: its capture and its call operator)
class lambda_5cc831d302680f033c86e7fb6d038099
{
public:
    BSContainer::ForEachResult operator()(const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) const;
    HUDRadiationModel* __this;
};

// src: PDB 1.10.155 0x140aab2b0 (the lambda's call operator)
BSContainer::ForEachResult lambda_5cc831d302680f033c86e7fb6d038099::operator()(
    const BSTSmartPointer<ActiveEffect, BSTSmartPointerIntrusiveRefCount>& arspEffect) const
{
    PlayerRadiationDamageData damageData(arspEffect);
    if (damageData.IsActive() && damageData.IsRadsEffect())
    {
        __this->AddActiveEffect(damageData);
    }
    return BSContainer::Continue;
}

// @f4-second-body 0x140aaa960
// src: PC_PDB_2019 0x140aaa960
void HUDRadiationModel::AddActiveEffect(const PlayerRadiationDamageData& arDamageData)
{
    BSAutoLock<BSSpinLock> damageLock(RadiationDamageArrayLock);
    if (arDamageData.IsIngestionDamage())
    {
        if (!bAccumulateInstantDamage.uValue.b)
        {
            IngestionDamageA.Clear(true);
        }
        IngestionDamageA.Add(arDamageData);
        IngestionRadiationTimer.StartCountdownMS(uInstantRadiationDisplayDurationMS.uValue.u);
    }
    else
    {
        const unsigned int uiFoundIndex = Find(EnvironmentalDamageA, arDamageData);
        if (uiFoundIndex == 0xFFFFFFFF)
        {
            EnvironmentalDamageA.Add(arDamageData);
        }
    }
}
}   // namespace ns_HUDRadiationModel_lambda_5cc831d3_operator_call
#pragma pop_macro("BSTARRAYHEAP_SPECIAL_MEMBERS")
#pragma pop_macro("BSTARRAY_SPECIAL_MEMBERS")

// @f4 0x140aac000  bscore/BSTArray.h:648
namespace ns_BSTArray_ConditionalRemove_PlayerRadiationDamageData {
namespace BSContainer
{
// src: PC_PDB_2019 (BSContainer::ForEachResult)
enum ForEachResult
{
    kStop = 0,
    kContinue = 1
};
}

template <class T>
class BSTArrayIterator : public BSTIteratorBase
{
public:
    explicit BSTArrayIterator(T* apEntry) : pEntry(apEntry) {}
    T& operator*() const { return *pEntry; }
    BSTArrayIterator& operator++()
    {
        ++pEntry;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const { return pEntry != arOther.pEntry; }

    T* pEntry;
};

// A heap allocator with a local buffer of N bytes, used until the array outgrows it.  src: PC_PDB_2019 (size N + 8)
template <int N>
class BSTSmallArrayHeapAllocator
{
public:
    void* QBuffer() { return uiLocal ? cLocalBuffer : pHeapBuffer; }

    unsigned int uiAllocSize : 31;
    unsigned int uiLocal : 1;
    union
    {
        void* pHeapBuffer;
        char cLocalBuffer[N];
    };
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;

    iterator begin() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer())); }
    iterator end() { return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + size); }

    void Remove(unsigned int auiIndex, unsigned int auiCount);
    void RemoveFast(unsigned int auiIndex, unsigned int auiCount);

    // Removes the item at the iterator, keeping the order; gives the iterator to the item now at its place.
    iterator RemoveAt(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        Remove(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes the item at the iterator by moving the last item into its place.
    iterator RemoveFast(iterator aIter)
    {
        const unsigned int uiIndex = static_cast<unsigned int>(aIter.pEntry - static_cast<T*>(this->QBuffer()));
        RemoveFast(uiIndex, 1);
        return iterator(size == 0 ? 0 : static_cast<T*>(this->QBuffer()) + uiIndex);
    }

    // Removes every item the functor marks, until it says stop.
    template <class F>
    void ConditionalRemove(F& aFunctor, bool abRemoveFast)
    {
        iterator it = begin();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        while (it != end() && eResult == BSContainer::kContinue)
        {
            bool bshouldDelete = false;
            eResult = aFunctor(*it, bshouldDelete);
            if (bshouldDelete)
            {
                if (abRemoveFast)
                    it = RemoveFast(it);
                else
                    it = RemoveAt(it);
            }
            else
            {
                ++it;
            }
        }
    }
};

// The effect a radiation entry comes from (class name and layout reasoned: only its flags word is read here).
class ActiveEffect
{
public:
    bool IsActive() const { return !((uiFlags >> 15) & 1); }

    char cPad00[0x84];
    unsigned int uiFlags;   // 0x84
};

// src: PC_PDB_2019 (PlayerRadiationDamageData, 8 bytes; field name reasoned)
struct PlayerRadiationDamageData
{
    float GetDamageAmount() const;

    ActiveEffect* pEffect;
};

// The lambda HUDRadiationModel.cpp hands to ConditionalRemove (the map names its type
// lambda_dccd904088c8ebc7c1a4bf7f55f5db88): adds up the damage of the active entries and drops the rest.
struct lambda_dccd904088c8ebc7c1a4bf7f55f5db88
{
    BSContainer::ForEachResult operator()(PlayerRadiationDamageData& arData, bool& arbShouldDelete) const
    {
        const float fDamage = arData.GetDamageAmount();
        if (arData.pEffect->IsActive() && fDamage > 0.0f)
            rfTotalDamage += fDamage;
        else
            arbShouldDelete = true;
        return BSContainer::kContinue;
    }

    float& rfTotalDamage;
};

// src: PC_PDB_2019 0x140aac000
template void BSTArray<PlayerRadiationDamageData, BSTSmallArrayHeapAllocator<128> >::ConditionalRemove<lambda_dccd904088c8ebc7c1a4bf7f55f5db88>(
    lambda_dccd904088c8ebc7c1a4bf7f55f5db88& aFunctor, bool abRemoveFast);
}   // namespace ns_BSTArray_ConditionalRemove_PlayerRadiationDamageData

// @f4 0x140aad380  bscore/BSTValueEvent.h:323
namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_ctor {
template <class T>
struct BSTOptional {
    BSTOptional() : hasValue(false) {}
    BSTOptional& operator=(const T& a_value)
    {
        if (hasValue) {
            value = a_value;
        } else {
            value = a_value;
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};



template <class T>
class BSTEventSource {
public:
    void RegisterSink(BSTEventSink<T>* a_sink);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}


extern BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >* BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

template <class E>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<E> > {
public:
    BSTValueEventSource();
    virtual int ProcessEvent(const BSTValueRequestEvent<E>& a_event, void* a_source);
    void BroadcastEvent();

    BSTOptional<float> OptionalValue;   // +0x08
    BSSpinLock DataLock;                // +0x10
};

// src: PC_PDB_2019 0x140aad380
// Starts with no value, registers itself for value requests with the global event source, then broadcasts.
template <>
BSTValueEventSource<CurrentRadsPercentOfLethal>::BSTValueEventSource()
{
    DataLock.owningThread = 0;
    DataLock.lockCount = 0;
    DataLock;   // the game reads the new lock back once (its count is volatile)
    if (!BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal) {
        BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTValueRequestEvent_CurrentRadsPercentOfLethal) BSTGlobalEvent::EventSource<BSTValueRequestEvent<CurrentRadsPercentOfLethal> >(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    BSTSingletonSDMBase_pinstanceS_BSTValueRequestEvent_CurrentRadsPercentOfLethal->source.RegisterSink(this);
    BroadcastEvent();
}
}   // namespace ns_BSTValueEventSource_CurrentRadsPercentOfLethal_ctor

// @f4 0x140aae920  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent {
// BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent: under the object's spin lock, sends an event to the event source (created on first use): the value
// and true when the object's flag is set, otherwise just false. The object, the event and the event source are
// private stand-ins in own words; the lock is the shared BSSpinLock (unlock after CommonLibF4).

void BSSpinLock_Lock(BSSpinLock* lock, const char* id);   // BSSpinLock::Lock

class AutoLock
{
public:
    AutoLock(BSSpinLock& lock) : lock(&lock) { BSSpinLock_Lock(this->lock, 0); }

    ~AutoLock()
    {
        if (lock)
        {
            uint32_t count = lock->lockCount;
            uint32_t remaining = count - 1;
            if (remaining == 0)
            {
                lock->owningThread = 0;
                _mm_mfence();
                _InterlockedCompareExchange((long*)&lock->lockCount, remaining, count);
            }
            else
            {
                _InterlockedDecrement((long*)&lock->lockCount);
            }
        }
    }

private:
    BSSpinLock* lock;
};

struct Event
{
    Event() : active(false) {}
    Event(uint32_t value, bool active) : value(value), active(active) {}

    uint32_t value;
    bool active;
};

struct EventDispatcher
{
    void BSTEventSource_CurrentRadiationSourceCount_Notify(const Event* event);   // sends the event
};

struct EventSource
{
    uint8_t unknown000[0x10];
    EventDispatcher dispatcher;
};

struct Owner;

struct OwnerHolder
{
    uint8_t unknown000[0x10];
    Owner* owner;
};

extern OwnerHolder* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount[];          // the event source's storage
extern EventSource* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;       // the event source, once created
EventSource* BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(void* storage, Owner** owner);

static inline EventSource* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount)
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount = BSTGlobalEvent_EventSource_CurrentRadiationSourceCount_ctor(BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadiationSourceCount, &BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer->owner);
    return BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadiationSourceCount;
}

struct Notifier
{
    void BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent();

    uint8_t unknown000[0x8];
    uint32_t value;
    bool enabled;
    BSSpinLock lock;
};

void Notifier::BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent()
{
    AutoLock guard(lock);
    if (enabled)
    {
        Event event(value, true);
        GetEventSource()->dispatcher.BSTEventSource_CurrentRadiationSourceCount_Notify(&event);
    }
    else
    {
        Event event;
        GetEventSource()->dispatcher.BSTEventSource_CurrentRadiationSourceCount_Notify(&event);
    }
}
}   // namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_BroadcastEvent

// @f4 0x140aae9f0  bscore/BSTValueEvent.h:412
namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent {
struct CurrentRadsDisplayMagnitude {
    CurrentRadsDisplayMagnitude() : hasValue(false) {}
    explicit CurrentRadsDisplayMagnitude(const float& a_magnitude) : magnitude(a_magnitude), hasValue(true) {}

    float magnitude;
    bool hasValue;
};

template <class T>
class BSTEventSource {
public:
    void Notify(const T& a_event);
};

namespace BSTGlobalEvent {
template <class T>
class EventSource {
public:
    explicit EventSource(void* a_owner);
    void* operator new(size_t, void* a_where) { return a_where; }
    void operator delete(void*, void*) {}

    uint8_t unk00[0x10];
    BSTEventSource<T> source;   // +0x10
};
}

extern BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>* BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude;
extern uint8_t BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude[];
extern uint8_t* BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer;

inline BSTEventSource<CurrentRadsDisplayMagnitude>* GetEventSource()
{
    if (!BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude) {
        BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude = new (BSTSingletonSDMOpStaticBuffer_cBuffer_BSTGlobalEvent_CurrentRadsDisplayMagnitude) BSTGlobalEvent::EventSource<CurrentRadsDisplayMagnitude>(BSTSingletonSDMBase_pinstanceS_BSTGlobalEvent_BSTSingletonSDMOpStaticBuffer + 0x10);
    }
    return &BSTSingletonSDMBase_pinstanceS_EventSource_CurrentRadsDisplayMagnitude->source;
}

template <class T>
class BSTValueEventSource {
public:
    void BroadcastEvent();

    uint64_t unk00;
    float value;                 // +0x08
    bool hasValue;               // +0x0c
    uint8_t pad0d[3];
    BSSpinLock lock;             // +0x10
};

// src: PC_PDB_2019 0x140aae9f0
// Sends the current value (or "no value") to the global listeners, under the lock.
template <>
void BSTValueEventSource<CurrentRadsDisplayMagnitude>::BroadcastEvent()
{
    BSAutoLock<BSSpinLock> guard(lock);
    if (hasValue) {
        GetEventSource()->Notify(CurrentRadsDisplayMagnitude(value));
    } else {
        GetEventSource()->Notify(CurrentRadsDisplayMagnitude());
    }
}
}   // namespace ns_BSTValueEventSource_CurrentRadsDisplayMagnitude_BroadcastEvent

// @f4 0x140aafa10  bscore/BSTValueEvent.h:437
namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_ProcessEvent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)
class CurrentRadiationSourceCount;
template <class Event>
struct BSTValueRequestEvent;

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<CurrentRadiationSourceCount> {
    typedef uint32_t Type;
};

// The event a value source sends: the value, or none.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEvent {
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSTValueEvent() { optionalValue.hasValue = false; }
    explicit BSTValueEvent(const ValueType& value)
    {
        optionalValue.value = value;
        optionalValue.hasValue = true;
    }

    BSTOptional<ValueType> optionalValue;
};

// What a sink tells the source after an event.  src: modding community (Buffout 4 PDB)
enum BSEventNotifyControl {
    kContinue = 0,
    kStop = 1
};


// Receives events of one type.  src: RTTI
template <class Event>
class BSTEventSink {
public:
    virtual ~BSTEventSink() {}
    virtual BSEventNotifyControl ProcessEvent(const Event& event, BSTEventSource<Event>* source) = 0;
};

// Asks a value source for its value: the sink to send it to.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueRequestEvent {
    BSTEventSink<BSTValueEvent<Event> >* requester;
};

// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    BSEventNotifyControl ProcessEvent(const BSTValueRequestEvent<Event>& event, BSTEventSource<BSTValueRequestEvent<Event> >* source);

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Sends the held value (or none) to the sink that asked.  src: modding community (Buffout 4 PDB)
template <>
BSEventNotifyControl BSTValueEventSource<CurrentRadiationSourceCount>::ProcessEvent(const BSTValueRequestEvent<CurrentRadiationSourceCount>& arEvent, BSTEventSource<BSTValueRequestEvent<CurrentRadiationSourceCount> >* source)
{
    BSAutoLock locker(dataLock);
    BSTEventSink<BSTValueEvent<CurrentRadiationSourceCount> >* requester = arEvent.requester;
    if (optionalValue.HasValue()) {
        requester->ProcessEvent(BSTValueEvent<CurrentRadiationSourceCount>(optionalValue.value), 0);
    } else {
        requester->ProcessEvent(BSTValueEvent<CurrentRadiationSourceCount>(), 0);
    }
    return kContinue;
}
}   // namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_ProcessEvent

// @f4 0x140ab0b00  bscore/BSTValueEvent.h:353
namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_SetValueIfDifferent {
// BSSpinLock::Lock  // src: modding community (Buffout 4 PDB)
void BSSpinLock_Lock(BSSpinLock* lock, const char* name);

// Holds a spin lock for its lifetime.  src: modding community (CommonLibF4)
struct BSAutoLock {
    explicit BSAutoLock(BSSpinLock& spinLock) : lock(&spinLock) { BSSpinLock_Lock(lock, 0); }
    ~BSAutoLock()
    {
        if (lock) {
            lock->Unlock();
        }
    }

    BSSpinLock* lock;
};

// A value that may be absent.  src: modding community (Buffout 4 PDB)
template <class T>
struct BSTOptional {
    bool operator==(const T& other) const { return HasValue() && value == other; }
    bool HasValue() const { return hasValue; }

    BSTOptional& operator=(const T& other)
    {
        if (HasValue()) {
            value = other;
        } else {
            new (&value) T(other);
            hasValue = true;
        }
        return *this;
    }

    T value;
    bool hasValue;
};

// src: modding community (Buffout 4 PDB)

// The value type an event carries.  src: modding community (Buffout 4 PDB)
template <class Event>
struct BSTValueEventValue;
template <>
struct BSTValueEventValue<CurrentRadiationSourceCount> {
    typedef uint32_t Type;
};


// Keeps the latest value of an event and sends it to whoever asks.  src: RTTI
template <class Event>
class BSTValueEventSource : public BSTEventSink<BSTValueRequestEvent<Event> > {
public:
    typedef typename BSTValueEventValue<Event>::Type ValueType;

    bool SetValueIfDifferent(const ValueType& value);
    // BSTValueEventSource<CurrentRadiationSourceCount>::BroadcastEvent  // src: modding community (Buffout 4 PDB)
    void BroadcastEvent();

    BSTOptional<ValueType> optionalValue;
    BSSpinLock dataLock;
};

// Stores the value and sends it when it differs from the one held; true when it did.  src: modding community (Buffout 4 PDB)
template <>
bool BSTValueEventSource<CurrentRadiationSourceCount>::SetValueIfDifferent(const ValueType& arValue)
{
    BSAutoLock locker(dataLock);
    bool changed = !(optionalValue == arValue);
    if (changed) {
        optionalValue = arValue;
        BroadcastEvent();
    }
    return changed;
}
}   // namespace ns_BSTValueEventSource_CurrentRadiationSourceCount_SetValueIfDifferent

// @f4 0x142a810e0  game/interface/hud/HUDRadiationModel.cpp:34
namespace ns_init_bAccumulateInstantDamage {
// src: PC_PDB_2019 0x142a810e0: bAccumulateInstantDamage. One definition, two functions: its dynamic initializer 0x142a810e0 and its atexit
// destructor 0x142bcae00.
SettingT<INISettingCollection> bAccumulateInstantDamage("bAccumulateInstantDamage:Interface", false);
}   // namespace ns_init_bAccumulateInstantDamage

// @f4 0x142a81230  game/interface/hud/HUDRadiationModel.cpp:35
namespace ns_init_uInstantRadiationDisplayDurationMS {
// src: PC_PDB_2019 0x142a81230: uInstantRadiationDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a81230 and its atexit
// destructor 0x142bcae80.
SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS("uInstantRadiationDisplayDurationMS:Interface", 1000u);
}   // namespace ns_init_uInstantRadiationDisplayDurationMS

// @f4 0x142a81290  game/interface/hud/HUDRadiationModel.cpp:36
namespace ns_init_uRadRadiationSoundFadeMS {
// src: PC_PDB_2019 0x142a81290: uRadRadiationSoundFadeMS. One definition, two functions: its dynamic initializer 0x142a81290 and its atexit
// destructor 0x142bcaec0.
SettingT<INISettingCollection> uRadRadiationSoundFadeMS("uRadRadiationSoundFadeMS:Interface", 250u);
}   // namespace ns_init_uRadRadiationSoundFadeMS

// @f4 0x142a812f0  game/interface/hud/HUDRadiationModel.cpp:37
// src: PC_PDB_2019 0x142a812f0: uRadWarningDisplayTimeMS. One definition, two functions: its dynamic initializer 0x142a812f0 and its atexit
// destructor 0x142bcaf00.
SettingT<INISettingCollection> uRadWarningDisplayTimeMS("uRadWarningDisplayTimeMS:Interface", 1000u);

// @f4 0x142a81350  game/interface/hud/HUDRadiationModel.cpp:38
namespace ns_init_uRadiationSoundDurationMS {
// src: PC_PDB_2019 0x142a81350: uRadiationSoundDurationMS. One definition, two functions: its dynamic initializer 0x142a81350 and its atexit
// destructor 0x142bcaf40.
SettingT<INISettingCollection> uRadiationSoundDurationMS("uRadiationSoundDurationMS:Interface", 2000u);
}   // namespace ns_init_uRadiationSoundDurationMS

// @f4 0x142bcae00
namespace ns_atexit_bAccumulateInstantDamage {
// src: PC_PDB_2019 0x142a810e0: bAccumulateInstantDamage. One definition, two functions: its dynamic initializer 0x142a810e0 and its atexit
// destructor 0x142bcae00.
SettingT<INISettingCollection> bAccumulateInstantDamage("bAccumulateInstantDamage:Interface", false);
}   // namespace ns_atexit_bAccumulateInstantDamage

// @f4 0x142bcae40
// src: PC_PDB_2019 0x142a81180: fPowerArmorEnvironmentalRadsMultiplier. One definition, two functions: its dynamic initializer 0x142a81180 and its atexit
// destructor 0x142bcae40.
SettingT<INISettingCollection> fPowerArmorEnvironmentalRadsMultiplier("fPowerArmorEnvironmentalRadsMultiplier:Interface", 5.0f);

// @f4 0x142bcae80
// src: PC_PDB_2019 0x142a81230: uInstantRadiationDisplayDurationMS. One definition, two functions: its dynamic initializer 0x142a81230 and its atexit
// destructor 0x142bcae80.
SettingT<INISettingCollection> uInstantRadiationDisplayDurationMS("uInstantRadiationDisplayDurationMS:Interface", 1000u);

// @f4 0x142bcaec0
namespace ns_atexit_uRadRadiationSoundFadeMS {
// src: PC_PDB_2019 0x142a81290: uRadRadiationSoundFadeMS. One definition, two functions: its dynamic initializer 0x142a81290 and its atexit
// destructor 0x142bcaec0.
SettingT<INISettingCollection> uRadRadiationSoundFadeMS("uRadRadiationSoundFadeMS:Interface", 250u);
}   // namespace ns_atexit_uRadRadiationSoundFadeMS

// @f4 0x142bcaf00
namespace ns_atexit_uRadWarningDisplayTimeMS {
// src: PC_PDB_2019 0x142a812f0: uRadWarningDisplayTimeMS. One definition, two functions: its dynamic initializer 0x142a812f0 and its atexit
// destructor 0x142bcaf00.
SettingT<INISettingCollection> uRadWarningDisplayTimeMS("uRadWarningDisplayTimeMS:Interface", 1000u);
}   // namespace ns_atexit_uRadWarningDisplayTimeMS

// @f4 0x142bcaf40
namespace ns_atexit_uRadiationSoundDurationMS {
// src: PC_PDB_2019 0x142a81350: uRadiationSoundDurationMS. One definition, two functions: its dynamic initializer 0x142a81350 and its atexit
// destructor 0x142bcaf40.
SettingT<INISettingCollection> uRadiationSoundDurationMS("uRadiationSoundDurationMS:Interface", 2000u);
}   // namespace ns_atexit_uRadiationSoundDurationMS
